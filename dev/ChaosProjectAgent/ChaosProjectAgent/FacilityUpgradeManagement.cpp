#include "Facility.h"
#include "FacilityProject.h"
#include "FacilityUpgrade.h"
#include "Staff.h"
#include "Helper.h"
#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <memory>
#include <vector>

// ============================================================
// FacilityUpgradeManagement.cpp
// Purpose: Implements facility upgrade management, including
//          project creation, progression, completion, staffing,
//          and upgrade specifications.
// ============================================================

// ================= Upgrade Specifications ==================

struct UpgradeSpecification
{
    std::string upgradeName;
    int creditCost;
    int requiredStaff;
    int duration;
};

const UpgradeSpecification upgradeSpecifications[] =
{
    // Standard facility upgrades.
    { "Power Infrastructure", 600, 2, 3 },
    { "Containment Systems", 700, 2, 4 },
    { "Structural Infrastructure", 1000, 3, 5 },
    { "Research Laboratories", 800, 2, 4 },

    // Advanced facility upgrades.
    { "Advanced Energy Network", 3000, 3, 5 },
    { "Reinforced Containment Network", 3500, 3, 6 },
    { "Autonomous Research Network", 4000, 3, 6 },
    { "Institutional Support Network", 5000, 4, 7 }
};

// Calculate construction cost for a specific target upgrade level.
static int calculateUpgradeCost(
    int upgrade_type,
    int target_level
)
{
    const int upgradeCount = static_cast<int>(
        sizeof(upgradeSpecifications) /
        sizeof(upgradeSpecifications[0])
        );

    // Validate the upgrade type and target level.
    if (upgrade_type < 0 ||
        upgrade_type >= upgradeCount ||
        target_level < 1 ||
        target_level > 3)
    {
        return -1;
    }

    // Double the base construction cost for each successive level.
    const int costMultipliers[] = { 1, 2, 4 };

    return upgradeSpecifications[upgrade_type].creditCost
        * costMultipliers[target_level - 1];
}

// ================= Upgrade Project Management ===============

// Validate facility upgrade eligibility without modifying facility state.
UpgradeStartResult Facility::validateFacilityUpgrade(
    int upgrade_type
) const
{
    // Validate the upgrade type.
    if (upgrade_type < 0 ||
        upgrade_type >= static_cast<int>(
            facilityUpgradeLevels.size()))
    {
        return UpgradeStartResult::InvalidUpgrade;
    }

    // Advanced upgrades require the completed Facility Expansion department.
    if (upgrade_type >= 4 && !isDepartmentBuilt(9))
    {
        return UpgradeStartResult::PrerequisitesNotMet;
    }

    // Prevent upgrades beyond the maximum level.
    constexpr int maximum_upgrade_level = 3;

    if (facilityUpgradeLevels[upgrade_type] >=
        maximum_upgrade_level)
    {
        return UpgradeStartResult::MaximumLevelReached;
    }

    // Prevent duplicate active upgrades.
    for (const auto& project : activeProjects)
    {
        const FacilityUpgrade* upgrade =
            dynamic_cast<const FacilityUpgrade*>(
                project.get()
                );

        if (upgrade != nullptr &&
            upgrade->getUpgradeType() == upgrade_type)
        {
            return UpgradeStartResult::ProjectAlreadyActive;
        }
    }

    // Retrieve the upgrade specifications.
    const UpgradeSpecification& specification =
        upgradeSpecifications[upgrade_type];

    // Verify sufficient funding for the next upgrade level.
    if (credits < getUpgradeCost(upgrade_type))
    {
        return UpgradeStartResult::InsufficientCredits;
    }

    // Count eligible personnel without assigning them.
    int availableStaff = 0;

    for (const auto& staff : staffRoster)
    {
        if (staff != nullptr &&
            canAssignStaff(staff->getStaffId()))
        {
            availableStaff++;
        }
    }

    // Verify sufficient eligible personnel.
    if (availableStaff < specification.requiredStaff)
    {
        return UpgradeStartResult::InsufficientStaff;
    }

    return UpgradeStartResult::Success;
}

// Start a new facility upgrade project.
UpgradeStartResult Facility::startFacilityUpgrade(int upgrade_type)
{
    // Validate the upgrade type.
    if (upgrade_type < 0 ||
        upgrade_type >= static_cast<int>(facilityUpgradeLevels.size()))
    {
        return UpgradeStartResult::InvalidUpgrade;
    }

    // Advanced upgrades require the completed Facility Expansion department.
    if (upgrade_type >= 4 && !isDepartmentBuilt(9))
    {
        return UpgradeStartResult::PrerequisitesNotMet;
    }

    // Prevent starting an upgrade that is already at its maximum level.
    const int maximum_upgrade_level = 3;

    if (facilityUpgradeLevels[upgrade_type] >= maximum_upgrade_level)
    {
        return UpgradeStartResult::MaximumLevelReached;
    }

    // Prevent duplicate active upgrades of the same type.
    for (const auto& project : activeProjects)
    {
        // Identify facility upgrade projects.
        const FacilityUpgrade* upgrade =
            dynamic_cast<const FacilityUpgrade*>(project.get());

        if (upgrade != nullptr &&
            upgrade->getUpgradeType() == upgrade_type)
        {
            return UpgradeStartResult::ProjectAlreadyActive;
        }
    }

    // Retrieve the upgrade specifications.
    const UpgradeSpecification& specification =
        upgradeSpecifications[upgrade_type];

    // Calculate the construction cost for the next upgrade level.
    const int upgradeCost = getUpgradeCost(upgrade_type);

    // Check whether the facility can afford the upgrade.
    if (credits < upgradeCost)
    {
        return UpgradeStartResult::InsufficientCredits;
    }

    // Check whether enough staff are available for the upgrade.
    int availableStaff = 0;

    for (const auto& staff : staffRoster)
    {
        if (canAssignStaff(staff->getStaffId()))
        {
            availableStaff++;
        }
    }

    if (availableStaff < specification.requiredStaff)
    {
        return UpgradeStartResult::InsufficientStaff;
    }

    std::vector<int> newlyAssignedStaff;

    // Assign available staff to the upgrade.
    int staffAssigned = 0;

    for (const auto& staff : staffRoster)
    {
        if (staffAssigned >= specification.requiredStaff)
        {
            break;
        }

        int staff_id = staff->getStaffId();

        if (canAssignStaff(staff_id))
        {
            if (assignStaffToUpgrade(staff_id))
            {
                staffAssigned++;
                newlyAssignedStaff.push_back(staff_id);
            }
        }
    }

    // Roll back only assignments made during this attempt.
    if (staffAssigned < specification.requiredStaff)
    {
        for (int staff_id : newlyAssignedStaff)
        {
            unassignStaffFromUpgrade(staff_id);
        }

        return UpgradeStartResult::AssignmentFailed;
    }

    // Create the facility upgrade project.
    std::unique_ptr<FacilityUpgrade> newUpgrade =
        std::make_unique<FacilityUpgrade>(
            specification.upgradeName,
            facilityUpgradeLevels[upgrade_type],
            upgradeCost,
            specification.requiredStaff,
            specification.duration,
            upgrade_type,
            newlyAssignedStaff
        );

    // Deduct the upgrade cost.
    adjustCredits(-upgradeCost);

    // Store the active project.
    activeProjects.push_back(std::move(newUpgrade));

    return UpgradeStartResult::Success;
}

// Start a facility upgrade using manually selected personnel.
UpgradeStartResult Facility::startFacilityUpgrade(
    int upgrade_type,
    const std::vector<int>& selected_staff_ids
)
{
    // ================= Validate Upgrade Eligibility ===========

    const UpgradeStartResult validationResult =
        validateFacilityUpgrade(upgrade_type);

    if (validationResult != UpgradeStartResult::Success)
    {
        return validationResult;
    }

    // Retrieve the upgrade specifications.
    const UpgradeSpecification& specification =
        upgradeSpecifications[upgrade_type];

    // Calculate the construction cost for the next upgrade level.
    const int upgradeCost = getUpgradeCost(upgrade_type);

    // ================= Validate Selected Personnel ============

    // Require the exact number of personnel.
    if (static_cast<int>(selected_staff_ids.size()) !=
        specification.requiredStaff)
    {
        return UpgradeStartResult::InsufficientStaff;
    }

    std::vector<int> validatedStaffIDs;

    for (int staffID : selected_staff_ids)
    {
        // Verify that the selected staff member exists.
        if (findStaffById(staffID) == nullptr)
        {
            return UpgradeStartResult::AssignmentFailed;
        }

        // Verify that the selected staff member is eligible for assignment.
        if (!canAssignStaff(staffID))
        {
            return UpgradeStartResult::AssignmentFailed;
        }

        // Prevent duplicate personnel selections.
        for (int validatedID : validatedStaffIDs)
        {
            if (validatedID == staffID)
            {
                return UpgradeStartResult::AssignmentFailed;
            }
        }

        validatedStaffIDs.push_back(staffID);
    }

    // ================= Prepare Upgrade Project =================

    std::unique_ptr<FacilityUpgrade> newUpgrade =
        std::make_unique<FacilityUpgrade>(
            specification.upgradeName,
            facilityUpgradeLevels[upgrade_type],
            upgradeCost,
            specification.requiredStaff,
            specification.duration,
            upgrade_type,
            validatedStaffIDs
        );

    // ================= Assign Selected Personnel ==============

    std::vector<int> newlyAssignedStaff;

    for (int staffID : validatedStaffIDs)
    {
        if (!assignStaffToUpgrade(staffID))
        {
            // Roll back assignments made during this attempt.
            for (int assignedID : newlyAssignedStaff)
            {
                unassignStaffFromUpgrade(assignedID);
            }

            return UpgradeStartResult::AssignmentFailed;
        }

        newlyAssignedStaff.push_back(staffID);
    }

    // ================= Start Upgrade Project ====================

    // Store the active upgrade project.
    activeProjects.push_back(std::move(newUpgrade));

    // Deduct the upgrade cost.
    adjustCredits(-upgradeCost);

    return UpgradeStartResult::Success;
}

// Advance active upgrades, record daily progress,
// and remove completed projects.
void Facility::processFacilityUpgrades()
{
    // Clear the previous day's upgrade report.
    dailyOperationsRecord.upgradeProgress.clear();

    for (auto it = activeProjects.begin();
        it != activeProjects.end(); )
    {
        // Identify facility upgrade projects.
        FacilityUpgrade* upgrade =
            dynamic_cast<FacilityUpgrade*>(it->get());

        // Skip projects that are not facility upgrades.
        if (upgrade == nullptr)
        {
            ++it;
            continue;
        }

        // Advance the upgrade project.
        upgrade->advanceProject();

        // Capture the updated upgrade progress.
        DailyProjectProgress progress;

        progress.projectName = upgrade->getProjectName();
        progress.totalDuration = upgrade->getTotalDuration();
        progress.daysRemaining = upgrade->getDaysRemaining();
        progress.completed = upgrade->getIsCompleted();

        dailyOperationsRecord.upgradeProgress.push_back(progress);

        // Process completed upgrades.
        if (upgrade->getIsCompleted())
        {
            completeFacilityUpgrade(upgrade->getUpgradeType());

            it = activeProjects.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

// Apply the effects of a completed facility upgrade.
void Facility::completeFacilityUpgrade(int upgrade_type)
{
    if (upgrade_type < 0 ||
        upgrade_type >= static_cast<int>(facilityUpgradeLevels.size()))
    {
        return;
    }

    // Increase the upgrade level.
    facilityUpgradeLevels[upgrade_type]++;

    std::cout << "\n========== PROJECT COMPLETED ==========\n";
    std::cout << "Facility upgrade completed successfully!\n";

    // Find the completed upgrade project.
    for (const auto& project : activeProjects)
    {
        // Identify facility upgrade projects.
        const FacilityUpgrade* upgrade =
            dynamic_cast<const FacilityUpgrade*>(project.get());

        if (upgrade != nullptr &&
            upgrade->getUpgradeType() == upgrade_type &&
            upgrade->getIsCompleted())
        {
            // Release only staff assigned to this project.
            for (int staff_id : upgrade->getAssignedStaffIds())
            {
                unassignStaffFromUpgrade(staff_id);

                Staff* releasedStaff = findStaffById(staff_id);

                if (releasedStaff != nullptr)
                {
                    std::cout << "Staff member released for duty: "
                        << releasedStaff->getStaffName()
                        << " (ID: " << staff_id << ")\n";
                }
            }

            std::cout << "======================================\n";

            break;
        }
    }
}

// ================= Upgrade State Restoration ================

// Restore completed upgrade levels and active construction.
bool Facility::restoreFacilityUpgrades(
    const std::vector<int>& saved_levels,
    const std::vector<SavedUpgradeProject>& saved_projects
)
{
    // Validate the number of saved upgrade levels.
    if (saved_levels.size() != facilityUpgradeLevels.size())
    {
        return false;
    }

    // Validate all completed upgrade levels.
    for (int level : saved_levels)
    {
        if (level < 0 || level > 3)
        {
            return false;
        }
    }

    // Prepare temporary project and personnel registries.
    std::vector<std::unique_ptr<FacilityProject>> restoredProjects;
    std::vector<int> restoredAssignments;
    std::vector<int> restoredUpgradeTypes;

    // Reconstruct each saved active upgrade.
    for (const SavedUpgradeProject& saved : saved_projects)
    {
        const int type = saved.upgradeType;

        // Validate the upgrade type.
        if (type < 0 ||
            type >= static_cast<int>(saved_levels.size()))
        {
            return false;
        }

        // Prevent duplicate active upgrade projects.
        if (std::find(
            restoredUpgradeTypes.begin(),
            restoredUpgradeTypes.end(),
            type) != restoredUpgradeTypes.end())
        {
            return false;
        }

        // Validate the target upgrade level.
        if (saved_levels[type] >= 3 ||
            saved.targetLevel != saved_levels[type] + 1)
        {
            return false;
        }

        // Retrieve the authoritative upgrade specifications.
        const UpgradeSpecification& specification =
            upgradeSpecifications[type];

        // Validate the remaining construction duration.
        if (saved.daysRemaining <= 0 ||
            saved.daysRemaining > specification.duration)
        {
            return false;
        }

        // Validate the number of assigned personnel.
        if (saved.assignedStaffIds.size() !=
            static_cast<std::size_t>(specification.requiredStaff))
        {
            return false;
        }

        // Validate each assigned staff member.
        for (int staffID : saved.assignedStaffIds)
        {
            // Reject nonexistent personnel.
            if (findStaffById(staffID) == nullptr)
            {
                return false;
            }

            // Prevent duplicate personnel assignments.
            if (std::find(
                restoredAssignments.begin(),
                restoredAssignments.end(),
                staffID) != restoredAssignments.end())
            {
                return false;
            }

            // Prevent conflicting assignments.
            if (isStaffAssignedToDepartment(staffID) ||
                isStaffAssignedToMission(staffID))
            {
                return false;
            }

            restoredAssignments.push_back(staffID);
        }

        // Reconstruct the upgrade using its original specifications.
        std::unique_ptr<FacilityUpgrade> restoredUpgrade =
            std::make_unique<FacilityUpgrade>(
                specification.upgradeName,
                saved_levels[type],
                calculateUpgradeCost(type, saved.targetLevel),
                specification.requiredStaff,
                specification.duration,
                type,
                saved.assignedStaffIds
            );

        // Restore the saved construction progress.
        if (!restoredUpgrade->restoreProjectProgress(
            saved.daysRemaining))
        {
            return false;
        }

        // Register the reconstructed project.
        restoredProjects.push_back(std::move(restoredUpgrade));
        restoredUpgradeTypes.push_back(type);
    }

    // Apply the validated upgrade state.
    facilityUpgradeLevels = saved_levels;
    activeProjects = std::move(restoredProjects);
    staffAssignedToUpgrade = std::move(restoredAssignments);

    // Discard outdated daily upgrade reports.
    dailyOperationsRecord.upgradeProgress.clear();

    return true;
}

// ================= Upgrade Information ======================

// Get the current level of a facility upgrade.
int Facility::getUpgradeLevel(int upgrade_type) const
{
    if (upgrade_type < 0 ||
        upgrade_type >= static_cast<int>(facilityUpgradeLevels.size()))
    {
        return -1;
    }

    return facilityUpgradeLevels[upgrade_type];
}

// Return the construction cost of the next upgrade level.
int Facility::getUpgradeCost(int upgrade_type) const
{
    const int currentLevel = getUpgradeLevel(upgrade_type);

    // Reject invalid or fully upgraded facility systems.
    if (currentLevel < 0 || currentLevel >= 3)
    {
        return -1;
    }

    return calculateUpgradeCost(
        upgrade_type,
        currentLevel + 1
    );
}

// Return the number of staff required for an upgrade.
int Facility::getUpgradeRequiredStaff(int upgrade_type) const
{
    if (upgrade_type < 0 ||
        upgrade_type >= static_cast<int>(
            sizeof(upgradeSpecifications) / sizeof(upgradeSpecifications[0])))
    {
        return -1;
    }

    return upgradeSpecifications[upgrade_type].requiredStaff;
}

// Return the construction duration of an upgrade.
int Facility::getUpgradeDuration(int upgrade_type) const
{
    if (upgrade_type < 0 ||
        upgrade_type >= static_cast<int>(
            sizeof(upgradeSpecifications) / sizeof(upgradeSpecifications[0])))
    {
        return -1;
    }

    return upgradeSpecifications[upgrade_type].duration;
}

// =================== Upgrade Display ========================

// Display facility upgrade levels and active construction projects.
void Facility::displayFacilityUpgrades() const
{
    const std::string upgradeNames[] =
    {
        "Power Infrastructure",
        "Containment Systems",
        "Structural Infrastructure",
        "Research Laboratories",
        "Advanced Energy Network",
        "Reinforced Containment Network",
        "Autonomous Research Network",
        "Institutional Support Network"
    };

    // Position the upgrade information beneath the selection menu.
    Helper::MoveCursor(60, 28);

    std::cout << "========= COMPLETED UPGRADE LEVELS ========";

    // Display current upgrade levels.
    short displayRow = 30;

    for (int i = 0; i < static_cast<int>(facilityUpgradeLevels.size()); i++)
    {
        Helper::MoveCursor(60, displayRow++);

        std::cout << upgradeNames[i]
            << " | Level: " << facilityUpgradeLevels[i]
            << "/3";
    }

    // Display the active construction section.
    Helper::MoveCursor(60, displayRow++);

    std::cout << "---------- ACTIVE CONSTRUCTION ----------";

    bool hasActiveUpgrades = false;

    for (const auto& project : activeProjects)
    {
        const FacilityUpgrade* upgrade =
            dynamic_cast<const FacilityUpgrade*>(project.get());

        if (upgrade == nullptr)
            continue;

        hasActiveUpgrades = true;

        int upgradeType = upgrade->getUpgradeType();

        // Display the active upgrade project.
        Helper::MoveCursor(60, displayRow++);

        std::cout << upgradeNames[upgradeType]
            << " | Target Level: " << upgrade->getUpgradeLevel()
            << " | Days Remaining: " << upgrade->getDaysRemaining();

        // Display the staff assigned to the project.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "Assigned Staff: ";

        const std::vector<int>& staffIds =
            upgrade->getAssignedStaffIds();

        for (int staffId : staffIds)
        {
            std::cout << staffId << " ";
        }

        // Advance the display position beyond the assigned staff.
        displayRow++;
    }

    if (!hasActiveUpgrades)
    {
        // Display the absence of active upgrade projects.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "No active upgrade projects.";
    }

    // Display the closing divider beneath the upgrade information.
    Helper::MoveCursor(60, displayRow++);

    std::cout << "==========================================";
}
