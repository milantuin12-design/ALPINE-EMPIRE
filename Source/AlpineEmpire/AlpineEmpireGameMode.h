#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "AlpineEmpireGameMode.generated.h"

UCLASS()
class ALPINEEMPIRE_API AAlpineEmpireGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AAlpineEmpireGameMode();
    virtual void BeginPlay() override;

private:
    void BuildPlayableMountainWorld();
};