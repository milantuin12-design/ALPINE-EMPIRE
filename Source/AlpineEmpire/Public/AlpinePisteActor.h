#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AlpineEmpireTypes.h"
#include "AlpinePisteActor.generated.h"

class USplineComponent;
class USplineMeshComponent;
class UStaticMesh;
class UMaterialInterface;
class UAlpineResortAssetComponent;

UCLASS()
class ALPINEEMPIRE_API AAlpinePisteActor : public AActor
{
    GENERATED_BODY()

public:
    AAlpinePisteActor();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Piste")
    TObjectPtr<USplineComponent> RouteSpline;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Piste")
    TObjectPtr<UAlpineResortAssetComponent> AssetIdentity;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Piste")
    EAlpinePisteDifficulty Difficulty = EAlpinePisteDifficulty::Blue;

    UPROPERTY(BlueprintReadOnly, Category="Piste")
    EAlpinePisteStatus Status = EAlpinePisteStatus::Open;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Piste")
    bool bEveningSkiing = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Piste", meta=(ClampMin="0.0", ClampMax="24.0"))
    float EveningOpeningHour = 18.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Piste", meta=(ClampMin="0.0", ClampMax="24.0"))
    float EveningClosingHour = 21.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Piste|3D Surface")
    TObjectPtr<UStaticMesh> PisteSurfaceMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Piste|3D Surface")
    TObjectPtr<UMaterialInterface> PisteSurfaceMaterial;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Piste|3D Surface", meta=(ClampMin="0.1"))
    float PisteWidthScale = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Piste|3D Surface", meta=(ClampMin="2.0"))
    float SurfaceSegmentLengthMeters = 20.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Piste|3D Surface")
    bool bSurfaceCollisionEnabled = true;

    UFUNCTION(BlueprintCallable, CallInEditor, Category="Piste|3D Surface")
    void RebuildPisteSurface();

    UFUNCTION(BlueprintCallable, Category="Piste")
    void CloseForAccident();

    UFUNCTION(BlueprintCallable, Category="Piste")
    void CloseForMaintenance();

    UFUNCTION(BlueprintCallable, Category="Piste")
    bool ReopenPiste(bool bInspectionPassed);

    UFUNCTION(BlueprintPure, Category="Piste")
    bool IsPisteOpen() const { return Status == EAlpinePisteStatus::Open; }

    UFUNCTION(BlueprintPure, Category="Piste")
    float GetPisteLengthMeters() const;

protected:
    virtual void OnConstruction(const FTransform& Transform) override;

private:
    UPROPERTY(Transient)
    TArray<TObjectPtr<USplineMeshComponent>> GeneratedSurfaceSegments;

    void ClearGeneratedSurface();
};
