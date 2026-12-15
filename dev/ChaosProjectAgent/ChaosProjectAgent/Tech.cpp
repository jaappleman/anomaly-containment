#include "Tech.h"
#include <algorithm>

// ============================================================
// Tech.cpp
// Purpose: Implements technology information, development
//          progression, and completion management.
// ============================================================

// ===================== Constructor ==========================

// Initialize a technology definition.
Tech::Tech(
    int tech_id,
    std::string tech_name,
    std::string tech_description,
    int research_cost,
    int development_required,
    TechEffect effect_type,
    int effect_amount
)
    : techID(tech_id),
    techName(tech_name),
    techDescription(tech_description),
    researchCost(std::max(0, research_cost)),
    developmentRequired(std::max(1, development_required)),
    effectType(effect_type),
    effectAmount(std::max(0, effect_amount))
{
}

// ======================= Getters ============================

int Tech::getTechID() const
{
    return techID;
}

std::string Tech::getTechName() const
{
    return techName;
}

std::string Tech::getTechDescription() const
{
    return techDescription;
}

int Tech::getResearchCost() const
{
    return researchCost;
}

int Tech::getDevelopmentRequired() const
{
    return developmentRequired;
}

int Tech::getDevelopmentProgress() const
{
    return developmentProgress;
}

bool Tech::getIsUnderDevelopment() const
{
    return isUnderDevelopment;
}

bool Tech::getIsUnlocked() const
{
    return isUnlocked;
}

// Return the technology's operational effect type.
TechEffect Tech::getEffectType() const
{
    return effectType;
}

// Return the magnitude of the technology's effect.
int Tech::getEffectAmount() const
{
    return effectAmount;
}

// ================= Development Management ===================

// Begin development of an available technology.
bool Tech::startDevelopment()
{
    // Prevent duplicate development or redevelopment.
    if (isUnderDevelopment || isUnlocked)
    {
        return false;
    }

    isUnderDevelopment = true;

    return true;
}

// Apply engineering contributions toward development.
void Tech::advanceDevelopment(int development_amount)
{
    // Reject invalid or unauthorized development progress.
    if (!isUnderDevelopment ||
        isUnlocked ||
        development_amount <= 0)
    {
        return;
    }

    // Prevent progress from exceeding the development requirement.
    const int remainingDevelopment =
        developmentRequired - developmentProgress;

    developmentProgress += std::min(
        development_amount,
        remainingDevelopment
    );

    // Unlock the technology when development is complete.
    if (developmentProgress >= developmentRequired)
    {
        isUnderDevelopment = false;
        isUnlocked = true;
    }
}
