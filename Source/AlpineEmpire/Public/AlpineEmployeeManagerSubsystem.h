#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "AlpineEmployeeManagerSubsystem.generated.h"

UENUM(BlueprintType)
enum class EAlpineEmployeeRole : uint8
{
    LiftOperator,
    PisteGroomer,
    SkiPatrol,
    RescueWorker,
    RestaurantWorker,
    MaintenanceWorker,
    SnowCannonOperator
};

UENUM(BlueprintType)
enum class EAlpineEmployeeStatus : uint8
{
    OffDuty,
    Available,
    Working,
    OnBreak,
    EmergencyDuty
};

USTRUCT(BlueprintType)
struct FAlpineEmployee
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString EmployeeName = TEXT("Nieuwe medewerker");

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    EAlpineEmployeeRole Role = EAlpineEmployeeRole::LiftOperator;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    EAlpineEmployeeStatus Status = EAlpineEmployeeStatus::Available;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(ClampMin="0.0"))
    float HourlyWage = 18.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(ClampMin="0", ClampMax="100"))
    int32 SkillLevel = 50;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString AssignedAssetIdentifier;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 ShiftStartHour = 8;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 ShiftEndHour = 16;
};

UCLASS()
class ALPINEEMPIRE_API UAlpineEmployeeManagerSubsystem : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadOnly, Category="Staff")
    TArray<FAlpineEmployee> Employees;

    UFUNCTION(BlueprintCallable, Category="Staff")
    int32 HireEmployee(const FAlpineEmployee& NewEmployee);

    UFUNCTION(BlueprintCallable, Category="Staff")
    bool AssignEmployee(int32 EmployeeIndex, const FString& AssetIdentifier);

    UFUNCTION(BlueprintCallable, Category="Staff")
    bool SetEmployeeStatus(int32 EmployeeIndex, EAlpineEmployeeStatus NewStatus);

    UFUNCTION(BlueprintCallable, Category="Staff")
    int32 GetWorkingEmployeeCount() const;

    UFUNCTION(BlueprintPure, Category="Staff")
    float GetEstimatedDailyPayroll() const;
};
