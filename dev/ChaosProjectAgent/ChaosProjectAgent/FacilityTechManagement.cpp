// ============================================================
// FacilityTechManagement.cpp
// Purpose: Manages facility technology registration,
//          development, personnel assignments, and
//          unlocked technology benefits.
// ============================================================

// ======================== Includes ==========================

#include "Engineer.h"
#include "Facility.h"
#include "TechDatabase.h"
#include <algorithm>
#include <string>

// ================= Technology Initialization =================

// Initialize the facility's technology registry.
void Facility::initializeTechnologies(
    const TechDatabase& database
)
{
    // Prevent replacing existing technology development states.
    if (!technologies.empty())
    {
        return;
    }

    // Copy master technology definitions into the facility.
    technologies = database.getCatalog();
}

// ================= Technology Registry =======================

// Retrieve the facility's technology registry.
const std::vector<Tech>& Facility::getTechnologies() const
{
    return technologies;
}

// Retrieve a registered technology by ID.
Tech* Facility::findTechById(int tech_id)
{
    for (Tech& tech : technologies)
    {
        if (tech.getTechID() == tech_id)
        {
            return &tech;
        }
    }

    return nullptr;
}

// Retrieve a registered technology without modifying it.
const Tech* Facility::findTechById(int tech_id) const
{
    for (const Tech& tech : technologies)
    {
        if (tech.getTechID() == tech_id)
        {
            return &tech;
        }
    }

    return nullptr;
}

// Determine whether a technology has been unlocked.
bool Facility::isTechUnlocked(int tech_id) const
{
    const Tech* tech = findTechById(tech_id);

    if (tech == nullptr)
    {
        return false;
    }

    return tech->getIsUnlocked();
}

// ================= Technology Personnel =====================

// Determine whether a staff member is assigned to technology development.
bool Facility::isStaffAssignedToTech(int staff_id) const
{
    for (const TechAssignment& assignment : techAssignments)
    {
        for (int assignedID : assignment.assignedStaffIDs)
        {
            if (assignedID == staff_id)
            {
                return true;
            }
        }
    }

    return false;
}

// Retrieve the personnel assigned to a specific technology.
std::vector<int> Facility::getTechAssignedStaffIDs(
    int tech_id
) const
{
    for (const TechAssignment& assignment : techAssignments)
    {
        if (assignment.techID == tech_id)
        {
            return assignment.assignedStaffIDs;
        }
    }

    return {};
}

// ================= Technology Development ===================

// Validate and initiate a technology development project.
TechStartResult Facility::startTechDevelopment(
    int tech_id,
    const std::vector<int>& assigned_staff_ids
)
{
    // Retrieve the requested technology.
    Tech* tech = findTechById(tech_id);

    if (tech == nullptr)
    {
        return TechStartResult::InvalidTechnology;
    }

    // Prevent development of an unlocked technology.
    if (tech->getIsUnlocked())
    {
        return TechStartResult::AlreadyUnlocked;
    }

    // Prevent duplicate active development projects.
    if (tech->getIsUnderDevelopment())
    {
        return TechStartResult::DevelopmentAlreadyActive;
    }

    // Require a completed Engineering Workshop.
    if (!isDepartmentBuilt(2))
    {
        return TechStartResult::PrerequisitesNotMet;
    }

    // Verify sufficient research points.
    if (getResearchPoints() < tech->getResearchCost())
    {
        return TechStartResult::InsufficientResearch;
    }

    // Require at least one assigned Engineer.
    if (assigned_staff_ids.empty())
    {
        return TechStartResult::InsufficientEngineers;
    }

    // Validate all selected personnel.
    for (int staffID : assigned_staff_ids)
    {
        Staff* staff = findStaffById(staffID);

        // Require a registered Engineer.
        if (dynamic_cast<Engineer*>(staff) == nullptr)
        {
            return TechStartResult::InvalidEngineer;
        }

        // Require personnel eligible for a new assignment.
        if (!canAssignStaff(staffID))
        {
            return TechStartResult::AssignmentFailed;
        }

        // Prevent duplicate personnel selections.
        if (std::count(
            assigned_staff_ids.begin(),
            assigned_staff_ids.end(),
            staffID) != 1)
        {
            return TechStartResult::AssignmentFailed;
        }
    }

    // Prevent duplicate technology assignment records.
    for (const TechAssignment& assignment : techAssignments)
    {
        if (assignment.techID == tech_id)
        {
            return TechStartResult::AssignmentFailed;
        }
    }

    // Register the validated personnel assignment.
    TechAssignment assignment;
    assignment.techID = tech_id;
    assignment.assignedStaffIDs = assigned_staff_ids;

    techAssignments.push_back(assignment);

    // Deduct the technology's research cost.
    if (!spendResearchPoints(tech->getResearchCost()))
    {
        techAssignments.pop_back();

        return TechStartResult::InsufficientResearch;
    }

    // Initiate technology development.
    if (!tech->startDevelopment())
    {
        // Refund research and remove the assignment.
        addResearchPoints(tech->getResearchCost());
        techAssignments.pop_back();

        return TechStartResult::AssignmentFailed;
    }

    return TechStartResult::Success;
}

// ================= Daily Technology Development =============

// Advance active technology projects and release personnel
// when development is completed.
void Facility::processTechDevelopment()
{
    auto it = techAssignments.begin();

    while (it != techAssignments.end())
    {
        // Retrieve the technology associated with this assignment.
        Tech* tech = findTechById(it->techID);

        // Remove invalid or inactive assignment records.
        if (tech == nullptr || !tech->getIsUnderDevelopment())
        {
            it = techAssignments.erase(it);

            continue;
        }

        // Process contributions from assigned Engineers.
        for (int staffID : it->assignedStaffIDs)
        {
            // Retrieve the assigned Engineer.
            Engineer* engineer =
                dynamic_cast<Engineer*>(findStaffById(staffID));

            // Skip invalid personnel.
            if (engineer == nullptr)
            {
                continue;
            }

            // Apply the Engineer's development contribution.
            engineer->developTech(*tech);

            // Advanced Development Division enhances engineering productivity.
            if (isDepartmentBuilt(8) && !tech->getIsUnlocked())
            {
                constexpr int developmentBonus = 3;

                tech->advanceDevelopment(developmentBonus);
            }

            // Stop development once the technology is unlocked.
            if (tech->getIsUnlocked())
            {
                break;
            }
        }

        // Release assigned personnel upon completion.
        if (tech->getIsUnlocked())
        {
            it = techAssignments.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

// ================= Unlocked Technology Effects ==============

// Calculate the cumulative benefit of unlocked technologies.
int Facility::getTechEffectBonus(
    TechEffect effect_type
) const
{
    int totalBonus = 0;

    for (const Tech& tech : technologies)
    {
        // Ignore technologies that have not been unlocked.
        if (!tech.getIsUnlocked())
        {
            continue;
        }

        // Accumulate matching technology effects.
        if (tech.getEffectType() == effect_type)
        {
            totalBonus += tech.getEffectAmount();
        }
    }

    return totalBonus;
}

// ================= Daily Technology Benefits =================

// Apply individually attributed passive resource benefits
// from unlocked technologies.
void Facility::processTechBenefits()
{
    // Construct an identifiable technology transaction source.
    const auto getTechnologySource = [](const Tech& tech)
        {
            return std::string("Technology | ID: ") +
                std::to_string(tech.getTechID()) +
                " | " +
                tech.getTechName();
        };

    // ================= Power Generation =====================

    // Apply individual technology power contributions.
    for (const Tech& tech : technologies)
    {
        if (!tech.getIsUnlocked() ||
            tech.getEffectType() != TechEffect::POWER_GENERATION)
        {
            continue;
        }

        const int previousPower = getPower();

        adjustPower(
            tech.getEffectAmount(),
            getTechnologySource(tech)
        );

        dailyOperationsRecord.resourceChanges.powerRestored +=
            getPower() - previousPower;
    }

    // ================= Stability Restoration ===============

    // Apply individual technology stability contributions.
    for (const Tech& tech : technologies)
    {
        if (!tech.getIsUnlocked() ||
            tech.getEffectType() != TechEffect::FACILITY_STABILITY)
        {
            continue;
        }

        const int previousStability = getFacilityStability();

        adjustFacilityStability(
            tech.getEffectAmount(),
            getTechnologySource(tech)
        );

        dailyOperationsRecord.resourceChanges.stabilityRestored +=
            getFacilityStability() - previousStability;
    }

    // ================= Research Generation ==================

    // Apply individual technology research contributions.
    for (const Tech& tech : technologies)
    {
        if (!tech.getIsUnlocked() ||
            tech.getEffectType() != TechEffect::RESEARCH_GENERATION)
        {
            continue;
        }

        const int previousResearch = getResearchPoints();

        addResearchPoints(
            tech.getEffectAmount(),
            getTechnologySource(tech)
        );

        dailyOperationsRecord.resourceChanges.researchGenerated +=
            getResearchPoints() - previousResearch;
    }
}

// ================= Technology State Restoration ============

// Restore technology development states and Engineer assignments.
bool Facility::restoreTechnologies(
    const std::vector<SavedTechnologyState>& saved_technologies
)
{
    // Require an initialized technology registry.
    if (technologies.empty())
    {
        return false;
    }

    // Create temporary storage to prevent partial restoration.
    std::vector<Tech> restoredTechnologies = technologies;
    std::vector<TechAssignment> restoredAssignments;

    // Track restored technologies and assigned personnel.
    std::vector<int> restoredTechIDs;
    std::vector<int> restoredStaffIDs;

    // Reset temporary technologies to their undeveloped states.
    for (Tech& tech : restoredTechnologies)
    {
        if (!tech.restoreDevelopmentState(0, false, false))
        {
            return false;
        }
    }

    // Validate and restore each saved technology.
    for (const SavedTechnologyState& saved : saved_technologies)
    {
        // Prevent duplicate technology records.
        if (std::find(
            restoredTechIDs.begin(),
            restoredTechIDs.end(),
            saved.techID) != restoredTechIDs.end())
        {
            return false;
        }

        // Locate the technology in the temporary registry.
        Tech* restoredTech = nullptr;

        for (Tech& tech : restoredTechnologies)
        {
            if (tech.getTechID() == saved.techID)
            {
                restoredTech = &tech;
                break;
            }
        }

        // Reject unregistered technology IDs.
        if (restoredTech == nullptr)
        {
            return false;
        }

        // Require the Engineering Workshop for developed technologies.
        if ((saved.isUnderDevelopment || saved.isUnlocked) &&
            !isDepartmentBuilt(2))
        {
            return false;
        }

        // Restore and validate the technology's development state.
        if (!restoredTech->restoreDevelopmentState(
            saved.developmentProgress,
            saved.isUnderDevelopment,
            saved.isUnlocked))
        {
            return false;
        }

        // Active development requires assigned Engineers.
        if (saved.isUnderDevelopment &&
            saved.assignedStaffIds.empty())
        {
            return false;
        }

        // Inactive technologies cannot retain assignments.
        if (!saved.isUnderDevelopment &&
            !saved.assignedStaffIds.empty())
        {
            return false;
        }

        // Validate assigned personnel.
        for (int staffID : saved.assignedStaffIds)
        {
            Staff* staff = findStaffById(staffID);

            // Require a registered Engineer.
            if (dynamic_cast<Engineer*>(staff) == nullptr)
            {
                return false;
            }

            // Prevent conflicts with other facility assignments.
            if (isStaffAssignedToUpgrade(staffID) ||
                isStaffAssignedToDepartment(staffID) ||
                isStaffAssignedToMission(staffID))
            {
                return false;
            }

            // Prevent duplicate assignments within or across projects.
            if (std::find(
                restoredStaffIDs.begin(),
                restoredStaffIDs.end(),
                staffID) != restoredStaffIDs.end())
            {
                return false;
            }

            restoredStaffIDs.push_back(staffID);
        }

        // Restore active technology assignments.
        if (saved.isUnderDevelopment)
        {
            TechAssignment assignment;

            assignment.techID = saved.techID;
            assignment.assignedStaffIDs = saved.assignedStaffIds;

            restoredAssignments.push_back(assignment);
        }

        // Record the successfully validated technology.
        restoredTechIDs.push_back(saved.techID);
    }

    // Commit the restored state only after all validation succeeds.
    technologies.swap(restoredTechnologies);
    techAssignments.swap(restoredAssignments);

    return true;
}