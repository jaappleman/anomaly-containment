#pragma once

// ============================================================
// AnomalyDatabase.h
// Purpose: Stores the master catalog of anomaly definitions.
//          Contains original anomaly information independent
//          of the facility's active anomalies.
// ============================================================

// ======================== Includes ==========================

#include "Anomaly.h"
#include "DiscoveryTypes.h"
#include <vector>

// ================= Testing Forward Declarations =============

namespace Testing
{
    struct TestResults;

    void testAnomalyDiscovery(TestResults& results);
}

// ===================== Class Declaration ====================

class AnomalyDatabase
{

private:
    // ================= Master Catalog ======================

    // Owns all master anomaly definitions.
    std::vector<Anomaly> anomalyCatalog;

    // Tracks whether the master catalog has been initialized.
    bool catalogInitialized = false;

    // ================= Discovery Pools =====================

    // Contains non-owning pointers to standard discovery anomalies.
    std::vector<const Anomaly*> standardDiscoveryPool;

    // Contains non-owning pointers to intelligence-exclusive anomalies.
    std::vector<const Anomaly*> intelligenceDiscoveryPool;

    // Contains non-owning pointers to narrative-exclusive anomalies
    // shared by AX000 and AX008.
    std::vector<const Anomaly*> narrativeDiscoveryPool;

    // ================= Pool Initialization ==================

    // Assigns master anomaly definitions to discovery pools.
    void initializeDiscoveryPools();

    // Determines whether an anomaly is excluded from
    // the standard, intelligence, and narrative pools.
    bool isRestrictedDiscoveryAnomaly(int anomaly_id) const;

    // Determines whether an anomaly already belongs to a discovery pool.
    bool isAnomalyAssignedToDiscoveryPool(int anomaly_id) const;

    // Validates and assigns an anomaly to the requested discovery pool.
    bool assignAnomalyToDiscoveryPool(
        int anomaly_id,
        DiscoveryPool pool
    );

    // ===================== Testing Access ===================

    // Allows controlled discovery pool configuration during testing.
    friend void Testing::testAnomalyDiscovery(
        Testing::TestResults& results
    );

public:
    // ===================== Constructors ========================

    // Allow normal database construction.
    AnomalyDatabase() = default;

    // Prevent copying the database and its discovery pointers.
    AnomalyDatabase(const AnomalyDatabase&) = delete;
    AnomalyDatabase& operator=(const AnomalyDatabase&) = delete;

    // Prevent transferring database ownership.
    AnomalyDatabase(AnomalyDatabase&&) = delete;
    AnomalyDatabase& operator=(AnomalyDatabase&&) = delete;
    
    // ===================== Initialization ====================

    void initializeCatalog();

    // ===================== Catalog Lookup =======================

    // Return the number of anomalies in the master catalog.
    int getCatalogSize() const;

    // Retrieve the complete master anomaly catalog.
    const std::vector<Anomaly>& getCatalog() const;

    // Retrieve an anomaly from the master catalog by ID.
    const Anomaly* getAnomalyById(int anomaly_id) const;

    // Check whether an anomaly exists in the master catalog.
    bool containsAnomaly(int anomaly_id) const;


    // ================= Discovery Pool Accessors =================

    // Returns the standard discovery pool.
    const std::vector<const Anomaly*>& getStandardDiscoveryPool() const;

    // Returns the intelligence-exclusive discovery pool.
    const std::vector<const Anomaly*>& getIntelligenceDiscoveryPool() const;

    // Returns the shared narrative discovery pool.
    const std::vector<const Anomaly*>& getNarrativeDiscoveryPool() const;

    // ================= Pool Validation ======================

    

    // Verifies the integrity of all discovery pools.
    bool validateDiscoveryPools() const;
};
