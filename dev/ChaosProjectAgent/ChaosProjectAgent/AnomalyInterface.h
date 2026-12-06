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

    // ================= Artwork Presentation =================

    // Display the full artwork for a selected anomaly.
    void displayAnomalyArt(const std::string& anomalyID);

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
};
