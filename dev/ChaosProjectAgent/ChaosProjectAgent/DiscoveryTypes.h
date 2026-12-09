
#pragma once

// ============================================================
// DiscoveryTypes.h
// Purpose: Defines shared types used by anomaly discovery,
//          acquisition, and registration systems.
// ============================================================

// ===================== Discovery Source =====================

// Identifies the originating source of an anomaly discovery.
enum class DiscoverySource
{
    StandardMission,
    IntelligenceInvestigation,
    RandomEvent,
    PlannedEvent,
    AX000Narrative,
    AX008Narrative
};

// ===================== Discovery Pool =======================

// Identifies an anomaly's assigned discovery collection.
enum class DiscoveryPool
{
    Standard,
    Intelligence,
    Narrative,
    Special
};

// ===================== Stability Range ======================

// Defines the permitted initial stability range for
// a newly acquired anomaly.
struct StabilityRange
{
    int minimum = 0;
    int maximum = 100;
};


// ================= Discovery Reward Configuration ===========

// Defines outcome-dependent anomaly discovery probabilities.
struct DiscoveryRewardConfig
{
    // Discovery probability following a successful mission.
    int successChance = 0;

    // Discovery probability following a partially successful mission.
    int partialSuccessChance = 0;
};

