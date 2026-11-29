#include <utility>
#include "Mission.h"

// ============================================================
// Mission.cpp
// Purpose: Implements mission initialization and data access.
// ============================================================

// ===================== Constructor ============================

Mission::Mission(
    int id,
    std::string name,
    std::string description,
    std::string location,
    int staff_required,
    int mission_duration,
    int credit_reward,
    int research_reward
)
    : missionID(id),
    missionName(std::move(name)),
    missionDescription(std::move(description)),
    missionLocation(std::move(location)),
    requiredStaff(staff_required),
    duration(mission_duration),
    creditReward(credit_reward),
    researchReward(research_reward),
    daysRemaining(mission_duration),
    isActive(false),
    isCompleted(false)
{
}

// ===================== Getters ===============================

int Mission::getMissionID() const
{
    return missionID;
}

const std::string& Mission::getMissionName() const
{
    return missionName;
}

const std::string& Mission::getMissionDescription() const
{
    return missionDescription;
}

const std::string& Mission::getMissionLocation() const
{
    return missionLocation;
}

int Mission::getRequiredStaff() const
{
    return requiredStaff;
}

int Mission::getDuration() const
{
    return duration;
}

int Mission::getCreditReward() const
{
    return creditReward;
}

int Mission::getResearchReward() const
{
    return researchReward;
}

int Mission::getDaysRemaining() const
{
    return daysRemaining;
}

bool Mission::getIsActive() const
{
    return isActive;
}

bool Mission::getIsCompleted() const
{
    return isCompleted;
}

// ================= Mission Management =================

// Activate a mission if it has not already started or completed.
bool Mission::startMission()
{
    if (isActive || isCompleted)
    {
        return false;
    }

    isActive = true;
    return true;
}

// Advance an active mission by one in-game day.
void Mission::advanceMission()
{
    if (!isActive || isCompleted)
    {
        return;
    }

    if (daysRemaining > 0)
    {
        daysRemaining--;
    }

    if (daysRemaining <= 0)
    {
        isActive = false;
        isCompleted = true;
    }
}