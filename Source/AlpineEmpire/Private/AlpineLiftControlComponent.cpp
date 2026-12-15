#include "AlpineLiftControlComponent.h"
#include "AlpineWorldSimulationSubsystem.h"

UAlpineLiftControlComponent::UAlpineLiftControlComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UAlpineLiftControlComponent::BeginPlay()
{
    Super::BeginPlay();
    Configuration.PersonsPerVehicle = FMath::Clamp(Configuration.PersonsPerVehicle, 1, 100);
    Configuration.NumberOfVehicles = FMath::Clamp(Configuration.NumberOfVehicles, 1, 500);
    Configuration.OperatingSpeedKmh = FMath::Clamp(Configuration.OperatingSpeedKmh, 0.1f, 30.0f);
    CurrentSpeedKmh = 0.0f;
}

void UAlpineLiftControlComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (UWorld* World = GetWorld())
    {
        if (UAlpineWorldSimulationSubsystem* Simulation = World->GetSubsystem<UAlpineWorldSimulationSubsystem>())
        {
            if ((Status == EAlpineLiftStatus::Starting || Status == EAlpineLiftStatus::Running) &&
                Simulation->WindSpeedKmh > Configuration.MaximumWindSpeedKmh)
            {
                TargetSpeedKmh = 0.0f;
                CurrentSpeedKmh = 0.0f;
                SetStatus(EAlpineLiftStatus::WindHold);
            }
        }
    }

    if (Configuration.bUseAutomaticSchedule)
    {
        EvaluateAutomaticSchedule();
    }

    if (Status == EAlpineLiftStatus::Starting || Status == EAlpineLiftStatus::Running)
    {
        CurrentSpeedKmh = FMath::FInterpConstantTo(CurrentSpeedKmh, TargetSpeedKmh, DeltaTime, 2.0f);
        if (FMath::IsNearlyEqual(CurrentSpeedKmh, TargetSpeedKmh, 0.02f))
        {
            SetStatus(EAlpineLiftStatus::Running);
        }
    }
    else if (Status == EAlpineLiftStatus::Stopping || Status == EAlpineLiftStatus::Offline)
    {
        CurrentSpeedKmh = FMath::FInterpConstantTo(CurrentSpeedKmh, 0.0f, DeltaTime, 2.5f);
        if (CurrentSpeedKmh <= 0.02f)
        {
            CurrentSpeedKmh = 0.0f;
            if (Status == EAlpineLiftStatus::Stopping)
            {
                if (bPendingNightStorage)
                {
                    bPendingNightStorage = false;
                    SetStatus(EAlpineLiftStatus::NightStorage);
                }
                else
                {
                    SetStatus(EAlpineLiftStatus::Offline);
                }
            }
        }
    }
}

bool UAlpineLiftControlComponent::StartLift()
{
    if (Status == EAlpineLiftStatus::EmergencyStopped || Status == EAlpineLiftStatus::Maintenance ||
        Status == EAlpineLiftStatus::WindHold || Status == EAlpineLiftStatus::NightStorage)
    {
        return false;
    }

    TargetSpeedKmh = Configuration.OperatingSpeedKmh;
    SetStatus(EAlpineLiftStatus::Starting);
    return true;
}

void UAlpineLiftControlComponent::StopLift()
{
    if (Status == EAlpineLiftStatus::EmergencyStopped) return;
    TargetSpeedKmh = 0.0f;
    SetStatus(EAlpineLiftStatus::Stopping);
}

void UAlpineLiftControlComponent::EmergencyStopLift()
{
    TargetSpeedKmh = 0.0f;
    CurrentSpeedKmh = 0.0f;
    SetStatus(EAlpineLiftStatus::EmergencyStopped);
}

void UAlpineLiftControlComponent::ResetSafetyStop()
{
    if (Status == EAlpineLiftStatus::EmergencyStopped || Status == EAlpineLiftStatus::WindHold)
    {
        SetStatus(EAlpineLiftStatus::Offline);
    }
}

void UAlpineLiftControlComponent::SetLiftSpeed(float NewSpeedKmh)
{
    Configuration.OperatingSpeedKmh = FMath::Clamp(NewSpeedKmh, 0.1f, 30.0f);
    TargetSpeedKmh = Configuration.OperatingSpeedKmh;
    if (Status == EAlpineLiftStatus::Running || Status == EAlpineLiftStatus::Starting)
    {
        SetStatus(EAlpineLiftStatus::Starting);
    }
    OnSpeedChanged.Broadcast(Configuration.OperatingSpeedKmh);
}

void UAlpineLiftControlComponent::SetNightStorage(bool bStoreVehicles)
{
    if (!Configuration.bUseNightStorage) return;
    if (bStoreVehicles)
    {
        if (Status == EAlpineLiftStatus::Running || Status == EAlpineLiftStatus::Starting)
        {
            bPendingNightStorage = true;
            StopLift();
        }
        else
        {
            CurrentSpeedKmh = 0.0f;
            bPendingNightStorage = false;
            SetStatus(EAlpineLiftStatus::NightStorage);
        }
    }
    else if (Status == EAlpineLiftStatus::NightStorage)
    {
        bPendingNightStorage = false;
        SetStatus(EAlpineLiftStatus::Offline);
    }
}

void UAlpineLiftControlComponent::SetMaintenance(bool bInMaintenance)
{
    if (bInMaintenance)
    {
        StopLift();
        SetStatus(EAlpineLiftStatus::Maintenance);
    }
    else if (Status == EAlpineLiftStatus::Maintenance)
    {
        SetStatus(EAlpineLiftStatus::Offline);
    }
}

bool UAlpineLiftControlComponent::TryBoardPassenger()
{
    const int32 Capacity = Configuration.PersonsPerVehicle * Configuration.NumberOfVehicles;
    if (!IsLiftOperational() || CurrentPassengers >= Capacity) return false;
    ++CurrentPassengers;
    return true;
}

void UAlpineLiftControlComponent::RemovePassenger()
{
    CurrentPassengers = FMath::Max(0, CurrentPassengers - 1);
}

bool UAlpineLiftControlComponent::IsLiftOperational() const
{
    return Status == EAlpineLiftStatus::Running && CurrentSpeedKmh > 0.0f;
}

FString UAlpineLiftControlComponent::GetStatusText() const
{
    switch (Status)
    {
        case EAlpineLiftStatus::Offline: return TEXT("Uitgeschakeld");
        case EAlpineLiftStatus::Starting: return TEXT("Starten");
        case EAlpineLiftStatus::Running: return TEXT("In bedrijf");
        case EAlpineLiftStatus::Stopping: return TEXT("Stoppen");
        case EAlpineLiftStatus::EmergencyStopped: return TEXT("Noodstop");
        case EAlpineLiftStatus::WindHold: return TEXT("Windstop");
        case EAlpineLiftStatus::NightStorage: return TEXT("Nachtstalling");
        case EAlpineLiftStatus::Maintenance: return TEXT("Onderhoud");
        default: return TEXT("Onbekend");
    }
}

void UAlpineLiftControlComponent::SetStatus(EAlpineLiftStatus NewStatus)
{
    if (Status != NewStatus)
    {
        Status = NewStatus;
        OnStatusChanged.Broadcast(Status);
    }
}

bool UAlpineLiftControlComponent::IsWithinOpeningHours(float Hour, float OpenHour, float CloseHour) const
{
    if (OpenHour <= CloseHour) return Hour >= OpenHour && Hour < CloseHour;
    return Hour >= OpenHour || Hour < CloseHour;
}

void UAlpineLiftControlComponent::EvaluateAutomaticSchedule()
{
    UWorld* World = GetWorld();
    if (!World) return;
    UAlpineWorldSimulationSubsystem* Simulation = World->GetSubsystem<UAlpineWorldSimulationSubsystem>();
    if (!Simulation) return;

    const float Hour = Simulation->CurrentHour;
    const bool bDayOpen = IsWithinOpeningHours(Hour, Configuration.OpeningHour, Configuration.ClosingHour);
    const bool bNightOpen = Configuration.bAllowNightOperation &&
        IsWithinOpeningHours(Hour, Configuration.NightOpeningHour, Configuration.NightClosingHour);
    const bool bShouldRun = bDayOpen || bNightOpen;

    if (bShouldRun && (Status == EAlpineLiftStatus::Offline || Status == EAlpineLiftStatus::NightStorage))
    {
        if (Status == EAlpineLiftStatus::NightStorage) SetNightStorage(false);
        StartLift();
    }
    else if (!bShouldRun && (Status == EAlpineLiftStatus::Running || Status == EAlpineLiftStatus::Starting))
    {
        if (Configuration.bUseNightStorage) SetNightStorage(true);
        else StopLift();
    }
}
