// ============================================================
// TechDatabase.cpp
// Purpose: Initializes and manages the master catalog of
//          anomaly technology definitions.
// ============================================================

// ======================== Includes ==========================

#include "TechDatabase.h"

// ===================== Initialization ========================

// Initialize the master technology catalog.
void TechDatabase::initializeCatalog()
{
    // Prevent repeated catalog initialization.
    if (catalogInitialized)
    {
        return;
    }

    // Reserve capacity for the existing technology collection.
    techCatalog.reserve(41);

    // ================= Technology Definitions ===============

    // AT007 - Cardiac Reactor
    registerTech(Tech(
        7,
        "Cardiac Reactor",
        "An anomalous biological reactor capable of generating "
        "continuous power without conventional fuel.",
        100,
        80,
        TechEffect::POWER_GENERATION,
        10
    ));

    // AT012 - Living Map
    registerTech(Tech(
        12,
        "Living Map",
        "A self-updating map that reveals changes in facility "
        "architecture and uncontained anomalous activity.",
        75,
        60,
        TechEffect::FACILITY_STABILITY,
        3
    ));

    // AT017 - Wardstone
    registerTech(Tech(
        17,
        "Wardstone",
        "An anomalous obelisk that establishes a protective "
        "boundary against anomalous entities.",
        125,
        100,
        TechEffect::CONTAINMENT_ENHANCEMENT,
        1
    ));

    // AT030 - Viewing Casket
    registerTech(Tech(
        30,
        "Viewing Casket",
        "A specialized containment chamber that enables "
        "researchers to safely observe anomalous entities.",
        80,
        70,
        TechEffect::RESEARCH_GENERATION,
        5
    ));

    // AT031 - Slow, steady Connection
    registerTech(Tech(
        31,
        "Slow, steady Connection",
        "An anomalous tortoise that provides reliable network "
        "connectivity throughout the facility.",
        50,
        40,
        TechEffect::FUNDING_ENHANCEMENT,
        20
    ));

    // Mark the master catalog as initialized.
    catalogInitialized = true;
}

// ================= Catalog Management ========================

// Register a unique technology in the master catalog.
bool TechDatabase::registerTech(const Tech& tech)
{
    // Reject invalid technology identifiers.
    if (tech.getTechID() < 0 ||
        tech.getTechID() > 999)
    {
        return false;
    }

    // Prevent duplicate technology registration.
    if (containsTech(tech.getTechID()))
    {
        return false;
    }

    // Store the master technology definition.
    techCatalog.push_back(tech);

    return true;
}

// ===================== Catalog Lookup ========================

// Return the number of technologies in the master catalog.
int TechDatabase::getCatalogSize() const
{
    return static_cast<int>(techCatalog.size());
}

// Retrieve the complete master technology catalog.
const std::vector<Tech>& TechDatabase::getCatalog() const
{
    return techCatalog;
}

// Retrieve a technology from the master catalog by ID.
const Tech* TechDatabase::getTechById(int tech_id) const
{
    // Search the master technology catalog.
    for (const Tech& tech : techCatalog)
    {
        if (tech.getTechID() == tech_id)
        {
            return &tech;
        }
    }

    // Return nullptr if the requested technology does not exist.
    return nullptr;
}

// Check whether a technology exists in the master catalog.
bool TechDatabase::containsTech(int tech_id) const
{
    return getTechById(tech_id) != nullptr;
}