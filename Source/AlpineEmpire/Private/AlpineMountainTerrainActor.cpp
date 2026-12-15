#include "AlpineMountainTerrainActor.h"
#include "ProceduralMeshComponent.h"
#include "Materials/MaterialInterface.h"

AAlpineMountainTerrainActor::AAlpineMountainTerrainActor()
{
    PrimaryActorTick.bCanEverTick = false;
    TerrainMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("GeneratedMountainTerrain"));
    SetRootComponent(TerrainMesh);
    TerrainMesh->bUseAsyncCooking = true;
    TerrainMesh->SetCollisionProfileName(TEXT("BlockAll"));
}

void AAlpineMountainTerrainActor::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    GenerateMountainRange();
}

float AAlpineMountainTerrainActor::SampleNoise(float X, float Y, float Frequency, int32 Salt) const
{
    const float SeedOffsetX = static_cast<float>((TerrainSeed * 37 + Salt * 101) % 10000);
    const float SeedOffsetY = static_cast<float>((TerrainSeed * 73 + Salt * 53) % 10000);
    return FMath::PerlinNoise2D(FVector2D((X + SeedOffsetX) * Frequency, (Y + SeedOffsetY) * Frequency));
}

float AAlpineMountainTerrainActor::SampleElevation(float X, float Y) const
{
    const float Broad = SampleNoise(X, Y, 0.00022f, 1);
    const float Medium = SampleNoise(X, Y, 0.00085f, 2);
    const float Fine = SampleNoise(X, Y, 0.0032f, 3);

    const float RidgeNoise = SampleNoise(X, Y, 0.00042f, 4);
    const float Ridge = 1.0f - FMath::Abs(RidgeNoise);
    const float SharpRidge = FMath::Pow(FMath::Clamp(Ridge, 0.0f, 1.0f), 2.2f);

    const float HalfExtent = FMath::Max(1.0f, ChunksPerSide * ChunkSizeMeters * 0.5f);
    const float NormalizedX = X / FMath::Max(1.0f, HalfExtent);
    const float NormalizedY = Y / FMath::Max(1.0f, HalfExtent);
    const float RadialFalloff = FMath::Clamp(1.0f - 0.28f * (NormalizedX * NormalizedX + NormalizedY * NormalizedY), 0.45f, 1.0f);

    // Three broad alpine massifs create a recognisable skyline rather than random noise alone.
    const FVector2D PeakA(-0.34f, 0.12f);
    const FVector2D PeakB(0.18f, -0.22f);
    const FVector2D PeakC(0.38f, 0.34f);
    const FVector2D P(NormalizedX, NormalizedY);
    const float Peak1 = FMath::Exp(-FVector2D::DistSquared(P, PeakA) * 5.5f);
    const float Peak2 = FMath::Exp(-FVector2D::DistSquared(P, PeakB) * 7.0f);
    const float Peak3 = FMath::Exp(-FVector2D::DistSquared(P, PeakC) * 6.0f);
    const float Massif = FMath::Max3(Peak1, Peak2, Peak3);

    const float AlpineShape = 0.24f + 0.28f * (Broad + 1.0f)
        + RidgeSharpness * SharpRidge * 0.34f
        + Massif * 0.38f
        + Medium * 0.075f
        + Fine * 0.018f;

    return BaseElevationMeters + MountainReliefMeters * AlpineShape * RadialFalloff;
}

float AAlpineMountainTerrainActor::GetElevationAtLocalXY(float XMeters, float YMeters) const
{
    return SampleElevation(XMeters, YMeters);
}

FVector AAlpineMountainTerrainActor::GetSurfaceNormalAtLocalXY(float XMeters, float YMeters) const
{
    const float Step = 100.0f;
    const float Left = SampleElevation(XMeters - Step, YMeters);
    const float Right = SampleElevation(XMeters + Step, YMeters);
    const float Down = SampleElevation(XMeters, YMeters - Step);
    const float Up = SampleElevation(XMeters, YMeters + Step);
    return FVector(-(Right - Left) / (2.0f * Step), -(Up - Down) / (2.0f * Step), 1.0f).GetSafeNormal();
}

void AAlpineMountainTerrainActor::ClearMountainRange()
{
    if (TerrainMesh)
    {
        TerrainMesh->ClearAllMeshSections();
    }
}

void AAlpineMountainTerrainActor::GenerateMountainRange()
{
    if (!TerrainMesh) return;

    ClearMountainRange();
    TerrainMesh->SetMaterial(0, TerrainMaterial);

    const int32 Side = FMath::Clamp(ChunksPerSide, 1, 32);
    const int32 Cells = FMath::Clamp(CellsPerChunk, 2, 32);
    const float ChunkMeters = FMath::Max(1000.0f, ChunkSizeMeters);
    int32 SectionIndex = 0;
    for (int32 Y = 0; Y < Side; ++Y)
    {
        for (int32 X = 0; X < Side; ++X)
        {
            BuildChunk(X, Y, SectionIndex++);
        }
    }

    TerrainMesh->SetCollisionEnabled(
        bGenerateCollision ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
}

void AAlpineMountainTerrainActor::BuildChunk(int32 ChunkX, int32 ChunkY, int32 SectionIndex)
{
    const int32 Cells = FMath::Clamp(CellsPerChunk, 2, 32);
    const float ChunkMeters = FMath::Max(1000.0f, ChunkSizeMeters);
    const float StepCm = (ChunkMeters * 100.0f) / Cells;
    const float HalfWorldCm = ChunksPerSide * ChunkMeters * 50.0f;
    const float StartX = ChunkX * ChunkMeters * 100.0f - HalfWorldCm;
    const float StartY = ChunkY * ChunkMeters * 100.0f - HalfWorldCm;

    TArray<FVector> Vertices;
    TArray<int32> Triangles;
    TArray<FVector> Normals;
    TArray<FVector2D> UV0;
    TArray<FLinearColor> VertexColors;
    TArray<FProcMeshTangent> Tangents;

    const int32 SideVertices = Cells + 1;
    Vertices.Reserve(SideVertices * SideVertices);
    Normals.Reserve(SideVertices * SideVertices);
    UV0.Reserve(SideVertices * SideVertices);
    VertexColors.Reserve(SideVertices * SideVertices);
    Triangles.Reserve(Cells * Cells * 6);

    const float HeightStep = 100.0f;
    for (int32 Y = 0; Y <= Cells; ++Y)
    {
        for (int32 X = 0; X <= Cells; ++X)
        {
            const float LocalX = StartX + X * StepCm;
            const float LocalY = StartY + Y * StepCm;
            const float WorldX = LocalX / 100.0f;
            const float WorldY = LocalY / 100.0f;
            const float HeightMeters = SampleElevation(WorldX, WorldY);
            const float HeightCm = HeightMeters * 100.0f;

            Vertices.Add(FVector(LocalX, LocalY, HeightCm));

            const float Left = SampleElevation(WorldX - HeightStep, WorldY) * 100.0f;
            const float Right = SampleElevation(WorldX + HeightStep, WorldY) * 100.0f;
            const float Down = SampleElevation(WorldX, WorldY - HeightStep) * 100.0f;
            const float Up = SampleElevation(WorldX, WorldY + HeightStep) * 100.0f;
            const FVector Normal(-(Right - Left) / (2.0f * HeightStep),
                                 -(Up - Down) / (2.0f * HeightStep), 1.0f);
            Normals.Add(Normal.GetSafeNormal());

            UV0.Add(FVector2D(static_cast<float>(X) / Cells, static_cast<float>(Y) / Cells));

            const float Snowline = FMath::GetMappedRangeValueClamped(
                FVector2D(BaseElevationMeters, BaseElevationMeters + MountainReliefMeters),
                FVector2D(0.0f, 1.0f), HeightMeters);
            VertexColors.Add(FLinearColor(1.0f - Snowline, Snowline, 0.15f, 1.0f));
        }
    }

    for (int32 Y = 0; Y < Cells; ++Y)
    {
        for (int32 X = 0; X < Cells; ++X)
        {
            const int32 A = Y * SideVertices + X;
            const int32 B = A + 1;
            const int32 C = A + SideVertices;
            const int32 D = C + 1;

            Triangles.Add(A); Triangles.Add(B); Triangles.Add(C);
            Triangles.Add(B); Triangles.Add(D); Triangles.Add(C);
        }
    }

    TerrainMesh->CreateMeshSection_LinearColor(
        SectionIndex, Vertices, Triangles, Normals, UV0, VertexColors, Tangents, bGenerateCollision);
    if (TerrainMaterial)
    {
        TerrainMesh->SetMaterial(SectionIndex, TerrainMaterial);
    }
}
