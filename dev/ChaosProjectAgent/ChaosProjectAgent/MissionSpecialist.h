
#pragma once

// ============================================================
// MissionSpecialist.h
// Purpose: Defines the MissionSpecialist derived class,
//          representing personnel trained for field operations.
// ============================================================

// ======================== Includes ==========================

#include "Staff.h"

// ===================== Class Declaration ====================

class MissionSpecialist : public Staff
{
private:
    // ================= Mission Proficiency ==================

    int missionProficiency;

public:
    // ===================== Constructor ======================

    MissionSpecialist(
        int staff_id,
        std::string staff_name,
        int hiring_cost,
        int skill_level,
        int mission_proficiency
    );

    // ===================== Staff Duties =====================

    void performDuty() override;

    // ======================= Getters ========================

    int getMissionProficiency() const;

    // ============== Proficiency Management =================

    void adjustMissionProficiency(int change_amount);

    // =================== Display Functions ==================

    void displayInfo() const;
};
