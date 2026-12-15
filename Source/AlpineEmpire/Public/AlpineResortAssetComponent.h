#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AlpineEmpireTypes.h"
#include "AlpineResortAssetComponent.generated.h"

UCLASS(ClassGroup=(AlpineEmpire), meta=(BlueprintSpawnableComponent))
class ALPINEEMPIRE_API UAlpineResortAssetComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UAlpineResortAssetComponent();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Resort Asset")
    FString DisplayName = TEXT("Nieuw resortonderdeel");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Resort Asset")
    EAlpineAssetCategory Category = EAlpineAssetCategory::Facility;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Resort Asset")
    FString AssetIdentifier;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Resort Asset", meta=(ClampMin="0.0"))
    float DailyMaintenanceCost = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Resort Asset")
    bool bPlayerOwned = true;

    UFUNCTION(BlueprintCallable, Category="Resort Asset")
    void RenameAsset(const FString& NewName);

    UFUNCTION(BlueprintPure, Category="Resort Asset")
    FString GetAssetName() const { return DisplayName; }
};
