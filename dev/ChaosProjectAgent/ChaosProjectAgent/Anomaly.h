
#pragma once

// ============================================================
// Anomaly.h
// Purpose: Defines the Anomaly class and manages anomaly
//          identity, stability, status, and maintenance.
// ============================================================

// ======================== Includes ==========================

#include <string>

// ===================== Class Declaration ====================

class Anomaly
{
private:
    // Anomaly identification
    int anomalyId;
    std::string anomalyName;
    std::string anomalyDescription;
    // Anomaly condition
    int anomalyStability;

public:
    // ===================== Constructor ======================

    Anomaly(int anomaly_id, 
        std::string anomaly_name, 
        std::string anomaly_description,
        int starting_stability);

    // ===================== Display ==========================

    void displayInfo() const;

    // ================= Stability Management ==================

    void adjustStability(int change_amount);
    void performMaintenance(int repair_amount);
    // Retrieve the base daily stability decay.
    int getBaseDailyStabilityDecay() const;
    void applyDailyStabilityDecay(int decay_reduction = 0);

    // ======================= Getters =========================

    int getStability() const;
    int getAnomalyId() const;
    std::string getAnomalyName() const;
    std::string getAnomalyDescription() const;
    std::string getStatus() const;
};
