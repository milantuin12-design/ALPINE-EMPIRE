#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AlpineForestScatterActor.generated.h"

class UInstancedStaticMeshComponent;
class UStaticMesh;
class AAlpineMountainTerrainActor;

/** Places tree instances on suitable mountain slopes below the alpine tree line. */
UCLASS()
class ALPINEEMPIRE_API AAlpineForestScatterActor : public AActor
{
    GENERATED_BODY()

public:
    AAlpineForestScatterActor();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Forest")
    TObjectPtr<UInstancedStaticMeshComponent> TreeInstances;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Forest")
    TObjectPtr<AAlpineMountainTerrainActor> Terrain;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Forest")
    TObjectPtr<UStaticMesh> TreeMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Forest|Distribution", meta=(ClampMin="10.0"))
    float AverageTreeSpacingMeters = 90.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Forest|Distribution", meta=(ClampMin="0.0", ClampMax="1.0"))
    float TreeDensity = 0.62f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Forest|Distribution")
    float MinimumTreeElevationMeters = 850.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Forest|Distribution")
    float MaximumTreeElevationMeters = 2200.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Forest|Distribution", meta=(ClampMin="0.0", ClampMax="80.0"))
    float MaximumSlopeDegrees = 32.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Forest|Appearance")
    FVector MinimumTreeScale = FVector(0.8f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Forest|Appearance")
    FVector MaximumTreeScale = FVector(1.35f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Forest")
    int32 ForestSeed = 8917;

    UFUNCTION(BlueprintCallable, CallInEditor, Category="Forest")
    void GenerateForest();

protected:
    virtual void OnConstruction(const FTransform& Transform) override;
};
