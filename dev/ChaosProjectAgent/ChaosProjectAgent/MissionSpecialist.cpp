
#include "MissionSpecialist.h"
#include <string>
#include <iostream>

// ===================== Constructor ======================

MissionSpecialist::MissionSpecialist(
    std::string staff_name,
    int hiring_cost,
    int skill_level,
    int mission_proficiency,
    bool is_test_staff
)
    : Staff(staff_name, hiring_cost, skill_level, is_test_staff),
    missionProficiency(mission_proficiency)
{
}

// ===================== Staff Duties =====================

void MissionSpecialist::performDuty()
{
    std::cout << getStaffName()
        << " is preparing for field operations.\n";
}

// ======================= Getters ========================

int MissionSpecialist::getMissionProficiency() const
{
    return missionProficiency;
}

// ============== Proficiency Management =================

void MissionSpecialist::adjustMissionProficiency(int change_amount)
{
    missionProficiency += change_amount;

    if (missionProficiency > 100)
    {
        missionProficiency = 100;
    }
    else if (missionProficiency < 0)
    {
        missionProficiency = 0;
    }
}

// =================== Display Functions ==================

void MissionSpecialist::displayInfo() const
{
    Staff::displayInfo();

    std::cout << "Mission Proficiency: "
        << missionProficiency << "/100\n";
}
