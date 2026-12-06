

#pragma once

// ============================================================
// MedicalOfficer.h
// Purpose: Defines the MedicalOfficer class, a specialized
//          Staff member responsible for treating employees
//          and restoring their condition.
// ============================================================

// ======================== Includes ==========================

#include "Staff.h"

// ===================== Class Declaration ====================

class MedicalOfficer : public Staff
{
public:
    // ===================== Constructor ======================

    // Initialize the shared Staff properties.
    MedicalOfficer(
        std::string staff_name,
        int hiring_cost,
        int skill_level,
        bool is_test_staff = false
    );

    // Return the employee's specialization.
    std::string getStaffType() const override
    {
        return "Medical Officer";
    }

    // ===================== Staff Duties =====================

    // Display the MedicalOfficer's assigned duty.
    void performDuty() override;

    // ================= Medical Management ====================

    // Restore another staff member's condition based on medical skill.
    void treatStaff(Staff& staff);
};


