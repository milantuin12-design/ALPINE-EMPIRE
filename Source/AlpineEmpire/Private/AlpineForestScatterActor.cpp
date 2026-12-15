#include "AlpineForestScatterActor.h"
#include "AlpineMountainTerrainActor.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Math/RotationMatrix.h"

AAlpineForestScatterActor::AAlpineForestScatterActor()
{
    PrimaryActorTick.bCanEverTick = false;
    TreeInstances = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("AlpineTreeInstances"));
    SetRootComponent(TreeInstances);
    TreeInstances->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    TreeInstances->SetCastShadow(true);
}

void AAlpineForestScatterActor::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    GenerateForest();
}

void AAlpineForestScatterActor::GenerateForest()
{
    if (!TreeInstances) return;
    TreeInstances->ClearInstances();

    if (!Terrain || !TreeMesh) return;
    TreeInstances->SetStaticMesh(TreeMesh);

    const int32 Side = FMath::Clamp(Terrain->ChunksPerSide, 1, 32);
    const float ChunkSize = FMath::Max(1000.0f, Terrain->ChunkSizeMeters);
    const float HalfExtent = Side * ChunkSize * 0.5f;
    const float Spacing = FMath::Max(10.0f, AverageTreeSpacingMeters);
    const float SlopeThreshold = FMath::Cos(FMath::DegreesToRadians(MaximumSlopeDegrees));
    FRandomStream Random(ForestSeed);

    const int32 GridCount = FMath::CeilToInt((HalfExtent * 2.0f) / Spacing);
    for (int32 Y = 0; Y < GridCount; ++Y)
    {
        for (int32 X = 0; X < GridCount; ++X)
        {
            if (Random.FRand() > TreeDensity) continue;

            const float LocalX = -HalfExtent + (X + Random.FRand()) * Spacing;
            const float LocalY = -HalfExtent + (Y + Random.FRand()) * Spacing;
            const float Elevation = Terrain->GetElevationAtLocalXY(LocalX, LocalY);
            if (Elevation < MinimumTreeElevationMeters || Elevation > MaximumTreeElevationMeters) continue;

            const FVector LocalNormal = Terrain->GetSurfaceNormalAtLocalXY(LocalX, LocalY);
            if (LocalNormal.Z < SlopeThreshold) continue;

            const FVector TerrainLocalPosition(LocalX * 100.0f, LocalY * 100.0f, Elevation * 100.0f);
            const FVector WorldPosition = Terrain->GetActorTransform().TransformPosition(TerrainLocalPosition);
            const FVector WorldNormal = Terrain->GetActorTransform().TransformVectorNoScale(LocalNormal).GetSafeNormal();

            const float Yaw = Random.FRandRange(0.0f, 360.0f);
            FRotator WorldRotation = FRotationMatrix::MakeFromZ(WorldNormal).Rotator();
            WorldRotation.Yaw += Yaw;

            const FTransform LocalTransform(
                GetActorTransform().InverseTransformRotation(WorldRotation.Quaternion()),
                GetActorTransform().InverseTransformPosition(WorldPosition),
                FVector(
                    Random.FRandRange(MinimumTreeScale.X, MaximumTreeScale.X),
                    Random.FRandRange(MinimumTreeScale.Y, MaximumTreeScale.Y),
                    Random.FRandRange(MinimumTreeScale.Z, MaximumTreeScale.Z)));

            TreeInstances->AddInstance(LocalTransform);
        }
    }
}
