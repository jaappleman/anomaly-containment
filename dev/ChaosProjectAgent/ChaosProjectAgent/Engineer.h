#pragma once

// ============================================================
// Engineer.h
// Purpose: Defines the Engineer class, a specialized Staff
//          member responsible for developing and unlocking
//          new facility technologies.
// ============================================================

// ======================== Includes ==========================

#include "Staff.h"

// ================= Forward Declarations ====================

class Tech;

// ===================== Class Declaration ====================

class Engineer : public Staff
{
public:
    // ===================== Constructor ======================

    // Initialize the shared Staff properties.
    Engineer(
        std::string staff_name,
        int hiring_cost,
        int skill_level,
        bool is_test_staff = false
    );

    // Return the employee's specialization.
    std::string getStaffType() const override
    {
        return "Engineer";
    }

    // ===================== Staff Duties =====================

    // Display the Engineer's assigned duty.
    void performDuty() override;

    // ================= Technology Development ===============

    // Apply engineering skill toward technology development.
    // Return the actual number of development points contributed.
    int developTech(Tech& tech);
};