#pragma once

// ============================================================
// AnomalyResearch.h
// Purpose: Defines AnomalyResearch, a derived project class
//          that manages research projects involving anomalies.
// ============================================================

// ======================== Includes ==========================

#include <string>

#include "FacilityProject.h"

// ================= Research Categories ======================

enum class ResearchType
{
    Dossier,
    FacilityBenefit,
    AnomalyPower
};

// ===================== Class Declaration ====================

class AnomalyResearch : public FacilityProject
{
private:
    // ================= Research Information =================
    std::string researchId;
    int anomalyId;
    int researchCost;
    ResearchType researchType;
    std::string unlockedField;

public:
    // ================= Project Lifecycle ==================

    void advanceProject() override;

    // ===================== Constructor ======================

    AnomalyResearch(
        std::string research_id,
        std::string name,
        int duration,
        int anomaly_id,
        int research_cost,
        ResearchType research_type,
        std::string unlocked_field
    );

    // ======================= Getters ========================

    int getAnomalyId() const;
    int getResearchCost() const;
    ResearchType getResearchType() const;
    std::string getResearchId() const;
    const std::string& getUnlockedField() const;
    bool hasValidUnlockedField() const;
    static bool isValidResearchId(const std::string& research_id);
};