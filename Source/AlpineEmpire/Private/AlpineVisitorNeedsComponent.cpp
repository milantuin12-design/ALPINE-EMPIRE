#include "AlpineVisitorNeedsComponent.h"

UAlpineVisitorNeedsComponent::UAlpineVisitorNeedsComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UAlpineVisitorNeedsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
    const float Minutes = DeltaTime / 60.0f;
    if (Activity == EAlpineVisitorActivity::Skiing || Activity == EAlpineVisitorActivity::WaitingForLift ||
        Activity == EAlpineVisitorActivity::RidingLift)
    {
        Hunger = FMath::Clamp(Hunger + NeedIncreasePerMinute * Minutes, 0.0f, 100.0f);
        Thirst = FMath::Clamp(Thirst + NeedIncreasePerMinute * 1.25f * Minutes, 0.0f, 100.0f);
        Energy = FMath::Clamp(Energy - EnergyDrainPerMinute * Minutes, 0.0f, 100.0f);
    }
    else if (Activity == EAlpineVisitorActivity::Resting)
    {
        Energy = FMath::Clamp(Energy + 8.0f * Minutes, 0.0f, 100.0f);
    }
}

void UAlpineVisitorNeedsComponent::ConsumeFood(float HungerRecovery, float EnergyRecovery)
{
    Hunger = FMath::Clamp(Hunger - FMath::Max(0.0f, HungerRecovery), 0.0f, 100.0f);
    Energy = FMath::Clamp(Energy + FMath::Max(0.0f, EnergyRecovery), 0.0f, 100.0f);
}

void UAlpineVisitorNeedsComponent::DrinkWater(float ThirstRecovery)
{
    Thirst = FMath::Clamp(Thirst - FMath::Max(0.0f, ThirstRecovery), 0.0f, 100.0f);
}

void UAlpineVisitorNeedsComponent::Rest(float EnergyRecovery)
{
    Energy = FMath::Clamp(Energy + FMath::Max(0.0f, EnergyRecovery), 0.0f, 100.0f);
}
