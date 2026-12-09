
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
};
