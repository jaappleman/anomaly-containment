
#pragma once

// ============================================================
// AnomalyDiscovery.h
// Purpose: Defines the centralized anomaly discovery service,
//          responsible for coordinating discovery eligibility,
//          anomaly selection, and acquisition.
// ============================================================

#include "DiscoveryTypes.h"
#include <vector>

// ================= Forward Declarations =====================

class Anomaly;
class AnomalyDatabase;
class Facility;
class Mission;

// ===================== Class Declaration ====================

class AnomalyDiscovery
{
private:
    // ================= System Dependencies ==================

    // References the persistent master anomaly database.
    const AnomalyDatabase& anomalyDatabase;

    // References the facility's mutable gameplay state.
    Facility& facility;

    // ================= Eligibility Validation =================

    // Determines whether the facility already possesses an anomaly.
    bool isAnomalyCollected(int anomaly_id) const;

    // Retrieves the permanent discovery pool associated
    // with the requested discovery classification.
    const std::vector<const Anomaly*>* getDiscoveryPool(
        DiscoveryPool pool
    ) const;

public:
    // ===================== Constructor =====================

    AnomalyDiscovery(
        const AnomalyDatabase& anomaly_database,
        Facility& facility_reference
    );

    // ================= Discovery Eligibility =================

    // Returns uncollected anomalies from the requested discovery pool.
    std::vector<const Anomaly*> getEligibleAnomalies(
        DiscoveryPool pool
    ) const;

    // ================= Mission Discovery ========================

    // Retrieve the discovery probability associated with
    // the mission's current outcome.
    int getMissionDiscoveryChance(
        const Mission& mission
    ) const;

    // Determine whether a completed mission qualifies
    // for an anomaly discovery attempt.
    bool isMissionDiscoveryEligible(
        const Mission& mission
    ) const;

    // Evaluate a discovery probability against a supplied roll.
    static bool evaluateDiscoveryRoll(
        int discovery_chance,
        int discovery_roll
    );

    // Perform an independent discovery roll for an eligible mission.
    bool rollMissionDiscovery(
        const Mission& mission
    ) const;

    // ================= Anomaly Selection =====================

    // Select an anomaly from a supplied candidate collection
    // using a validated selection index.
    static const Anomaly* selectAnomalyByIndex(
        const std::vector<const Anomaly*>& eligible_anomalies,
        int selection_index
    );

    // Randomly select an eligible anomaly from the requested pool.
    const Anomaly* selectRandomEligibleAnomaly(
        DiscoveryPool pool
    ) const;

    // ================= Anomaly Acquisition ===================

    // Generate starting stability based on the mission outcome.
    int generateMissionStartingStability(
        const Mission& mission
    ) const;

    // Register an independently owned anomaly with the facility.
    bool acquireAnomaly(
        const Anomaly& anomaly,
        int starting_stability
    );
};
