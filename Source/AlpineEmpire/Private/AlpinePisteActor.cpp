#include "AlpinePisteActor.h"
#include "Components/SplineComponent.h"
#include "Components/SplineMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "AlpineResortAssetComponent.h"

AAlpinePisteActor::AAlpinePisteActor()
{
    PrimaryActorTick.bCanEverTick = false;
    RouteSpline = CreateDefaultSubobject<USplineComponent>(TEXT("PisteRoute"));
    SetRootComponent(RouteSpline);
    AssetIdentity = CreateDefaultSubobject<UAlpineResortAssetComponent>(TEXT("AssetIdentity"));
    AssetIdentity->Category = EAlpineAssetCategory::Piste;
}

void AAlpinePisteActor::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    RebuildPisteSurface();
}

void AAlpinePisteActor::ClearGeneratedSurface()
{
    for (USplineMeshComponent* Segment : GeneratedSurfaceSegments)
    {
        if (IsValid(Segment))
        {
            Segment->DestroyComponent();
        }
    }
    GeneratedSurfaceSegments.Empty();
}

void AAlpinePisteActor::RebuildPisteSurface()
{
    ClearGeneratedSurface();

    if (!RouteSpline || !PisteSurfaceMesh)
    {
        return;
    }

    const float SplineLength = RouteSpline->GetSplineLength();
    const float SegmentLengthCm = FMath::Max(200.0f, SurfaceSegmentLengthMeters * 100.0f);
    if (SplineLength < 100.0f)
    {
        return;
    }

    const int32 SegmentCount = FMath::Max(1, FMath::CeilToInt(SplineLength / SegmentLengthCm));
    const float WidthScale = FMath::Max(0.1f, PisteWidthScale);

    for (int32 Index = 0; Index < SegmentCount; ++Index)
    {
        const float StartDistance = (SplineLength * Index) / SegmentCount;
        const float EndDistance = (SplineLength * (Index + 1)) / SegmentCount;

        const FVector StartPosition = RouteSpline->GetLocationAtDistanceAlongSpline(
            StartDistance, ESplineCoordinateSpace::Local);
        const FVector EndPosition = RouteSpline->GetLocationAtDistanceAlongSpline(
            EndDistance, ESplineCoordinateSpace::Local);
        const FVector StartTangent = RouteSpline->GetTangentAtDistanceAlongSpline(
            StartDistance, ESplineCoordinateSpace::Local);
        const FVector EndTangent = RouteSpline->GetTangentAtDistanceAlongSpline(
            EndDistance, ESplineCoordinateSpace::Local);

        USplineMeshComponent* Segment = NewObject<USplineMeshComponent>(
            this, NAME_None, RF_Transactional);
        if (!Segment)
        {
            continue;
        }

        Segment->SetMobility(EComponentMobility::Movable);
        Segment->SetStaticMesh(PisteSurfaceMesh);
        Segment->SetForwardAxis(ESplineMeshAxis::X, false);
        Segment->SetStartAndEnd(StartPosition, StartTangent, EndPosition, EndTangent, false);
        Segment->SetStartScale(FVector2D(WidthScale, 1.0f), false);
        Segment->SetEndScale(FVector2D(WidthScale, 1.0f), false);

        if (PisteSurfaceMaterial)
        {
            Segment->SetMaterial(0, PisteSurfaceMaterial);
        }

        Segment->SetCollisionEnabled(
            bSurfaceCollisionEnabled ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
        Segment->SetCollisionProfileName(TEXT("BlockAll"));
        Segment->AttachToComponent(RouteSpline, FAttachmentTransformRules::KeepRelativeTransform);
        AddInstanceComponent(Segment);
        Segment->RegisterComponent();
        GeneratedSurfaceSegments.Add(Segment);
    }
}

void AAlpinePisteActor::CloseForAccident()
{
    Status = EAlpinePisteStatus::ClosedForAccident;
}

void AAlpinePisteActor::CloseForMaintenance()
{
    Status = EAlpinePisteStatus::ClosedForMaintenance;
}

bool AAlpinePisteActor::ReopenPiste(bool bInspectionPassed)
{
    if (!bInspectionPassed || Status == EAlpinePisteStatus::Open) return false;
    Status = EAlpinePisteStatus::Open;
    return true;
}

float AAlpinePisteActor::GetPisteLengthMeters() const
{
    return RouteSpline ? RouteSpline->GetSplineLength() / 100.0f : 0.0f;
}
