#pragma once

// ============================================================
// MissionSpecialist.h
// Purpose: Defines the MissionSpecialist derived class,
//          representing personnel trained for field operations.
// ============================================================

// ======================== Includes ==========================

#include <string>
#include "Staff.h"

// ===================== Class Declaration ====================

class MissionSpecialist : public Staff
{
public:
    // ===================== Constructor ======================

    MissionSpecialist(
        std::string staff_name,
        int hiring_cost,
        int skill_level,
        bool is_test_staff = false
    );

    // Return the employee's specialization.
    std::string getStaffType() const override
    {
        return "Mission Specialist";
    }

    // ===================== Staff Duties =====================

    void performDuty() override;

    // ======================= Getters ========================

    // Calculate mission proficiency from staff skill level.
    int getMissionProficiency() const;

    // =================== Display Functions ==================

    void displayInfo() const override;
};