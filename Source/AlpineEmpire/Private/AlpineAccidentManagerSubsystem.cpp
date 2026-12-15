#include "AlpineAccidentManagerSubsystem.h"
#include "AlpinePisteActor.h"
#include "AlpineResortAssetComponent.h"

int32 UAlpineAccidentManagerSubsystem::ReportAccident(AAlpinePisteActor* Piste, FVector Location, EAlpineAccidentSeverity Severity)
{
    FAlpineAccidentRecord Record;
    Record.AccidentId = Accidents.Num() > 0 ? Accidents.Last().AccidentId + 1 : 1;
    Record.Location = Location;
    Record.Severity = Severity;
    if (IsValid(Piste))
    {
        Record.PisteName = Piste->AssetIdentity ? Piste->AssetIdentity->DisplayName : Piste->GetName();
        if (Severity == EAlpineAccidentSeverity::Serious || Severity == EAlpineAccidentSeverity::Critical)
        {
            Piste->CloseForAccident();
            Record.bPisteClosed = true;
        }
    }
    Accidents.Add(Record);
    return Record.AccidentId;
}

bool UAlpineAccidentManagerSubsystem::SetAccidentStatus(int32 AccidentId, EAlpineAccidentStatus NewStatus)
{
    for (FAlpineAccidentRecord& Record : Accidents)
    {
        if (Record.AccidentId == AccidentId && Record.Status != EAlpineAccidentStatus::Resolved)
        {
            Record.Status = NewStatus;
            return true;
        }
    }
    return false;
}

bool UAlpineAccidentManagerSubsystem::ResolveAccident(int32 AccidentId, bool bInspectionPassed)
{
    if (!bInspectionPassed) return false;
    for (FAlpineAccidentRecord& Record : Accidents)
    {
        if (Record.AccidentId == AccidentId)
        {
            Record.Status = EAlpineAccidentStatus::Resolved;
            return true;
        }
    }
    return false;
}

int32 UAlpineAccidentManagerSubsystem::GetActiveAccidentCount() const
{
    int32 Count = 0;
    for (const FAlpineAccidentRecord& Record : Accidents)
    {
        if (Record.Status != EAlpineAccidentStatus::Resolved) ++Count;
    }
    return Count;
}
