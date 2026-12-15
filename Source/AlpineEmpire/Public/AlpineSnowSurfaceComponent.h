#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AlpineSnowSurfaceComponent.generated.h"

UCLASS(ClassGroup=(AlpineEmpire), meta=(BlueprintSpawnableComponent))
class ALPINEEMPIRE_API UAlpineSnowSurfaceComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Snow", meta=(ClampMin="0.0"))
    float SnowDepthCm = 80.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Snow", meta=(ClampMin="0.0", ClampMax="100.0"))
    float GroomingQuality = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Snow", meta=(ClampMin="0.0", ClampMax="100.0"))
    float IceLevel = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Snow", meta=(ClampMin="0.0", ClampMax="100.0"))
    float TrafficWear = 0.0f;

    UFUNCTION(BlueprintCallable, Category="Snow")
    void AddSnow(float AmountCm);

    UFUNCTION(BlueprintCallable, Category="Snow")
    void Groom(float QualityGain);

    UFUNCTION(BlueprintCallable, Category="Snow")
    void ApplySkierTraffic(float Intensity);

    UFUNCTION(BlueprintCallable, Category="Snow")
    void SetIceLevel(float NewIceLevel);

    UFUNCTION(BlueprintPure, Category="Snow")
    bool IsSkiable() const { return SnowDepthCm >= 10.0f && IceLevel < 90.0f; }
};
