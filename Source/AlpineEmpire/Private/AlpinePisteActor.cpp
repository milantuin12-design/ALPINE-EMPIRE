#include "AlpinePisteActor.h"
#include "Components/SplineComponent.h"
#include "AlpineResortAssetComponent.h"

AAlpinePisteActor::AAlpinePisteActor()
{
    PrimaryActorTick.bCanEverTick = false;
    RouteSpline = CreateDefaultSubobject<USplineComponent>(TEXT("PisteRoute"));
    SetRootComponent(RouteSpline);
    AssetIdentity = CreateDefaultSubobject<UAlpineResortAssetComponent>(TEXT("AssetIdentity"));
    AssetIdentity->Category = EAlpineAssetCategory::Piste;
}

void AAlpinePisteActor::CloseForAccident()
{
    Status = EAlpinePisteStatus::ClosedForAccident;
}

void AAlpinePisteActor::CloseForMaintenance()
{
    Status = EAlpinePisteStatus::ClosedForMaintenance;
}

bool AAlpinePisteActor::ReopenPiste(bool bInspectionPassed)
{
    if (!bInspectionPassed || Status == EAlpinePisteStatus::Open) return false;
    Status = EAlpinePisteStatus::Open;
    return true;
}

float AAlpinePisteActor::GetPisteLengthMeters() const
{
    return RouteSpline ? RouteSpline->GetSplineLength() / 100.0f : 0.0f;
}
