
#pragma once

// ============================================================
// FacilityDepartmentProject.h
// Purpose: Defines FacilityDepartmentProject, a derived project
//          class that manages one-time department construction
//          projects and their associated staffing requirements.
// ============================================================

// ======================== Includes ==========================

#include <string>
#include <vector>

#include "FacilityProject.h"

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
