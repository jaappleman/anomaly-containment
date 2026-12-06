

#pragma once

// ============================================================
// Staff.h
// Purpose: Defines the abstract Staff base class, providing
//          shared employee information, condition management,
//          and functionality inherited by staff specializations.
// ============================================================

// ======================== Includes ==========================

#include <string>
#include "StaffIDGenerator.h"

// ===================== Class Declaration ====================

class Staff
{
private:
    // ================= Employee Information =================

    int staffId;
    std::string staffName;
    int hiringCost;
    int skillLevel;

    // ================= Employee Condition ===================

    int staffCondition = 100;

public:
    // ===================== Constructor ======================

    Staff(
        std::string staff_name,
        int hiring_cost,
        int skill_level,
        bool is_test_staff = false
    );

    // ====================== Destructor ======================

    virtual ~Staff() = default;

    // ===================== Staff Duties =====================

    virtual void performDuty() = 0;

    // ======================= Getters ========================

    int getStaffId() const;
    std::string getStaffName() const;
    // Return the employee's specialization.
    virtual std::string getStaffType() const = 0;
    int getHiringCost() const;
    int getSkillLevel() const;
    int getStaffCondition() const;

    // ================= Condition Management =================

    void adjustStaffCondition(int change_amount);

    // =================== Display Functions ==================

    // Display employee information and condition.
    virtual void displayInfo() const;

    // Display the employee's current condition bar.
    void displayCondition() const;
};
