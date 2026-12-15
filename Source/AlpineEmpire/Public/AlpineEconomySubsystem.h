#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "AlpineEconomySubsystem.generated.h"

USTRUCT(BlueprintType)
struct FAlpineFinancialSummary
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly)
    double CurrentBalance = 2500000.0;

    UPROPERTY(BlueprintReadOnly)
    double DailyRevenue = 0.0;

    UPROPERTY(BlueprintReadOnly)
    double DailyExpenses = 0.0;

    UPROPERTY(BlueprintReadOnly)
    int32 VisitorsToday = 0;
};

UCLASS()
class ALPINEEMPIRE_API UAlpineEconomySubsystem : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadOnly, Category="Economy")
    FAlpineFinancialSummary Finances;

    UFUNCTION(BlueprintCallable, Category="Economy")
    bool TrySpend(double Amount, const FString& Reason);

    UFUNCTION(BlueprintCallable, Category="Economy")
    void AddRevenue(double Amount, const FString& Reason);

    UFUNCTION(BlueprintCallable, Category="Economy")
    void AddExpense(double Amount, const FString& Reason);

    UFUNCTION(BlueprintCallable, Category="Economy")
    void RecordVisitor();

    UFUNCTION(BlueprintCallable, Category="Economy")
    void CloseFinancialDay();

    UFUNCTION(BlueprintPure, Category="Economy")
    double GetDailyProfit() const { return Finances.DailyRevenue - Finances.DailyExpenses; }

    UFUNCTION(BlueprintPure, Category="Economy")
    bool CanAfford(double Amount) const { return Amount >= 0.0 && Finances.CurrentBalance >= Amount; }

private:
    UPROPERTY()
    TArray<FString> RecentLedgerEntries;
};
