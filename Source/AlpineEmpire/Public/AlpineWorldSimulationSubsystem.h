#pragma once

#include "CoreMinimal.h"
#include "Subsystems/TickableWorldSubsystem.h"
#include "AlpineEmpireTypes.h"
#include "AlpineWorldSimulationSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FAlpineTimeChanged, int32, Day, int32, Hour, int32, Minute);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAlpineWeatherChanged, EAlpineWeather, NewWeather);

UCLASS()
class ALPINEEMPIRE_API UAlpineWorldSimulationSubsystem : public UTickableWorldSubsystem
{
    GENERATED_BODY()

public:
    virtual void Tick(float DeltaSeconds) override;
    virtual bool IsTickable() const override { return !IsTemplate(); }
    virtual TStatId GetStatId() const override;

    UPROPERTY(BlueprintAssignable, Category="Simulation")
    FAlpineTimeChanged OnTimeChanged;

    UPROPERTY(BlueprintAssignable, Category="Simulation")
    FAlpineWeatherChanged OnWeatherChanged;

    UPROPERTY(BlueprintReadOnly, Category="Simulation")
    int32 DayNumber = 1;

    UPROPERTY(BlueprintReadOnly, Category="Simulation")
    float CurrentHour = 8.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Simulation", meta=(ClampMin="0.0"))
    float GameMinutesPerRealSecond = 1.0f;

    UPROPERTY(BlueprintReadOnly, Category="Weather")
    EAlpineWeather CurrentWeather = EAlpineWeather::Sunny;

    UPROPERTY(BlueprintReadOnly, Category="Weather")
    float TemperatureC = -4.0f;

    UPROPERTY(BlueprintReadOnly, Category="Weather")
    float WindSpeedKmh = 8.0f;

    UPROPERTY(BlueprintReadOnly, Category="Weather")
    float SnowDepthCm = 80.0f;

    UFUNCTION(BlueprintCallable, Category="Simulation")
    void SetTime(int32 Hour, int32 Minute);

    UFUNCTION(BlueprintCallable, Category="Simulation")
    void SetTimeSpeed(float MinutesPerRealSecond);

    UFUNCTION(BlueprintCallable, Category="Weather")
    void SetWeather(EAlpineWeather NewWeather, float NewTemperatureC, float NewWindSpeedKmh);

    UFUNCTION(BlueprintPure, Category="Simulation")
    bool IsNight() const { return CurrentHour >= 18.0f || CurrentHour < 6.0f; }

    UFUNCTION(BlueprintPure, Category="Simulation")
    int32 GetHour() const { return FMath::FloorToInt(CurrentHour); }

    UFUNCTION(BlueprintPure, Category="Simulation")
    int32 GetMinute() const { return FMath::FloorToInt((CurrentHour - GetHour()) * 60.0f); }

private:
    float BroadcastAccumulator = 0.0f;
};
