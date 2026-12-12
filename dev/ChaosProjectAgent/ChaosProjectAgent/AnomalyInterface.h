#pragma once

// ============================================================
// AnomalyInterface.h
// Purpose: Defines the AnomalyInterface class, which manages
//          anomaly-related player interactions, registry
//          presentation, artwork viewing, and maintenance.
// ============================================================

// ======================== Includes ==========================

#include <string>

// ================= Forward Declarations =====================

class Facility;

// ===================== Class Declaration ====================

class AnomalyInterface
{
private:
    // Reference the existing facility instance.
    Facility& facility;

public:
    // ===================== Constructor ======================

    // Initialize the anomaly management interface.
    explicit AnomalyInterface(Facility& facility);

    // ================= Anomaly Management ===================

    // Display the registered facility anomalies.
    void displayAnomalyRegistry();

    // Display the collected anomaly viewer.
    void displayAnomalyViewer();

    // Manage anomaly maintenance interactions.
    void performAnomalyMaintenance();

    // ================= Artwork Presentation =================

    // Display anomaly artwork in viewing or acquisition mode.
    void displayAnomalyArt(
        const std::string& anomalyID,
        bool newly_acquired = false,
        int starting_stability = -1
    );
};
