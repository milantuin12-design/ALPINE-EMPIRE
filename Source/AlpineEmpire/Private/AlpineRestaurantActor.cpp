#include "AlpineRestaurantActor.h"
#include "AlpineResortAssetComponent.h"
#include "AlpineVisitorNeedsComponent.h"
#include "AlpineEconomySubsystem.h"

AAlpineRestaurantActor::AAlpineRestaurantActor()
{
    PrimaryActorTick.bCanEverTick = false;
    AssetIdentity = CreateDefaultSubobject<UAlpineResortAssetComponent>(TEXT("AssetIdentity"));
    AssetIdentity->Category = EAlpineAssetCategory::Restaurant;
}

bool AAlpineRestaurantActor::TrySeatGuest()
{
    if (OccupiedSeats >= FMath::Max(1, SeatCapacity)) return false;
    ++OccupiedSeats;
    return true;
}

void AAlpineRestaurantActor::ReleaseSeat()
{
    OccupiedSeats = FMath::Max(0, OccupiedSeats - 1);
}

bool AAlpineRestaurantActor::ServeMeal(AActor* Guest)
{
    if (!IsValid(Guest) || MealsInStock <= 0) return false;
    UAlpineVisitorNeedsComponent* Needs = Guest->FindComponentByClass<UAlpineVisitorNeedsComponent>();
    if (!Needs) return false;

    UWorld* World = GetWorld();
    UAlpineEconomySubsystem* Economy = World ? World->GetSubsystem<UAlpineEconomySubsystem>() : nullptr;
    if (Economy && !Economy->CanAfford(MealPrice)) return false;

    if (Economy) Economy->AddRevenue(MealPrice, TEXT("Restaurantverkopen"));
    Needs->ConsumeFood(HungerRecovery, EnergyRecovery);
    --MealsInStock;
    return true;
}
