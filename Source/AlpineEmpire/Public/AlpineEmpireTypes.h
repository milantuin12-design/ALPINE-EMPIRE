#pragma once

#include "CoreMinimal.h"
#include "AlpineEmpireTypes.generated.h"

UENUM(BlueprintType)
enum class EAlpineWeather : uint8
{
    Sunny,
    Cloudy,
    Snowing,
    HeavySnow,
    Blizzard,
    Fog
};

UENUM(BlueprintType)
enum class EAlpineLiftType : uint8
{
    Gondola,
    Chairlift,
    AnchorLift,
    PlatterLift,
    MagicCarpet
};

UENUM(BlueprintType)
enum class EAlpineLiftStatus : uint8
{
    Offline,
    Starting,
    Running,
    Stopping,
    EmergencyStopped,
    WindHold,
    NightStorage,
    Maintenance
};

UENUM(BlueprintType)
enum class EAlpinePisteDifficulty : uint8
{
    Green,
    Blue,
    Red,
    Black,
    Yellow
};

UENUM(BlueprintType)
enum class EAlpinePisteStatus : uint8
{
    Open,
    Grooming,
    ClosedForAccident,
    ClosedForMaintenance,
    ClosedByOperator
};

UENUM(BlueprintType)
enum class EAlpineAssetCategory : uint8
{
    Lift,
    Piste,
    Restaurant,
    SnowCannon,
    Groomer,
    Decoration,
    Facility
};

USTRUCT(BlueprintType)
struct FAlpineLiftConfiguration
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lift")
    FString DisplayName = TEXT("Nieuwe lift");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lift")
    EAlpineLiftType Type = EAlpineLiftType::Chairlift;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lift", meta=(ClampMin="1", ClampMax="100"))
    int32 PersonsPerVehicle = 4;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lift", meta=(ClampMin="1", ClampMax="500"))
    int32 NumberOfVehicles = 60;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lift", meta=(ClampMin="0.1", ClampMax="30.0"))
    float OperatingSpeedKmh = 5.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lift")
    float OpeningHour = 8.5f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lift")
    float ClosingHour = 16.5f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lift")
    bool bUseAutomaticSchedule = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lift")
    bool bAllowNightOperation = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lift")
    float NightOpeningHour = 18.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lift")
    float NightClosingHour = 21.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lift")
    bool bUseNightStorage = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lift")
    float MaximumWindSpeedKmh = 60.0f;
};
