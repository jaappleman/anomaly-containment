#pragma once

// ============================================================
// Mission.h
// Purpose: Defines a Mission, including its identity,
//          requirements, duration, rewards, and status.
// ============================================================

// ======================== Includes ==========================

#include <string>

// ===================== Class Declaration ====================

class Mission
{
private:
    // =================== Mission Identity ===================

    int missionID;
    std::string missionName;
    std::string missionDescription;
    std::string missionLocation;

    // ================= Mission Requirements =================

    int requiredStaff;
    int duration;

    // ===================== Mission Rewards ===================

    int creditReward;
    int researchReward;

    // ==================== Mission Status ====================

    int daysRemaining;
    bool isActive;
    bool isCompleted;

public:
    // ===================== Constructor ======================

    Mission(
        int id,
        std::string name,
        std::string description,
        std::string location,
        int staff_required,
        int mission_duration,
        int credit_reward,
        int research_reward
    );

    // ===================== Getters ==========================

    int getMissionID() const;
    const std::string& getMissionName() const;
    const std::string& getMissionDescription() const;
    const std::string& getMissionLocation() const;

    int getRequiredStaff() const;
    int getDuration() const;

    int getCreditReward() const;
    int getResearchReward() const;

    int getDaysRemaining() const;
    bool getIsActive() const;
    bool getIsCompleted() const;

    // ================= Mission Management ======================

    bool startMission();
    void advanceMission();
};