#include "AlpineLiftInfrastructureActor.h"
#include "AlpineLiftControlComponent.h"
#include "Components/SplineComponent.h"
#include "Components/SplineMeshComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Math/RotationMatrix.h"

AAlpineLiftInfrastructureActor::AAlpineLiftInfrastructureActor()
{
    PrimaryActorTick.bCanEverTick = true;

    CableRoute = CreateDefaultSubobject<USplineComponent>(TEXT("CableRoute"));
    SetRootComponent(CableRoute);

    LiftControl = CreateDefaultSubobject<UAlpineLiftControlComponent>(TEXT("LiftControl"));

    TowerInstances = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("TowerInstances"));
    TowerInstances->SetupAttachment(CableRoute);
    TowerInstances->SetCollisionProfileName(TEXT("BlockAll"));
}

void AAlpineLiftInfrastructureActor::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    RebuildLiftVisuals();
}

void AAlpineLiftInfrastructureActor::BeginPlay()
{
    Super::BeginPlay();
    BuildVehicles();
}

void AAlpineLiftInfrastructureActor::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    UpdateVehicles(DeltaSeconds);
}

void AAlpineLiftInfrastructureActor::ClearGeneratedVisuals()
{
    for (USplineMeshComponent* Segment : CableSegments)
    {
        if (IsValid(Segment)) Segment->DestroyComponent();
    }
    CableSegments.Empty();

    for (UStaticMeshComponent* Vehicle : Vehicles)
    {
        if (IsValid(Vehicle)) Vehicle->DestroyComponent();
    }
    Vehicles.Empty();
    VehicleDistances.Empty();
    VehicleDirections.Empty();

    if (TowerInstances)
    {
        TowerInstances->ClearInstances();
    }
}

void AAlpineLiftInfrastructureActor::RebuildLiftVisuals()
{
    ClearGeneratedVisuals();
    if (!CableRoute) return;

    BuildCable();
    BuildTowers();
    if (GetWorld() && GetWorld()->WorldType == EWorldType::Editor)
    {
        BuildVehicles();
        for (UStaticMeshComponent* Vehicle : Vehicles)
        {
            if (Vehicle) Vehicle->SetVisibility(bVehiclesVisibleInEditor, true);
        }
    }
}

void AAlpineLiftInfrastructureActor::BuildCable()
{
    if (!CableMesh || !CableRoute) return;

    const float Length = CableRoute->GetSplineLength();
    if (Length < 100.0f) return;

    const int32 Count = FMath::Max(1, FMath::CeilToInt(Length / 3000.0f));
    for (int32 Index = 0; Index < Count; ++Index)
    {
        const float StartDistance = Length * Index / Count;
        const float EndDistance = Length * (Index + 1) / Count;

        USplineMeshComponent* Segment = NewObject<USplineMeshComponent>(this, NAME_None, RF_Transactional);
        if (!Segment) continue;

        Segment->SetMobility(EComponentMobility::Movable);
        Segment->SetStaticMesh(CableMesh);
        Segment->SetForwardAxis(ESplineMeshAxis::X, false);
        Segment->SetStartAndEnd(
            CableRoute->GetLocationAtDistanceAlongSpline(StartDistance, ESplineCoordinateSpace::Local),
            CableRoute->GetTangentAtDistanceAlongSpline(StartDistance, ESplineCoordinateSpace::Local),
            CableRoute->GetLocationAtDistanceAlongSpline(EndDistance, ESplineCoordinateSpace::Local),
            CableRoute->GetTangentAtDistanceAlongSpline(EndDistance, ESplineCoordinateSpace::Local), false);
        Segment->SetStartScale(FVector2D(CableThicknessScale, CableThicknessScale), false);
        Segment->SetEndScale(FVector2D(CableThicknessScale, CableThicknessScale), false);
        Segment->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Segment->AttachToComponent(CableRoute, FAttachmentTransformRules::KeepRelativeTransform);
        AddInstanceComponent(Segment);
        Segment->RegisterComponent();
        CableSegments.Add(Segment);
    }
}

void AAlpineLiftInfrastructureActor::BuildTowers()
{
    if (!TowerInstances || !TowerMesh || !CableRoute) return;

    TowerInstances->SetStaticMesh(TowerMesh);
    const float Length = CableRoute->GetSplineLength();
    const float SpacingCm = FMath::Max(1000.0f, TowerSpacingMeters * 100.0f);
    const int32 Count = FMath::FloorToInt(Length / SpacingCm);

    for (int32 Index = 1; Index <= Count; ++Index)
    {
        const float Distance = FMath::Min(Index * SpacingCm, Length - 100.0f);
        const FVector Location = CableRoute->GetLocationAtDistanceAlongSpline(
            Distance, ESplineCoordinateSpace::Local);
        const FVector Tangent = CableRoute->GetTangentAtDistanceAlongSpline(
            Distance, ESplineCoordinateSpace::Local);
        const FRotator Rotation = FRotationMatrix::MakeFromX(Tangent).Rotator();
        TowerInstances->AddInstance(FTransform(Rotation, Location));
    }
}

void AAlpineLiftInfrastructureActor::BuildVehicles()
{
    if (!VehicleMesh || !CableRoute || Vehicles.Num() > 0) return;

    const float Length = CableRoute->GetSplineLength();
    const int32 Count = FMath::Clamp(LiftControl ? LiftControl->Configuration.NumberOfVehicles : 12, 1, 500);
    if (Length < 100.0f) return;

    for (int32 Index = 0; Index < Count; ++Index)
    {
        UStaticMeshComponent* Vehicle = NewObject<UStaticMeshComponent>(this, NAME_None, RF_Transactional);
        if (!Vehicle) continue;

        Vehicle->SetMobility(EComponentMobility::Movable);
        Vehicle->SetStaticMesh(VehicleMesh);
        Vehicle->SetRelativeScale3D(VehicleScale);
        Vehicle->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Vehicle->SetGenerateOverlapEvents(false);
        Vehicle->AttachToComponent(CableRoute, FAttachmentTransformRules::KeepWorldTransform);
        AddInstanceComponent(Vehicle);
        Vehicle->RegisterComponent();

        const float Distance = Length * Index / Count;
        VehicleDistances.Add(Distance);
        VehicleDirections.Add(1);
        Vehicles.Add(Vehicle);
    }

    UpdateVehicles(0.0f);
}

void AAlpineLiftInfrastructureActor::UpdateVehicles(float DeltaSeconds)
{
    if (!CableRoute || !LiftControl || Vehicles.Num() == 0) return;

    const float Length = CableRoute->GetSplineLength();
    if (Length < 100.0f) return;

    const bool bLiftRunning = LiftControl->Status == EAlpineLiftStatus::Running
        && LiftControl->CurrentSpeedKmh > 0.0f;
    const float TravelCm = bLiftRunning
        ? LiftControl->CurrentSpeedKmh * 27.7777778f * DeltaSeconds
        : 0.0f;
    const bool bLoop = CableRoute->IsClosedLoop();

    for (int32 Index = 0; Index < Vehicles.Num(); ++Index)
    {
        float& Distance = VehicleDistances[Index];
        int32& Direction = VehicleDirections[Index];

        if (bLiftRunning)
        {
            Distance += TravelCm * Direction;

            if (bLoop)
            {
                Distance = FMath::Fmod(Distance + Length, Length);
            }
            else
            {
                if (Distance >= Length)
                {
                    Distance = Length - (Distance - Length);
                    Direction = -1;
                }
                else if (Distance <= 0.0f)
                {
                    Distance = -Distance;
                    Direction = 1;
                }
                Distance = FMath::Clamp(Distance, 0.0f, Length);
            }
        }

        if (UStaticMeshComponent* Vehicle = Vehicles[Index])
        {
            FVector Location = CableRoute->GetLocationAtDistanceAlongSpline(
                Distance, ESplineCoordinateSpace::World);
            Location.Z += VehicleVerticalOffsetCm;
            const FVector Tangent = CableRoute->GetTangentAtDistanceAlongSpline(
                Distance, ESplineCoordinateSpace::World) * static_cast<float>(Direction);
            Vehicle->SetWorldLocationAndRotation(Location, FRotationMatrix::MakeFromX(Tangent).Rotator());
        }
    }
}
