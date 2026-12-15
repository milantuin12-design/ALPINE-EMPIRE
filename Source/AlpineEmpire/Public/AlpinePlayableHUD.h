#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "AlpinePlayableHUD.generated.h"

UCLASS()
class ALPINEEMPIRE_API AAlpinePlayableHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};