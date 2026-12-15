#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AlpineMountainTerrainActor.generated.h"

class UProceduralMeshComponent;
class UMaterialInterface;

/**
 * Chunked procedural Alpine terrain foundation.
 * Generates broad ridgelines, mountain massifs, valleys and smaller surface variation.
 */
UCLASS()
class ALPINEEMPIRE_API AAlpineMountainTerrainActor : public AActor
{
    GENERATED_BODY()

public:
    AAlpineMountainTerrainActor();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Terrain")
    TObjectPtr<UProceduralMeshComponent> TerrainMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Size", meta=(ClampMin="1", ClampMax="32"))
    int32 ChunksPerSide = 12;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Size", meta=(ClampMin="2", ClampMax="32"))
    int32 CellsPerChunk = 8;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Size", meta=(ClampMin="1000.0"))
    float ChunkSizeMeters = 800.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Shape", meta=(ClampMin="100.0"))
    float BaseElevationMeters = 900.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Shape", meta=(ClampMin="100.0"))
    float MountainReliefMeters = 1500.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Shape", meta=(ClampMin="0.0", ClampMax="1.0"))
    float RidgeSharpness = 0.72f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Shape")
    int32 TerrainSeed = 4172;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Rendering")
    TObjectPtr<UMaterialInterface> TerrainMaterial;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Collision")
    bool bGenerateCollision = true;

    UFUNCTION(BlueprintCallable, CallInEditor, Category="Terrain")
    void GenerateMountainRange();

    UFUNCTION(BlueprintCallable, Category="Terrain")
    void ClearMountainRange();

    UFUNCTION(BlueprintPure, Category="Terrain")
    float GetElevationAtLocalXY(float XMeters, float YMeters) const;

    UFUNCTION(BlueprintPure, Category="Terrain")
    FVector GetSurfaceNormalAtLocalXY(float XMeters, float YMeters) const;

protected:
    virtual void OnConstruction(const FTransform& Transform) override;

private:
    float SampleElevation(float X, float Y) const;
    float SampleNoise(float X, float Y, float Frequency, int32 Salt) const;
    void BuildChunk(int32 ChunkX, int32 ChunkY, int32 SectionIndex);
};
