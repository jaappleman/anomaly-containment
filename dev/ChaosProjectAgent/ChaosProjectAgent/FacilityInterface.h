#pragma once

// ============================================================
// FacilityInterface.h
// Purpose: Defines the FacilityInterface class, which manages
//          facility-related player interactions, status
//          presentation, upgrades, and department management.
// ============================================================

// ================= Forward Declarations =====================

class Facility;

// ===================== Class Declaration ====================

class FacilityInterface
{
private:
    // Reference the existing facility instance.
    Facility& facility;

public:
    // ===================== Constructor ======================

    // Initialize the facility management interface.
    explicit FacilityInterface(Facility& facility);

    // ================= Facility Management ==================

    // Display current facility statistics.
    void displayFacilityStatus();

    // Manage facility upgrade interactions.
    void manageFacilityUpgrades();

    // Manage facility department construction interactions.
    void manageFacilityDepartments();
};
