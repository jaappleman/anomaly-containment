#pragma once

// ============================================================
// Mission.h
// Purpose: Defines a Mission, including its identity,
//          requirements, duration, rewards, and status.
// ============================================================

// ======================== Includes ==========================

#include "DiscoveryTypes.h"
#include <string>

// ===================== Mission Outcomes =====================

enum class MissionOutcome
{
    Pending,
    Success,
    PartialSuccess,
    Failure,
    CriticalIncident
};

// ====================== Mission Types =======================

// Identifies the operational classification of a mission.
enum class MissionType
{
    Standard,
    Intelligence
};

// ===================== Class Declaration ====================

class Mission
{
private:
    // =================== Mission Identity ===================

    int missionID;
    std::string missionName;
    std::string missionDescription;
    std::string missionLocation;
    int difficulty;
    MissionOutcome outcome;
    MissionType missionType;

    // ================= Mission Requirements =================

    int requiredStaff;
    int duration;


    // ===================== Mission Rewards ===================

    int creditReward;
    int researchReward;

    // Stores outcome-dependent anomaly discovery probabilities.
    DiscoveryRewardConfig discoveryReward;


    // ==================== Mission Status ====================

    int daysRemaining;
    bool isActive;
    bool isCompleted;

    // Tracks whether mission reward processing has concluded.
    bool rewardsProcessed;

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
        int research_reward,
        int mission_difficulty = 1,
        DiscoveryRewardConfig discovery_reward = {},
        MissionType mission_type = MissionType::Standard
    );


    // ===================== Getters ==========================

    int getMissionID() const;
    const std::string& getMissionName() const;
    const std::string& getMissionDescription() const;
    const std::string& getMissionLocation() const;
    int getDifficulty() const;
    // Retrieve the operational classification of the mission.
    MissionType getMissionType() const;

    int getRequiredStaff() const;
    int getDuration() const;

    int getCreditReward() const;
    int getResearchReward() const;

    // Retrieve the mission's anomaly discovery configuration.
    const DiscoveryRewardConfig& getDiscoveryReward() const;

    int getDaysRemaining() const;
    bool getIsActive() const;
    bool getIsCompleted() const;

    // ============== Outcome Setters/Getters ====================

    MissionOutcome getOutcome() const;
    void setOutcome(MissionOutcome newOutcome);
    void calculateOutcome(int averageMissionProficiency);
    std::string getOutcomeName() const;

    // ================= Mission Management ======================

    bool startMission();
    void advanceMission();

    // ================= Reward Processing ========================

    // Determine whether mission rewards have been processed.
    bool getRewardsProcessed() const;

    // Determine whether the mission is eligible for reward processing.
    bool canProcessRewards() const;

    // Mark mission reward processing as completed.
    bool markRewardsProcessed();

    // ================= State Restoration =======================

    // Restore persistent mission status and progression.
    bool restoreMissionState(
        int saved_days_remaining,
        bool saved_is_active,
        bool saved_is_completed,
        MissionOutcome saved_outcome,
        bool saved_rewards_processed
    );
};