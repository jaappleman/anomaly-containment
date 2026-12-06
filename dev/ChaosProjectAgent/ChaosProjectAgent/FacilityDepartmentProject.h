
#pragma once

// ============================================================
// FacilityDepartmentProject.h
// Purpose: Implements department construction projects,
//          including project initialization, progression,
//          staffing information, and information retrieval.
// ============================================================

// ======================== Includes ==========================

#include "FacilityProject.h"

#include <string>
#include <vector>

// ===================== Class Declaration ====================

class FacilityDepartmentProject : public FacilityProject
{
private:
    // ================= Department Information ================

    int departmentType;
    int creditCost;
    int requiredStaff;

    // ================= Assigned Personnel ==================

    std::vector<int> assignedStaffIds;

public:
    // ================= Project Lifecycle ==================

    void advanceProject() override;

    // ===================== Constructor ======================

    FacilityDepartmentProject(
        std::string name,
        int cost,
        int staffRequired,
        int duration,
        int type,
        std::vector<int> assigned_staff_ids
    );

    // ======================= Getters ========================

    int getDepartmentType() const;
    int getCreditCost() const;
    int getRequiredStaff() const;

    const std::vector<int>& getAssignedStaffIds() const;
};
