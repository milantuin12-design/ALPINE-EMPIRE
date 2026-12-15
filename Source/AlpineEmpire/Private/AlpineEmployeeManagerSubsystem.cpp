#include "AlpineEmployeeManagerSubsystem.h"

int32 UAlpineEmployeeManagerSubsystem::HireEmployee(const FAlpineEmployee& NewEmployee)
{
    FAlpineEmployee Employee = NewEmployee;
    Employee.EmployeeName = Employee.EmployeeName.TrimStartAndEnd();
    if (Employee.EmployeeName.IsEmpty()) return INDEX_NONE;
    Employee.HourlyWage = FMath::Max(0.0f, Employee.HourlyWage);
    Employee.SkillLevel = FMath::Clamp(Employee.SkillLevel, 0, 100);
    Employees.Add(Employee);
    return Employees.Num() - 1;
}

bool UAlpineEmployeeManagerSubsystem::AssignEmployee(int32 EmployeeIndex, const FString& AssetIdentifier)
{
    if (!Employees.IsValidIndex(EmployeeIndex) || AssetIdentifier.TrimStartAndEnd().IsEmpty()) return false;
    Employees[EmployeeIndex].AssignedAssetIdentifier = AssetIdentifier;
    Employees[EmployeeIndex].Status = EAlpineEmployeeStatus::Working;
    return true;
}

bool UAlpineEmployeeManagerSubsystem::SetEmployeeStatus(int32 EmployeeIndex, EAlpineEmployeeStatus NewStatus)
{
    if (!Employees.IsValidIndex(EmployeeIndex)) return false;
    Employees[EmployeeIndex].Status = NewStatus;
    return true;
}

int32 UAlpineEmployeeManagerSubsystem::GetWorkingEmployeeCount() const
{
    int32 Count = 0;
    for (const FAlpineEmployee& Employee : Employees)
    {
        if (Employee.Status == EAlpineEmployeeStatus::Working ||
            Employee.Status == EAlpineEmployeeStatus::EmergencyDuty) ++Count;
    }
    return Count;
}

float UAlpineEmployeeManagerSubsystem::GetEstimatedDailyPayroll() const
{
    float Total = 0.0f;
    for (const FAlpineEmployee& Employee : Employees)
    {
        const int32 ShiftHours = (Employee.ShiftEndHour - Employee.ShiftStartHour + 24) % 24;
        Total += Employee.HourlyWage * (ShiftHours == 0 ? 8 : ShiftHours);
    }
    return Total;
}
