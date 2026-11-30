#include "AnomalyResearch.h"
#include <cctype>
#include <utility>

// ============================================================
// AnomalyResearch.cpp
// Purpose: Implements anomaly research projects, including
//          initialization and retrieval of research details.
// ============================================================

// Advance anomaly research by one in-game day.
void AnomalyResearch::advanceProject()
{
    advanceProjectProgress();
}

// ===================== Constructor ==========================

// Initialize an anomaly research project.
AnomalyResearch::AnomalyResearch(
    std::string research_id,
    std::string name,
    int duration,
    int anomaly_id,
    int research_cost,
    ResearchType research_type,
    std::string unlocked_field
)
    : FacilityProject(std::move(name), duration),
    researchId(std::move(research_id)),
    anomalyId(anomaly_id),
    researchCost(research_cost),
    researchType(research_type),
    unlockedField(std::move(unlocked_field))
{
}

// ======================= Getters ============================

// Return the ID of the anomaly being researched.
int AnomalyResearch::getAnomalyId() const
{
    return anomalyId;
}

// Return the research point cost.
int AnomalyResearch::getResearchCost() const
{
    return researchCost;
}

// Return the research category.
ResearchType AnomalyResearch::getResearchType() const
{
    return researchType;
}

// Return the unique research project identifier.
std::string AnomalyResearch::getResearchId() const
{
    return researchId;
}

const std::string& AnomalyResearch::getUnlockedField() const
{
    return unlockedField;
}

// Validate the unlocked field against the research category.
bool AnomalyResearch::hasValidUnlockedField() const
{
    switch (researchType)
    {
    case ResearchType::Dossier:
        return !unlockedField.empty();

    case ResearchType::FacilityBenefit:
    case ResearchType::AnomalyPower:
        return unlockedField.empty();

    default:
        return false;
    }
}

// Validate the format of a research project identifier.
bool AnomalyResearch::isValidResearchId(
    const std::string& research_id)
{
    // Research IDs must contain exactly eight characters.
    if (research_id.length() != 8)
    {
        return false;
    }

    // Verify the AR prefix.
    if (research_id.substr(0, 2) != "AR")
    {
        return false;
    }

    // Verify that the remaining six characters are digits.
    for (std::size_t i = 2; i < research_id.length(); i++)
    {
        if (!std::isdigit(
            static_cast<unsigned char>(research_id[i])))
        {
            return false;
        }
    }

    return true;
}
