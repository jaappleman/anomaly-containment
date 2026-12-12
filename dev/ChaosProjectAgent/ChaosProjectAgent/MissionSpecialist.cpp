#include "MissionSpecialist.h"
#include <string>
#include <iostream>
#include <cmath>

// ===================== Constructor ======================

MissionSpecialist::MissionSpecialist(
    std::string staff_name,
    int hiring_cost,
    int skill_level,
    bool is_test_staff
)
    : Staff(staff_name, hiring_cost, skill_level, is_test_staff)
{
}

// ===================== Staff Duties =====================

void MissionSpecialist::performDuty()
{
    std::cout << getStaffName()
        << " is preparing for field operations.\n";
}

// ======================= Getters ========================

// Calculate mission proficiency from the employee's skill level.
int MissionSpecialist::getMissionProficiency() const
{
    constexpr int minimumProficiency = 10;
    constexpr int maximumProficiency = 100;

    // Calculate the employee's position within the skill range.
    const double skillRatio =
        static_cast<double>(getSkillLevel() - MIN_SKILL_LEVEL)
        / (MAX_SKILL_LEVEL - MIN_SKILL_LEVEL);

    // Scale the skill ratio to the mission proficiency range.
    const double proficiency =
        minimumProficiency
        + skillRatio
        * (maximumProficiency - minimumProficiency);

    // Return the calculated proficiency as a whole number.
    return static_cast<int>(std::round(proficiency));
}

// =================== Display Functions ==================

void MissionSpecialist::displayInfo() const
{
    Staff::displayInfo();

    std::cout << "Mission Proficiency: "
        << getMissionProficiency() << "/100\n";
}