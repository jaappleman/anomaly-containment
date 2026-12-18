
// ============================================================
// AnomalyDiscovery.cpp
// Purpose: Implements centralized anomaly discovery operations.
// ============================================================

// ======================== Includes ==========================

#include "AnomalyDatabase.h"
#include "AnomalyDiscovery.h"
#include "Facility.h"
#include "Anomaly.h"
#include "Mission.h"
#include <algorithm>
#include <random>
#include <vector>

// ======================= Constructor ========================

// Initialize the discovery service with its system dependencies.
AnomalyDiscovery::AnomalyDiscovery(
    const AnomalyDatabase& anomaly_database,
    Facility& facility_reference
)
    : anomalyDatabase(anomaly_database),
    facility(facility_reference)
{
}


// Generate eligible anomaly candidates from a discovery pool.
std::vector<const Anomaly*>
AnomalyDiscovery::getEligibleAnomalies(
    DiscoveryPool pool
) const
{
    // Create a temporary collection of eligible candidates.
    std::vector<const Anomaly*> eligibleAnomalies;

    // Retrieve the requested permanent discovery pool.
    const std::vector<const Anomaly*>* discoveryPool =
        getDiscoveryPool(pool);

    // Return an empty collection for unsupported pools.
    if (discoveryPool == nullptr)
    {
        return eligibleAnomalies;
    }

    // Reserve sufficient storage for potential candidates.
    eligibleAnomalies.reserve(discoveryPool->size());

    // Examine each anomaly in the permanent discovery pool.
    for (const Anomaly* anomaly : *discoveryPool)
    {
        // Ignore invalid null pointers.
        if (anomaly == nullptr)
        {
            continue;
        }

        // Exclude anomalies already collected by the facility.
        if (isAnomalyCollected(anomaly->getAnomalyId()))
        {
            continue;
        }

        // Add the eligible master anomaly pointer.
        eligibleAnomalies.push_back(anomaly);
    }

    // Return the dynamically filtered candidate collection.
    return eligibleAnomalies;
}

// Retrieve the discovery probability associated with
// the mission's current outcome.
int AnomalyDiscovery::getMissionDiscoveryChance(
    const Mission& mission
) const
{
    // Retrieve the mission's configured discovery probabilities.
    const DiscoveryRewardConfig& discoveryReward =
        mission.getDiscoveryReward();

    int discoveryChance = 0;

    // Select the probability associated with the mission outcome.
    switch (mission.getOutcome())
    {
    case MissionOutcome::Success:
        discoveryChance = discoveryReward.successChance;
        break;

    case MissionOutcome::PartialSuccess:
        discoveryChance = discoveryReward.partialSuccessChance;
        break;

    case MissionOutcome::Pending:
    case MissionOutcome::Failure:
    case MissionOutcome::CriticalIncident:
    default:
        return 0;
    }

    // Preserve missions without an eligible discovery reward.
    if (discoveryChance <= 0)
    {
        return 0;
    }

    // Intelligence Division enhances anomaly discovery probability.
    if (facility.isDepartmentBuilt(7))
    {
        constexpr int discoveryBonus = 10;

        discoveryChance += discoveryBonus;
    }

    // Enforce the maximum discovery probability.
    return (std::min)(discoveryChance, 100);
}

// Determine whether a completed mission qualifies
// for an anomaly discovery attempt.
bool AnomalyDiscovery::isMissionDiscoveryEligible(
    const Mission& mission
) const
{
    // Reject missions that have not been completed.
    if (!mission.getIsCompleted())
    {
        return false;
    }

    // Reject missions that are still active.
    if (mission.getIsActive())
    {
        return false;
    }

    // Require a positive outcome-specific discovery probability.
    return getMissionDiscoveryChance(mission) > 0;
}

// Evaluate a discovery probability against a supplied roll.
bool AnomalyDiscovery::evaluateDiscoveryRoll(
    int discovery_chance,
    int discovery_roll
)
{
    // Reject probabilities outside the permitted range.
    if (discovery_chance < 0 ||
        discovery_chance > 100)
    {
        return false;
    }

    // Reject rolls outside the permitted range.
    if (discovery_roll < 1 ||
        discovery_roll > 100)
    {
        return false;
    }

    // Determine whether the discovery roll succeeds.
    return discovery_roll <= discovery_chance;
}

// Perform an independent discovery roll for an eligible mission.
bool AnomalyDiscovery::rollMissionDiscovery(
    const Mission& mission
) const
{
    // Reject missions that do not qualify for discovery.
    if (!isMissionDiscoveryEligible(mission))
    {
        return false;
    }

    // Retrieve the outcome-specific discovery probability.
    const int discoveryChance =
        getMissionDiscoveryChance(mission);

    // Guarantee discovery when the probability is 100 percent.
    if (discoveryChance == 100)
    {
        return true;
    }

    // Initialize an independent discovery random number generator.
    static std::mt19937 randomGenerator(
        std::random_device{}()
    );

    // Generate a uniformly distributed roll from 1 to 100.
    std::uniform_int_distribution<int> distribution(1, 100);

    const int discoveryRoll =
        distribution(randomGenerator);

    // Evaluate the generated roll against the discovery probability.
    return evaluateDiscoveryRoll(
        discoveryChance,
        discoveryRoll
    );
}

// Select an anomaly from a supplied candidate collection
// using a validated selection index.
const Anomaly* AnomalyDiscovery::selectAnomalyByIndex(
    const std::vector<const Anomaly*>& eligible_anomalies,
    int selection_index
)
{
    // Reject empty candidate collections.
    if (eligible_anomalies.empty())
    {
        return nullptr;
    }

    // Reject negative selection indices.
    if (selection_index < 0)
    {
        return nullptr;
    }

    // Reject indices outside the candidate collection.
    if (selection_index >=
        static_cast<int>(eligible_anomalies.size()))
    {
        return nullptr;
    }

    // Return the selected master anomaly pointer.
    return eligible_anomalies[selection_index];
}

// Randomly select an eligible anomaly from the requested pool.
const Anomaly* AnomalyDiscovery::selectRandomEligibleAnomaly(
    DiscoveryPool pool
) const
{
    // Generate the dynamically filtered candidate collection.
    const std::vector<const Anomaly*> eligibleAnomalies =
        getEligibleAnomalies(pool);

    // Reject empty candidate collections.
    if (eligibleAnomalies.empty())
    {
        return nullptr;
    }

    // Return the only eligible candidate without generating
    // an unnecessary random selection index.
    if (eligibleAnomalies.size() == 1)
    {
        return selectAnomalyByIndex(eligibleAnomalies, 0);
    }

    // Initialize an independent anomaly selection generator.
    static std::mt19937 randomGenerator(
        std::random_device{}()
    );

    // Define the valid candidate index range.
    const int maximumIndex =
        static_cast<int>(eligibleAnomalies.size()) - 1;

    // Generate a uniformly distributed candidate index.
    std::uniform_int_distribution<int> distribution(
        0,
        maximumIndex
    );

    const int selectionIndex =
        distribution(randomGenerator);

    // Return the selected eligible master anomaly.
    return selectAnomalyByIndex(
        eligibleAnomalies,
        selectionIndex
    );
}

// Determine whether an anomaly has already been collected.
bool AnomalyDiscovery::isAnomalyCollected(
    int anomaly_id
) const
{
    // Retrieve the facility's registered anomalies.
    const std::vector<Anomaly>& collectedAnomalies =
        facility.getAnomalies();

    // Search for the requested anomaly ID.
    for (const Anomaly& anomaly : collectedAnomalies)
    {
        if (anomaly.getAnomalyId() == anomaly_id)
        {
            return true;
        }
    }

    // The anomaly has not been collected.
    return false;
}


// Retrieve the requested permanent discovery pool.
const std::vector<const Anomaly*>*
AnomalyDiscovery::getDiscoveryPool(
    DiscoveryPool pool
) const
{
    // Select the requested discovery classification.
    switch (pool)
    {
    case DiscoveryPool::Standard:
        return &anomalyDatabase.getStandardDiscoveryPool();

    case DiscoveryPool::Intelligence:
        return &anomalyDatabase.getIntelligenceDiscoveryPool();

    case DiscoveryPool::Narrative:
        return &anomalyDatabase.getNarrativeDiscoveryPool();

    default:
        return nullptr;
    }
}

// Generate starting stability based on the mission outcome.
int AnomalyDiscovery::generateMissionStartingStability(
    const Mission& mission
) const
{
    int minimumStability;
    int maximumStability;

    // Determine the stability range.
    switch (mission.getOutcome())
    {
    case MissionOutcome::Success:
        minimumStability = 50;
        maximumStability = 85;
        break;

    case MissionOutcome::PartialSuccess:
        minimumStability = 20;
        maximumStability = 50;
        break;

    default:
        return -1;
    }

    // Generate a random starting stability.
    static std::mt19937 randomGenerator(
        std::random_device{}()
    );

    std::uniform_int_distribution<int> distribution(
        minimumStability,
        maximumStability
    );

    return distribution(randomGenerator);
}

// Register a discovered anomaly with the facility.
bool AnomalyDiscovery::acquireAnomaly(
    const Anomaly& anomaly,
    int starting_stability
)
{
    // Reject anomalies already collected by the facility.
    if (isAnomalyCollected(anomaly.getAnomalyId()))
    {
        return false;
    }

    // Create an independent anomaly using the master definition.
    Anomaly collectedAnomaly(
        anomaly.getAnomalyId(),
        anomaly.getAnomalyName(),
        anomaly.getAnomalyDescription(),
        starting_stability
    );

    // Register the new anomaly with the facility.
    return facility.addAnomaly(collectedAnomaly);
}
