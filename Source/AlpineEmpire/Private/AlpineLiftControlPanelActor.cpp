#include "AlpineLiftControlPanelActor.h"
#include "AlpineLiftControlComponent.h"

AAlpineLiftControlPanelActor::AAlpineLiftControlPanelActor()
{
    PrimaryActorTick.bCanEverTick = false;
}

UAlpineLiftControlComponent* AAlpineLiftControlPanelActor::GetLiftComponent() const
{
    return IsValid(ControlledLiftActor) ? ControlledLiftActor->FindComponentByClass<UAlpineLiftControlComponent>() : nullptr;
}

bool AAlpineLiftControlPanelActor::PressStart()
{
    if (UAlpineLiftControlComponent* Lift = GetLiftComponent()) return Lift->StartLift();
    return false;
}

void AAlpineLiftControlPanelActor::PressStop()
{
    if (UAlpineLiftControlComponent* Lift = GetLiftComponent()) Lift->StopLift();
}

void AAlpineLiftControlPanelActor::PressEmergencyStop()
{
    if (UAlpineLiftControlComponent* Lift = GetLiftComponent()) Lift->EmergencyStopLift();
}

void AAlpineLiftControlPanelActor::PressReset()
{
    if (UAlpineLiftControlComponent* Lift = GetLiftComponent()) Lift->ResetSafetyStop();
}

void AAlpineLiftControlPanelActor::PressSpeedUp(float StepKmh)
{
    if (UAlpineLiftControlComponent* Lift = GetLiftComponent())
        Lift->SetLiftSpeed(Lift->Configuration.OperatingSpeedKmh + FMath::Max(0.0f, StepKmh));
}

void AAlpineLiftControlPanelActor::PressSpeedDown(float StepKmh)
{
    if (UAlpineLiftControlComponent* Lift = GetLiftComponent())
        Lift->SetLiftSpeed(Lift->Configuration.OperatingSpeedKmh - FMath::Max(0.0f, StepKmh));
}

void AAlpineLiftControlPanelActor::PressNightStorage(bool bStoreVehicles)
{
    if (UAlpineLiftControlComponent* Lift = GetLiftComponent()) Lift->SetNightStorage(bStoreVehicles);
}

FString AAlpineLiftControlPanelActor::GetDisplayedStatus() const
{
    if (const UAlpineLiftControlComponent* Lift = GetLiftComponent()) return Lift->GetStatusText();
    return TEXT("Geen lift gekoppeld");
}
