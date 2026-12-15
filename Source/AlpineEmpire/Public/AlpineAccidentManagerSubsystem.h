#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "AlpineAccidentManagerSubsystem.generated.h"

class AAlpinePisteActor;

UENUM(BlueprintType)
enum class EAlpineAccidentSeverity : uint8
{
    Minor,
    Moderate,
    Serious,
    Critical
};

UENUM(BlueprintType)
enum class EAlpineAccidentStatus : uint8
{
    Reported,
    RescueDispatched,
    Treatment,
    Resolved
};

USTRUCT(BlueprintType)
struct FAlpineAccidentRecord
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly)
    int32 AccidentId = INDEX_NONE;

    UPROPERTY(BlueprintReadOnly)
    FVector Location = FVector::ZeroVector;

    UPROPERTY(BlueprintReadOnly)
    EAlpineAccidentSeverity Severity = EAlpineAccidentSeverity::Minor;

    UPROPERTY(BlueprintReadOnly)
    EAlpineAccidentStatus Status = EAlpineAccidentStatus::Reported;

    UPROPERTY(BlueprintReadOnly)
    FString PisteName;

    UPROPERTY(BlueprintReadOnly)
    bool bPisteClosed = false;
};

UCLASS()
class ALPINEEMPIRE_API UAlpineAccidentManagerSubsystem : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadOnly, Category="Safety")
    TArray<FAlpineAccidentRecord> Accidents;

    UFUNCTION(BlueprintCallable, Category="Safety")
    int32 ReportAccident(AAlpinePisteActor* Piste, FVector Location, EAlpineAccidentSeverity Severity);

    UFUNCTION(BlueprintCallable, Category="Safety")
    bool SetAccidentStatus(int32 AccidentId, EAlpineAccidentStatus NewStatus);

    UFUNCTION(BlueprintCallable, Category="Safety")
    bool ResolveAccident(int32 AccidentId, bool bInspectionPassed);

    UFUNCTION(BlueprintPure, Category="Safety")
    int32 GetActiveAccidentCount() const;
};
