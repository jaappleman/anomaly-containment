#pragma once

// ============================================================
// Tech.h
// Purpose: Defines an individual anomaly technology, including
//          its research cost, engineering requirements,
//          development progress, and unlock status.
// ============================================================

// ======================== Includes ==========================

#include <string>

// ================= Technology Effect Types ==================

// Identifies the operational benefit of an unlocked technology.
enum class TechEffect
{
    POWER_GENERATION,
    FACILITY_STABILITY,
    CONTAINMENT_ENHANCEMENT,
    RESEARCH_GENERATION,
    FUNDING_ENHANCEMENT
};

// ===================== Class Declaration ====================

class Tech
{
private:
    // ================= Technology Information ===============

    int techID;
    std::string techName;
    std::string techDescription;

    // ================= Development Requirements =============

    int researchCost;
    int developmentRequired;

    // ================= Technology Effects =======================

    // Identifies the operational benefit of the technology.
    TechEffect effectType;

    // Determines the magnitude of the operational benefit.
    int effectAmount;

    // ================= Development State ====================

    int developmentProgress = 0;
    bool isUnderDevelopment = false;
    bool isUnlocked = false;

public:
    // ===================== Constructor ======================

    Tech(
        int tech_id,
        std::string tech_name,
        std::string tech_description,
        int research_cost,
        int development_required,
        TechEffect effect_type,
        int effect_amount
    );

    // ======================= Getters ========================

    int getTechID() const;
    std::string getTechName() const;
    std::string getTechDescription() const;

    int getResearchCost() const;
    int getDevelopmentRequired() const;
    int getDevelopmentProgress() const;

    bool getIsUnderDevelopment() const;
    bool getIsUnlocked() const;

    // Return the technology's operational effect type.
    TechEffect getEffectType() const;

    // Return the magnitude of the technology's effect.
    int getEffectAmount() const;

    // ================= Development Management ===============

    bool startDevelopment();
    void advanceDevelopment(int development_amount);

    // ================= State Restoration ====================

    // Restore validated technology development state.
    bool restoreDevelopmentState(
        int development_progress,
        bool is_under_development,
        bool is_unlocked
    );
};