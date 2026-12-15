#include "AlpineResortAssetComponent.h"

UAlpineResortAssetComponent::UAlpineResortAssetComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UAlpineResortAssetComponent::RenameAsset(const FString& NewName)
{
    const FString TrimmedName = NewName.TrimStartAndEnd();
    if (!TrimmedName.IsEmpty())
    {
        DisplayName = TrimmedName;
    }
}
