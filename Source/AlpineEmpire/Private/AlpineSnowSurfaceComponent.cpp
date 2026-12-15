#include "AlpineSnowSurfaceComponent.h"

void UAlpineSnowSurfaceComponent::AddSnow(float AmountCm)
{
    if (AmountCm > 0.0f) SnowDepthCm += AmountCm;
}

void UAlpineSnowSurfaceComponent::Groom(float QualityGain)
{
    GroomingQuality = FMath::Clamp(GroomingQuality + FMath::Max(0.0f, QualityGain), 0.0f, 100.0f);
    TrafficWear = FMath::Clamp(TrafficWear - QualityGain * 0.5f, 0.0f, 100.0f);
}

void UAlpineSnowSurfaceComponent::ApplySkierTraffic(float Intensity)
{
    const float Wear = FMath::Max(0.0f, Intensity);
    TrafficWear = FMath::Clamp(TrafficWear + Wear, 0.0f, 100.0f);
    GroomingQuality = FMath::Clamp(GroomingQuality - Wear * 0.15f, 0.0f, 100.0f);
}

void UAlpineSnowSurfaceComponent::SetIceLevel(float NewIceLevel)
{
    IceLevel = FMath::Clamp(NewIceLevel, 0.0f, 100.0f);
}
