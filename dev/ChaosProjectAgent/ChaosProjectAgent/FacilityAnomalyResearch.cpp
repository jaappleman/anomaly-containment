#include "Facility.h"
#include <algorithm>
#include <iostream>

// ============================================================
// FacilityAnomalyResearch.cpp
// Purpose: Implements anomaly research project management.
// ============================================================

// Check whether a research ID has already been registered.
bool Facility::researchIdExists(
    const std::string& research_id) const
{
    return std::find(
        registeredResearchIDs.begin(),
        registeredResearchIDs.end(),
        research_id) != registeredResearchIDs.end();
}

// Start a new anomaly research project.
bool Facility::startAnomalyResearch(
    const AnomalyResearch& research_project)
{
    // Retrieve the research project ID.
    const std::string& research_id =
        research_project.getResearchId();

    // Validate the research ID format.
    if (!AnomalyResearch::isValidResearchId(research_id))
    {
        return false;
    }

    // Prevent reuse of registered research IDs.
    if (researchIdExists(research_id))
    {
        return false;
    }

    // Verify that the anomaly has been discovered.
    if (findAnomalyById(research_project.getAnomalyId()) == nullptr)
    {
        return false;
    }

    // Verify that the research project has a valid cost.
    if (research_project.getResearchCost() <= 0)
    {
        return false;
    }

    // Verify that the Facility has sufficient research points.
    if (researchPoints < research_project.getResearchCost())
    {
        return false;
    }

    // Verify that the research project has a valid duration.
    if (research_project.getDaysRemaining() <= 0)
    {
        return false;
    }

    // Verify that the research category is recognized.
    switch (research_project.getResearchType())
    {
    case ResearchType::Dossier:
    case ResearchType::FacilityBenefit:
    case ResearchType::AnomalyPower:
        break;

    default:
        return false;
    }

    // Create a copy of the research project.
    auto newResearch =
        std::make_unique<AnomalyResearch>(research_project);

    // Deduct the research point cost.
    if (!spendResearchPoints(research_project.getResearchCost()))
    {
        return false;
    }

    // Register the research ID permanently.
    registeredResearchIDs.push_back(research_project.getResearchId());

    // Store the active research project.
    activeProjects.push_back(std::move(newResearch));

    return true;
}

// Advance all active anomaly research projects.
void Facility::processAnomalyResearch()
{
    for (const auto& project : activeProjects)
    {
        // Advance only anomaly research projects.
        if (dynamic_cast<AnomalyResearch*>(project.get()) != nullptr)
        {
            project->advanceProject();
        }
    }
}

// Find an anomaly research project by its unique ID.
const AnomalyResearch* Facility::findResearchById(
    const std::string& research_id) const
{
    for (const auto& project : activeProjects)
    {
        // Identify anomaly research projects.
        const AnomalyResearch* research =
            dynamic_cast<const AnomalyResearch*>(project.get());

        if (research != nullptr &&
            research->getResearchId() == research_id)
        {
            return research;
        }
    }

    return nullptr;
}

// Return the registered anomaly research IDs.
const std::vector<std::string>& Facility::getRegisteredResearchIDs() const
{
    return registeredResearchIDs;
}

// Remove a completed research project after its reward is processed.
void Facility::completeAnomalyResearch(
    const std::string& research_id)
{
    for (auto it = activeProjects.begin();
        it != activeProjects.end(); ++it)
    {
        // Identify anomaly research projects.
        AnomalyResearch* research =
            dynamic_cast<AnomalyResearch*>(it->get());

        if (research != nullptr &&
            research->getResearchId() == research_id)
        {
            // Only remove projects that have finished.
            if (!research->getIsCompleted())
            {
                return;
            }

            activeProjects.erase(it);
            return;
        }
    }
}

// Display active and completed anomaly research projects.
void Facility::displayAnomalyResearch() const
{
    std::cout << "\n========== ANOMALY RESEARCH ==========\n";

    bool hasActiveResearch = false;

    for (const auto& project : activeProjects)
    {
        const AnomalyResearch* research =
            dynamic_cast<const AnomalyResearch*>(project.get());

        if (research == nullptr)
            continue;

        hasActiveResearch = true;

        std::cout << "\nResearch ID: "
            << research->getResearchId();

        std::cout << "\nProject: "
            << research->getProjectName();

        std::cout << "\nAnomaly ID: "
            << research->getAnomalyId();

        std::cout << "\nResearch Cost: "
            << research->getResearchCost();

        std::cout << "\nDays Remaining: "
            << research->getDaysRemaining();

        std::cout << "\nResearch Category: ";

        switch (research->getResearchType())
        {
        case ResearchType::Dossier:
            std::cout << "Dossier Research";
            break;

        case ResearchType::FacilityBenefit:
            std::cout << "Facility Benefit";
            break;

        case ResearchType::AnomalyPower:
            std::cout << "Anomaly Power";
            break;

        default:
            std::cout << "Unknown";
            break;
        }

        std::cout << "\nStatus: "
            << (research->getIsCompleted()
                ? "Completed, Reward Pending"
                : "In Progress");

        std::cout << "\n";
    }

    if (!hasActiveResearch)
    {
        std::cout << "No active research projects.\n";
    }

    std::cout << "======================================\n";
}