#include "AlpineEconomySubsystem.h"

bool UAlpineEconomySubsystem::TrySpend(double Amount, const FString& Reason)
{
    if (Amount < 0.0 || !CanAfford(Amount)) return false;
    Finances.CurrentBalance -= Amount;
    Finances.DailyExpenses += Amount;
    RecentLedgerEntries.Add(FString::Printf(TEXT("Uitgave: %s (-%.2f)"), *Reason, Amount));
    return true;
}

void UAlpineEconomySubsystem::AddRevenue(double Amount, const FString& Reason)
{
    if (Amount <= 0.0) return;
    Finances.CurrentBalance += Amount;
    Finances.DailyRevenue += Amount;
    RecentLedgerEntries.Add(FString::Printf(TEXT("Inkomsten: %s (+%.2f)"), *Reason, Amount));
}

void UAlpineEconomySubsystem::AddExpense(double Amount, const FString& Reason)
{
    if (Amount <= 0.0) return;
    Finances.CurrentBalance -= Amount;
    Finances.DailyExpenses += Amount;
    RecentLedgerEntries.Add(FString::Printf(TEXT("Uitgave: %s (-%.2f)"), *Reason, Amount));
}

void UAlpineEconomySubsystem::RecordVisitor()
{
    ++Finances.VisitorsToday;
}

void UAlpineEconomySubsystem::CloseFinancialDay()
{
    RecentLedgerEntries.Add(FString::Printf(TEXT("Dag afgesloten. Resultaat: %.2f"), GetDailyProfit()));
    Finances.DailyRevenue = 0.0;
    Finances.DailyExpenses = 0.0;
    Finances.VisitorsToday = 0;
    if (RecentLedgerEntries.Num() > 200) RecentLedgerEntries.RemoveAt(0, RecentLedgerEntries.Num() - 200);
}
