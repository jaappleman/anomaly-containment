#pragma once

// ============================================================
// AnomalyDatabase.h
// Purpose: Stores the master catalog of anomaly definitions.
//          Contains original anomaly information independent
//          of the facility's active anomalies.
// ============================================================

// ======================== Includes ==========================

#include <vector>
#include "Anomaly.h"

// ===================== Class Declaration ====================

class AnomalyDatabase
{
private:
    // Master catalog of all registered anomalies.
    std::vector<Anomaly> anomalyCatalog;

public:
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

    

};
