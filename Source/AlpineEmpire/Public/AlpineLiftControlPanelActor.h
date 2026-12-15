#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AlpineLiftControlPanelActor.generated.h"

class UAlpineLiftControlComponent;

UCLASS()
class ALPINEEMPIRE_API AAlpineLiftControlPanelActor : public AActor
{
    GENERATED_BODY()

public:
    AAlpineLiftControlPanelActor();

    UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category="Lift Panel")
    TObjectPtr<AActor> ControlledLiftActor;

    UFUNCTION(BlueprintCallable, Category="Lift Panel")
    bool PressStart();

    UFUNCTION(BlueprintCallable, Category="Lift Panel")
    void PressStop();

    UFUNCTION(BlueprintCallable, Category="Lift Panel")
    void PressEmergencyStop();

    UFUNCTION(BlueprintCallable, Category="Lift Panel")
    void PressReset();

    UFUNCTION(BlueprintCallable, Category="Lift Panel")
    void PressSpeedUp(float StepKmh = 0.5f);

    UFUNCTION(BlueprintCallable, Category="Lift Panel")
    void PressSpeedDown(float StepKmh = 0.5f);

    UFUNCTION(BlueprintCallable, Category="Lift Panel")
    void PressNightStorage(bool bStoreVehicles);

    UFUNCTION(BlueprintPure, Category="Lift Panel")
    FString GetDisplayedStatus() const;

private:
    UAlpineLiftControlComponent* GetLiftComponent() const;
};
