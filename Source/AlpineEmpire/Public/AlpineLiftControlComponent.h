#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AlpineEmpireTypes.h"
#include "AlpineLiftControlComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAlpineLiftStatusChanged, EAlpineLiftStatus, NewStatus);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAlpineLiftSpeedChanged, float, NewSpeed);

UCLASS(ClassGroup=(AlpineEmpire), meta=(BlueprintSpawnableComponent))
class ALPINEEMPIRE_API UAlpineLiftControlComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UAlpineLiftControlComponent();

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lift")
    FAlpineLiftConfiguration Configuration;

    UPROPERTY(BlueprintReadOnly, Category="Lift")
    EAlpineLiftStatus Status = EAlpineLiftStatus::Offline;

    UPROPERTY(BlueprintReadOnly, Category="Lift")
    float CurrentSpeedKmh = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category="Lift")
    int32 CurrentPassengers = 0;

    UPROPERTY(BlueprintAssignable, Category="Lift")
    FAlpineLiftStatusChanged OnStatusChanged;

    UPROPERTY(BlueprintAssignable, Category="Lift")
    FAlpineLiftSpeedChanged OnSpeedChanged;

    UFUNCTION(BlueprintCallable, Category="Lift|Controls")
    bool StartLift();

    UFUNCTION(BlueprintCallable, Category="Lift|Controls")
    void StopLift();

    UFUNCTION(BlueprintCallable, Category="Lift|Controls")
    void EmergencyStopLift();

    UFUNCTION(BlueprintCallable, Category="Lift|Controls")
    void ResetSafetyStop();

    UFUNCTION(BlueprintCallable, Category="Lift|Controls")
    void SetLiftSpeed(float NewSpeedKmh);

    UFUNCTION(BlueprintCallable, Category="Lift|Controls")
    void SetNightStorage(bool bStoreVehicles);

    UFUNCTION(BlueprintCallable, Category="Lift|Controls")
    void SetMaintenance(bool bInMaintenance);

    UFUNCTION(BlueprintCallable, Category="Lift|Operations")
    bool TryBoardPassenger();

    UFUNCTION(BlueprintCallable, Category="Lift|Operations")
    void RemovePassenger();

    UFUNCTION(BlueprintPure, Category="Lift")
    bool IsLiftOperational() const;

    UFUNCTION(BlueprintPure, Category="Lift")
    FString GetStatusText() const;

private:
    void SetStatus(EAlpineLiftStatus NewStatus);
    bool IsWithinOpeningHours(float Hour, float OpenHour, float CloseHour) const;
    void EvaluateAutomaticSchedule();
    float TargetSpeedKmh = 0.0f;
    bool bPendingNightStorage = false;
};
