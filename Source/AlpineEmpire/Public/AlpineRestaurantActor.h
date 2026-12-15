#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AlpineRestaurantActor.generated.h"

class UAlpineResortAssetComponent;
class UAlpineVisitorNeedsComponent;

UCLASS()
class ALPINEEMPIRE_API AAlpineRestaurantActor : public AActor
{
    GENERATED_BODY()

public:
    AAlpineRestaurantActor();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Restaurant")
    TObjectPtr<UAlpineResortAssetComponent> AssetIdentity;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Restaurant", meta=(ClampMin="1"))
    int32 SeatCapacity = 80;

    UPROPERTY(BlueprintReadOnly, Category="Restaurant")
    int32 OccupiedSeats = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Restaurant")
    float MealPrice = 18.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Restaurant")
    float HungerRecovery = 45.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Restaurant")
    float EnergyRecovery = 20.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Restaurant")
    int32 MealsInStock = 250;

    UFUNCTION(BlueprintCallable, Category="Restaurant")
    bool TrySeatGuest();

    UFUNCTION(BlueprintCallable, Category="Restaurant")
    void ReleaseSeat();

    UFUNCTION(BlueprintCallable, Category="Restaurant")
    bool ServeMeal(AActor* Guest);

    UFUNCTION(BlueprintPure, Category="Restaurant")
    int32 GetFreeSeats() const { return FMath::Max(0, SeatCapacity - OccupiedSeats); }
};
