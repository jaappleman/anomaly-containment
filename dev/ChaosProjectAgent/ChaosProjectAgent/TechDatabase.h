#pragma once

// ============================================================
// TechDatabase.h
// Purpose: Stores the master catalog of anomaly technology
//          definitions independently of the facility's active
//          technology development and unlock state.
// ============================================================

// ======================== Includes ==========================

#include "Tech.h"
#include <vector>

// ===================== Class Declaration ====================

class TechDatabase
{
private:
    // ================= Master Catalog ======================

    // Owns all master technology definitions.
    std::vector<Tech> techCatalog;

    // Tracks whether the master catalog has been initialized.
    bool catalogInitialized = false;

    // ================= Catalog Management ===================

    // Register a unique technology in the master catalog.
    bool registerTech(const Tech& tech);

public:
    // ===================== Constructors =====================

    // Allow normal database construction.
    TechDatabase() = default;

    // Prevent copying the master database.
    TechDatabase(const TechDatabase&) = delete;
    TechDatabase& operator=(const TechDatabase&) = delete;

    // Prevent transferring database ownership.
    TechDatabase(TechDatabase&&) = delete;
    TechDatabase& operator=(TechDatabase&&) = delete;

    // ===================== Initialization ===================

    // Initialize the master technology catalog.
    void initializeCatalog();

    // ===================== Catalog Lookup ===================

    // Return the number of technologies in the master catalog.
    int getCatalogSize() const;

    // Retrieve the complete master technology catalog.
    const std::vector<Tech>& getCatalog() const;

    // Retrieve a technology from the master catalog by ID.
    const Tech* getTechById(int tech_id) const;

    // Check whether a technology exists in the master catalog.
    bool containsTech(int tech_id) const;
};
