
#include "Helper.h"
#include "Staff.h"
#include <iomanip>
#include <algorithm>
#include <iostream>


// ============================================================
// Staff.cpp
// Purpose: Implements shared staff functionality, including
//          employee initialization, information retrieval,
//          condition management, and status display.
// ============================================================

// ===================== Constructor ==========================

// Initialize a staff member.
Staff::Staff(
    std::string staff_name,
    int hiring_cost,
    int skill_level,
    bool is_test_staff
)
    : staffId(
        is_test_staff
        ? StaffIDGenerator::generateTestStaffID()
        : StaffIDGenerator::generateStaffID()
    ),
    staffName(staff_name),
    hiringCost(hiring_cost),
    skillLevel(std::clamp(
        skill_level,
        MIN_SKILL_LEVEL,
        MAX_SKILL_LEVEL
    ))
{
}

// ===================== Staff Duties =========================

// Provide a general staff duty implementation.
void Staff::performDuty()
{
    std::cout << staffName
        << " is performing general staff duties.\n";
}

// ======================= Getters ============================

// Return the staff member's ID.
int Staff::getStaffId() const
{
    return staffId;
}

// Return the staff member's name.
std::string Staff::getStaffName() const
{
    return staffName;
}

// Return the staff member's hiring cost.
int Staff::getHiringCost() const
{
    return hiringCost;
}

// Return the staff member's skill level.
int Staff::getSkillLevel() const
{
    return skillLevel;
}

// Return the staff member's current condition.
int Staff::getStaffCondition() const
{
    return staffCondition;
}

// ================= State Restoration =====================

// Restore the employee's saved identity and condition.
bool Staff::restoreStaffState(
    int saved_id,
    int saved_condition
)
{
    // Validate the saved employee ID and condition.
    if (saved_id <= StaffIDGenerator::AX000_DESIGNATION ||
        saved_condition < 0 ||
        saved_condition > 100)
    {
        return false;
    }

    // Restore the original employee information.
    staffId = saved_id;
    staffCondition = saved_condition;

    return true;
}

// ================= Condition Management =====================

// Adjust staff condition while enforcing the 0-100 boundary.
void Staff::adjustStaffCondition(int change_amount)
{
    staffCondition = std::clamp(
        staffCondition + change_amount, 0, 100);
}


// =================== Display Functions ======================

// Display compact employee information and condition.
void Staff::displayInfo() const
{
    // Display employee ID, name, specialization, and skill level.
    std::cout << "\n"
        << Helper::CYAN << "STF-"
        << std::right
        << std::setfill('0')
        << std::setw(3)
        << getStaffId()
        << std::setfill(' ')
        << Helper::RESET << " | "

        << Helper::CYAN
        << std::left << staffName
        << Helper::RESET << " | "

        << Helper::CYAN
        << std::left << getStaffType()
        << Helper::RESET << " level: "
        << Helper::CYAN
        << skillLevel << "\n" << Helper::RESET;

    // Display the employee's current condition.
    displayCondition();
}

// Display the employee's current condition bar.
void Staff::displayCondition() const
{
    // Calculate the number of filled condition-bar blocks.
    const int bar_width = 20;
    int filled_blocks = staffCondition * bar_width / 100;

    std::cout << "Condition: [";

    // Select a display color based on staff condition.
    if (staffCondition >= 80)
    {
        std::cout << Helper::GREEN;
    }
    else if (staffCondition >= 50)
    {
        std::cout << Helper::YELLOW;
    }
    else if (staffCondition >= 25)
    {
        std::cout << Helper::ORANGE;
    }
    else
    {
        std::cout << Helper::BLINK << Helper::SCARLET;
    }

    // Display the condition bar.
    for (int i = 0; i < bar_width; ++i)
    {
        if (i < filled_blocks)
        {
            std::cout << '#';
        }
        else
        {
            std::cout << ' ';
        }
    }

    std::cout << Helper::RESET << "] "
        << staffCondition << "%\n";
}