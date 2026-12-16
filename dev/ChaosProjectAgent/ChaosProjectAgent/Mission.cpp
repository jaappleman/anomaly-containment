#include <utility>
#include <random>
#include <algorithm>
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
    int research_reward,
    int mission_difficulty,
    DiscoveryRewardConfig discovery_reward,
    MissionType mission_type
)
    : missionID(id),
    missionName(std::move(name)),
    missionDescription(std::move(description)),
    missionLocation(std::move(location)),
    difficulty(mission_difficulty),
    outcome(MissionOutcome::Pending),
    missionType(mission_type),
    requiredStaff(staff_required),
    duration(mission_duration),
    creditReward(credit_reward),
    researchReward(research_reward),
    discoveryReward(discovery_reward),
    daysRemaining(mission_duration),
    isActive(false),
    isCompleted(false),
    rewardsProcessed(false)
{
    // Restrict successful mission discovery probability
    // to the permitted range of 0–100%.
    discoveryReward.successChance = std::clamp(
        discoveryReward.successChance,
        0,
        100
    );

    // Restrict partially successful mission discovery
    // probability to the permitted range of 0–100%.
    discoveryReward.partialSuccessChance = std::clamp(
        discoveryReward.partialSuccessChance,
        0,
        100
    );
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

int Mission::getDifficulty() const
{
    return difficulty;
}

// Retrieve the operational classification of the mission.
MissionType Mission::getMissionType() const
{
    return missionType;
}

MissionOutcome Mission::getOutcome() const
{
    return outcome;
}

void Mission::setOutcome(MissionOutcome newOutcome)
{
    outcome = newOutcome;
}

void Mission::calculateOutcome(int averageMissionProficiency)
{
    // Determine the base success chance based on mission difficulty.
    int successChance = 0;

    switch (difficulty)
    {
    case 1:
        successChance = 85;
        break;
    case 2:
        successChance = 70;
        break;
    case 3:
        successChance = 55;
        break;
    case 4:
        successChance = 40;
        break;
    case 5:
        successChance = 25;
        break;
    default:
        successChance = 25;
        break;
    }

    // Apply the Mission Specialist proficiency bonus.
    if (averageMissionProficiency < 0)
    {
        averageMissionProficiency = 0;
    }
    else if (averageMissionProficiency > 100)
    {
        averageMissionProficiency = 100;
    }

    int proficiencyBonus = averageMissionProficiency * 15 / 100;
    successChance += proficiencyBonus;

    if (successChance > 100)
    {
        successChance = 100;
    }

    // Distribute the remaining probability among other outcomes.
    int remainingChance = 100 - successChance;
    int partialSuccessChance = remainingChance * 60 / 100;
    int failureChance = remainingChance * 30 / 100;

    // Generate a random outcome roll.
    static std::mt19937 generator(std::random_device{}());
    std::uniform_int_distribution<int> distribution(1, 100);

    int roll = distribution(generator);

    // Determine the mission outcome.
    if (roll <= successChance)
    {
        outcome = MissionOutcome::Success;
    }
    else if (roll <= successChance + partialSuccessChance)
    {
        outcome = MissionOutcome::PartialSuccess;
    }
    else if (roll <= successChance + partialSuccessChance + failureChance)
    {
        outcome = MissionOutcome::Failure;
    }
    else
    {
        outcome = MissionOutcome::CriticalIncident;
    }
}

std::string Mission::getOutcomeName() const
{
    switch (outcome)
    {
    case MissionOutcome::Pending:
        return "Pending";

    case MissionOutcome::Success:
        return "Success";

    case MissionOutcome::PartialSuccess:
        return "Partial Success";

    case MissionOutcome::Failure:
        return "Failure";

    case MissionOutcome::CriticalIncident:
        return "Critical Incident";

    default:
        return "Unknown Outcome";
    }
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


// Retrieve the mission's anomaly discovery configuration.
const DiscoveryRewardConfig& Mission::getDiscoveryReward() const
{
    return discoveryReward;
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

// ================= Reward Processing ========================

// Determine whether mission rewards have been processed.
bool Mission::getRewardsProcessed() const
{
    return rewardsProcessed;
}

// Determine whether the mission is eligible for reward processing.
bool Mission::canProcessRewards() const
{
    // Reject missions that have not completed.
    if (!isCompleted)
    {
        return false;
    }

    // Reject missions that are still active.
    if (isActive)
    {
        return false;
    }

    // Prevent repeated reward processing.
    if (rewardsProcessed)
    {
        return false;
    }

    // Verify that the mission has a recognized resolved outcome.
    switch (outcome)
    {
    case MissionOutcome::Success:
    case MissionOutcome::PartialSuccess:
    case MissionOutcome::Failure:
    case MissionOutcome::CriticalIncident:
        return true;

    case MissionOutcome::Pending:
    default:
        return false;
    }
}

// Mark mission reward processing as completed.
bool Mission::markRewardsProcessed()
{
    // Verify that the mission qualifies for reward processing.
    if (!canProcessRewards())
    {
        return false;
    }

    // Permanently mark this mission's rewards as processed.
    rewardsProcessed = true;

    return true;
}

// ================= State Restoration =======================

bool Mission::restoreMissionState(
    int saved_days_remaining,
    bool saved_is_active,
    bool saved_is_completed,
    MissionOutcome saved_outcome,
    bool saved_rewards_processed
)
{
    // Validate the remaining mission duration.
    if (saved_days_remaining < 0 ||
        saved_days_remaining > duration)
    {
        return false;
    }

    // Validate the saved mission outcome.
    switch (saved_outcome)
    {
    case MissionOutcome::Pending:
    case MissionOutcome::Success:
    case MissionOutcome::PartialSuccess:
    case MissionOutcome::Failure:
    case MissionOutcome::CriticalIncident:
        break;

    default:
        return false;
    }

    // A mission cannot be active and completed simultaneously.
    if (saved_is_active && saved_is_completed)
    {
        return false;
    }

    // Validate active mission state.
    if (saved_is_active)
    {
        if (saved_days_remaining <= 0 ||
            saved_outcome != MissionOutcome::Pending ||
            saved_rewards_processed)
        {
            return false;
        }
    }

    // Validate completed mission state.
    else if (saved_is_completed)
    {
        if (saved_days_remaining != 0)
        {
            return false;
        }

        // Processed rewards require a resolved outcome.
        if (saved_rewards_processed &&
            saved_outcome == MissionOutcome::Pending)
        {
            return false;
        }
    }

    // Validate missions that have not started.
    else
    {
        if (saved_days_remaining != duration ||
            saved_outcome != MissionOutcome::Pending ||
            saved_rewards_processed)
        {
            return false;
        }
    }

    // Apply the validated mission state.
    daysRemaining = saved_days_remaining;
    isActive = saved_is_active;
    isCompleted = saved_is_completed;
    outcome = saved_outcome;
    rewardsProcessed = saved_rewards_processed;

    return true;
}