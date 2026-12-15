#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AlpineLiftInfrastructureActor.generated.h"

class USplineComponent;
class USplineMeshComponent;
class UInstancedStaticMeshComponent;
class UStaticMesh;
class UAlpineLiftControlComponent;
class UStaticMeshComponent;

/**
 * Visual lift route: cable spline, support towers and moving cabins/chairs.
 * Author the route as a closed loop for continuous circulation through both stations.
 */
UCLASS()
class ALPINEEMPIRE_API AAlpineLiftInfrastructureActor : public AActor
{
    GENERATED_BODY()

public:
    AAlpineLiftInfrastructureActor();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Lift")
    TObjectPtr<USplineComponent> CableRoute;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Lift")
    TObjectPtr<UAlpineLiftControlComponent> LiftControl;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Lift|Infrastructure")
    TObjectPtr<UInstancedStaticMeshComponent> TowerInstances;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lift|Infrastructure")
    TObjectPtr<UStaticMesh> CableMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lift|Infrastructure")
    TObjectPtr<UStaticMesh> TowerMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lift|Vehicles")
    TObjectPtr<UStaticMesh> VehicleMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lift|Infrastructure", meta=(ClampMin="10.0"))
    float TowerSpacingMeters = 120.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lift|Infrastructure")
    float CableThicknessScale = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lift|Vehicles")
    FVector VehicleScale = FVector(1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lift|Vehicles")
    float VehicleVerticalOffsetCm = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lift|Vehicles")
    bool bVehiclesVisibleInEditor = true;

    UFUNCTION(BlueprintCallable, CallInEditor, Category="Lift|Infrastructure")
    void RebuildLiftVisuals();

protected:
    virtual void OnConstruction(const FTransform& Transform) override;
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    UPROPERTY(Transient)
    TArray<TObjectPtr<USplineMeshComponent>> CableSegments;

    UPROPERTY(Transient)
    TArray<TObjectPtr<UStaticMeshComponent>> Vehicles;

    TArray<float> VehicleDistances;
    TArray<int32> VehicleDirections;

    void ClearGeneratedVisuals();
    void BuildCable();
    void BuildTowers();
    void BuildVehicles();
    void UpdateVehicles(float DeltaSeconds);
};
