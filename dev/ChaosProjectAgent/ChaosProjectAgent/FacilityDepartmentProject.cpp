// ============================================================
// FacilityDepartmentProject.cpp
// Purpose: Implements department construction projects,
//          including project initialization, progression,
//          staffing information, and information retrieval.
// ============================================================

// ======================== Includes ==========================

#include "FacilityDepartmentProject.h"

#include <utility>

// ===================== Constructor ==========================

FacilityDepartmentProject::FacilityDepartmentProject(
    std::string name,
    int cost,
    int staffRequired,
    int duration,
    int type,
    std::vector<int> assigned_staff_ids
)
    : FacilityProject(name, duration),
    departmentType(type),
    creditCost(cost),
    requiredStaff(staffRequired),
    assignedStaffIds(std::move(assigned_staff_ids))
{
}

// ================= Project Lifecycle ========================

void FacilityDepartmentProject::advanceProject()
{
    advanceProjectProgress();
}

// ======================= Getters ===========================

int FacilityDepartmentProject::getDepartmentType() const
{
    return departmentType;
}

int FacilityDepartmentProject::getCreditCost() const
{
    return creditCost;
}

int FacilityDepartmentProject::getRequiredStaff() const
{
    return requiredStaff;
}

const std::vector<int>& FacilityDepartmentProject::getAssignedStaffIds() const
{
    return assignedStaffIds;
}
