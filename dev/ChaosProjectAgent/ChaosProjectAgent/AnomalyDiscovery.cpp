
// ============================================================
// AnomalyDiscovery.cpp
// Purpose: Implements centralized anomaly discovery operations.
// ============================================================

// ======================== Includes ==========================

#include "AnomalyDatabase.h"
#include "AnomalyDiscovery.h"
#include "Facility.h"
#include "Anomaly.h"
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
