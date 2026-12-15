#include "AlpineWorldSimulationSubsystem.h"
#include "Stats/Stats.h"

void UAlpineWorldSimulationSubsystem::Tick(float DeltaSeconds)
{
    if (GameMinutesPerRealSecond <= 0.0f || DeltaSeconds <= 0.0f)
    {
        return;
    }

    const float PreviousHour = CurrentHour;
    CurrentHour += (DeltaSeconds * GameMinutesPerRealSecond) / 60.0f;

    while (CurrentHour >= 24.0f)
    {
        CurrentHour -= 24.0f;
        ++DayNumber;
    }

    BroadcastAccumulator += DeltaSeconds;
    if (BroadcastAccumulator >= 1.0f || FMath::FloorToInt(PreviousHour * 60.0f) != FMath::FloorToInt(CurrentHour * 60.0f))
    {
        BroadcastAccumulator = 0.0f;
        OnTimeChanged.Broadcast(DayNumber, GetHour(), GetMinute());
    }
}

TStatId UAlpineWorldSimulationSubsystem::GetStatId() const
{
    RETURN_QUICK_DECLARE_CYCLE_STAT(UAlpineWorldSimulationSubsystem, STATGROUP_Tickables);
}

void UAlpineWorldSimulationSubsystem::SetTime(int32 Hour, int32 Minute)
{
    CurrentHour = FMath::Clamp(Hour, 0, 23) + FMath::Clamp(Minute, 0, 59) / 60.0f;
    OnTimeChanged.Broadcast(DayNumber, GetHour(), GetMinute());
}

void UAlpineWorldSimulationSubsystem::SetTimeSpeed(float MinutesPerRealSecond)
{
    GameMinutesPerRealSecond = FMath::Max(0.0f, MinutesPerRealSecond);
}

void UAlpineWorldSimulationSubsystem::SetWeather(EAlpineWeather NewWeather, float NewTemperatureC, float NewWindSpeedKmh)
{
    CurrentWeather = NewWeather;
    TemperatureC = NewTemperatureC;
    WindSpeedKmh = FMath::Max(0.0f, NewWindSpeedKmh);
    OnWeatherChanged.Broadcast(CurrentWeather);
}
