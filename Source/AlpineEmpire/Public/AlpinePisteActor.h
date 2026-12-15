#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AlpineEmpireTypes.h"
#include "AlpinePisteActor.generated.h"

class USplineComponent;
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
};
