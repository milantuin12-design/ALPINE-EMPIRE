#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AlpineVisitorNeedsComponent.generated.h"

UENUM(BlueprintType)
enum class EAlpineVisitorActivity : uint8
{
    Arriving,
    BuyingPass,
    ChoosingLift,
    WaitingForLift,
    RidingLift,
    Skiing,
    Resting,
    Eating,
    Leaving,
    Injured
};

UCLASS(ClassGroup=(AlpineEmpire), meta=(BlueprintSpawnableComponent))
class ALPINEEMPIRE_API UAlpineVisitorNeedsComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UAlpineVisitorNeedsComponent();

    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Visitor", meta=(ClampMin="0", ClampMax="100"))
    float Hunger = 10.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Visitor", meta=(ClampMin="0", ClampMax="100"))
    float Thirst = 10.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Visitor", meta=(ClampMin="0", ClampMax="100"))
    float Energy = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Visitor")
    EAlpineVisitorActivity Activity = EAlpineVisitorActivity::Arriving;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Visitor")
    float NeedIncreasePerMinute = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Visitor")
    float EnergyDrainPerMinute = 1.5f;

    UFUNCTION(BlueprintCallable, Category="Visitor")
    void ConsumeFood(float HungerRecovery, float EnergyRecovery);

    UFUNCTION(BlueprintCallable, Category="Visitor")
    void DrinkWater(float ThirstRecovery);

    UFUNCTION(BlueprintCallable, Category="Visitor")
    void Rest(float EnergyRecovery);

    UFUNCTION(BlueprintPure, Category="Visitor")
    bool ShouldSeekRestaurant() const { return Hunger >= 70.0f || Thirst >= 70.0f; }

    UFUNCTION(BlueprintPure, Category="Visitor")
    bool ShouldTakeBreak() const { return Energy <= 25.0f; }
};
