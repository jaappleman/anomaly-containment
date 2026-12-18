
#include "Facility.h"
#include "Technician.h"
#include <iostream>
#include <string>

// ============================================================
// Technician.cpp
// Purpose: Implements Technician functionality, including
//          initialization, specialized duties, and facility
//          power restoration.
// ============================================================

// ===================== Constructor ==========================

// Initialize the shared Staff properties.
Technician::Technician(
    std::string staff_name,
    int hiring_cost,
    int skill_level,
    bool is_test_staff
)
    : Staff(staff_name, hiring_cost, skill_level, is_test_staff)
{
}

// ===================== Staff Duties =========================

// Display the Technician's assigned duty.
void Technician::performDuty()
{
    std::cout << getStaffName()
        << " is maintaining facility systems. Skill Level: "
        << getSkillLevel() << '\n';
}

// ================= Power Contributions ======================

// Restore facility power based on the Technician's skill level.
// Return the actual amount of power restored.
int Technician::restorePower(Facility& facility)
{
    // Calculate the technician's power contribution.
    int power_restored = getSkillLevel();

    // Identify the individual personnel contribution.
    const std::string source =
        "Technician | ID: " +
        std::to_string(getStaffId()) +
        " | " +
        getStaffName();

    // Apply the technician's attributed contribution.
    facility.adjustPower(
        power_restored,
        source
    );

    return power_restored;
}