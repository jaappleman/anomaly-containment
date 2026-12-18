// ============================================================
// FacilityInterface.cpp
// Purpose: Implements facility-related player interactions,
//          status presentation, upgrades, and department
//          management operations.
// ============================================================

// ======================== Includes ==========================

#include "FacilityInterface.h"
#include "Facility.h"
#include "Helper.h"
#include "Sound.h"
#include "Staff.h"
#include "StaffInterface.h"
#include <algorithm>
#include <vector>
#include <iostream>
#include <string>

// ===================== Constructor ==========================

// Initialize the facility management interface.
FacilityInterface::FacilityInterface(Facility& facility)
    : facility(facility)
{
}

// ================= Facility Management ======================

// Display current facility statistics.
void FacilityInterface::displayFacilityStatus()
{
    facility.displayStatus();
}

// Allow the player to view and initiate facility upgrades.
void FacilityInterface::manageFacilityUpgrades()
{
    constexpr int standardUpgradeCount = 4;
    constexpr int upgradeCount = 8;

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

    // Recruitment bonuses provided by standard upgrades.
    const std::string standardBenefits[] =
    {
        "Technician +2 Skill | Engineer +1 Skill per level",
        "Containment Specialist +2 Skill per level",
        "All Recruits +1 Skill per level",
        "Researcher +2 Skill | Engineer +1 Skill per level"
    };

    const std::string advancedBenefits[] =
    {
        "+10 Power/day per level",
        "+5 Facility Stability/day per level",
        "+5 Research Points/day per level",
        "+100 Credits/day per level"
    };

    const bool advancedUnlocked = facility.isDepartmentBuilt(9);

    int upgradePage = 0;
    int choice = -1;
    short displayRow = 12;
    std::string validationMessage;

    // Keep the upgrade menu open while navigating between pages.
    while (true)
    {
        const Helper::PaginationInfo pagination =
            Helper::CalculatePagination(upgradeCount, standardUpgradeCount, upgradePage);
        upgradePage = pagination.currentPage;

        Helper::ClearRightPanel();
        facility.displayStatus();

        displayRow = 12;

        Helper::MoveCursor(60, displayRow++);
        std::cout << "============================================="
            << Helper::STEEL_BLUE
            << " FACILITY UPGRADES "
            << Helper::RESET << "====";

        Helper::MoveCursor(60, displayRow++);
        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "Infrastructure is the architecture of survival."
            << Helper::RESET;

        bool allUpgradesComplete = true;

        for (int i = pagination.startIndex; i < pagination.endIndex; ++i)
        {
            // Separate standard and advanced infrastructure.
            if (i == 0 || i == standardUpgradeCount)
            {
                ++displayRow;
                Helper::MoveCursor(60, displayRow++);
                std::cout << Helper::CYAN
                    << (i == 0 ? "STANDARD UPGRADES" : "ADVANCED UPGRADES")
                    << Helper::RESET;

                if (i == standardUpgradeCount && !advancedUnlocked)
                {
                    Helper::MoveCursor(60, displayRow++);
                    std::cout << Helper::AMBER
                        << "Requires completed Facility Expansion department."
                        << Helper::RESET;
                }
            }

            const int currentLevel = facility.getUpgradeLevel(i);
            const bool advanced = i >= standardUpgradeCount;
            const bool locked = advanced && !advancedUnlocked;

            Helper::MoveCursor(60, displayRow++);

            std::cout << (locked ? Helper::DARK_GRAY : Helper::ICE_BLUE)
                << "[" << i + 1 << "] " << upgradeNames[i]
                << Helper::RESET
                << " | Level: " << currentLevel << "/3";

            if (locked)
            {
                std::cout << " | " << Helper::AMBER << "LOCKED"
                    << Helper::RESET;
            }
            else if (currentLevel >= 3)
            {
                std::cout << " | " << Helper::EMERALD << "MAX LEVEL"
                    << Helper::RESET;
            }
            else
            {
                allUpgradesComplete = false;

                std::cout << " | Cost: "
                    << facility.getUpgradeCost(i) << " Credits";

                Helper::MoveCursor(60, displayRow++);
                std::cout << "   | Target Level: " << currentLevel + 1
                    << " | Staff: " << facility.getUpgradeRequiredStaff(i)
                    << " | Duration: " << facility.getUpgradeDuration(i)
                    << " Days";
            }

            // Display the benefit provided by each upgrade level.
            Helper::MoveCursor(60, displayRow++);

            if (advanced)
            {
                std::cout << (locked ? Helper::DARK_GRAY : Helper::STEEL_BLUE)
                    << "   Benefit: "
                    << advancedBenefits[i - standardUpgradeCount]
                    << Helper::RESET;
            }
            else
            {
                std::cout << Helper::STEEL_BLUE
                    << "   Recruitment: "
                    << standardBenefits[i]
                    << Helper::RESET;
            }
        }

        if (allUpgradesComplete && (upgradePage == 0 || advancedUnlocked))
        {
            Helper::MoveCursor(60, ++displayRow);
            std::cout << Helper::EMERALD
                << "All available upgrades on this page are complete."
                << Helper::RESET;
            ++displayRow;
        }

        // Display active projects without duplicating completed upgrade levels.
        Helper::MoveCursor(60, ++displayRow);
        std::cout << Helper::CYAN << "ACTIVE CONSTRUCTION" << Helper::RESET;
        ++displayRow;

        bool hasActiveUpgrades = false;

        for (const FacilityProject* project : facility.getActiveProjects())
        {
            const FacilityUpgrade* upgrade =
                dynamic_cast<const FacilityUpgrade*>(project);

            if (upgrade == nullptr)
            {
                continue;
            }

            const int upgradeType = upgrade->getUpgradeType();

            if (upgradeType < pagination.startIndex ||
                upgradeType >= pagination.endIndex)
            {
                continue;
            }

            hasActiveUpgrades = true;

            Helper::MoveCursor(60, displayRow++);
            std::cout << upgradeNames[upgradeType]
                << " | Target Level: " << upgrade->getUpgradeLevel()
                << " | Days Remaining: " << Helper::AMBER
                << upgrade->getDaysRemaining() << Helper::RESET;

            Helper::MoveCursor(60, displayRow++);
            std::cout << "Assigned Staff: ";

            for (int staffID : upgrade->getAssignedStaffIds())
            {
                std::cout << staffID << " ";
            }
        }

        if (!hasActiveUpgrades)
        {
            Helper::MoveCursor(60, displayRow++);
            std::cout << "No active upgrade projects.";
        }

        ++displayRow;
        Helper::DisplayPaginationNavigation(pagination, 60, displayRow);

        Helper::MoveCursor(60, displayRow++);
        std::cout << Helper::STEEL_BLUE
            << "===================================================================="
            << Helper::RESET;

        // Position the upgrade selection prompt beneath the upgrade information.
        Helper::MoveCursor(60, displayRow + 1);

        if (!validationMessage.empty())
        {
            std::cout << Helper::SCARLET << validationMessage << Helper::RESET;
            Helper::MoveCursor(60, displayRow + 2);
        }
        std::cout << "Select an upgrade: ";
        // Read the upgrade selection with Spacebar navigation enabled.
        std::string input;
        if (!Helper::ReadMenuInput(input, true))
        {
            return;
        }

        const auto navigation = Helper::ProcessPaginationInput(
            input, upgradePage, pagination.totalPages);
        if (navigation == Helper::PaginationResult::PageChanged)
        {
            Sound::Play("Sounds/pageturn.wav");
            validationMessage.clear();
            continue;
        }
        if (navigation == Helper::PaginationResult::BoundaryReached)
        {
            Sound::PlayReject();
            validationMessage = "No additional pages available in that direction.";
            continue;
        }

        if (!Helper::TryParseInteger(input, choice))
        {
            choice = -1;
        }

        if (choice == 0)
        {
            // Play dedicated return navigation audio.
            Sound::Play("Sounds/keypress.wav");

            // Clear the right panel.
            Helper::ClearRightPanel();

            // Restore the facility status display.
            facility.displayStatus();

            return;
        }

        if (choice <= pagination.startIndex || choice > pagination.endIndex)
        {
            Sound::PlayReject();
            validationMessage = "Invalid upgrade selection for this page.";
            continue;
        }

        break;
    }

    const int upgradeType = choice - 1;

    // Validate upgrade eligibility before selecting personnel.
    UpgradeStartResult upgradeResult =
        facility.validateFacilityUpgrade(upgradeType);

    if (upgradeResult == UpgradeStartResult::Success)
    {
        // Retrieve upgrade specifications.
        const int upgradeCost =
            facility.getUpgradeCost(upgradeType);

        const int requiredStaff =
            facility.getUpgradeRequiredStaff(upgradeType);

        const int upgradeDuration =
            facility.getUpgradeDuration(upgradeType);

        const int currentLevel =
            facility.getUpgradeLevel(upgradeType);

        // Collect available personnel.
        std::vector<int> availableStaffIDs;

        for (const Staff* staff : facility.getStaffRoster())
        {
            if (staff == nullptr)
            {
                continue;
            }

            const int staffID = staff->getStaffId();

            if (facility.canAssignStaff(staffID))
            {
                availableStaffIDs.push_back(staffID);
            }
        }

        // Configure personnel assignment pagination.
        constexpr int staffPerPage = 10;

        int currentPage = 0;

        std::vector<int> selectedStaffIDs;

        std::string validationMessage;

        // Display the current personnel assignment page.
        auto displayAssignmentPage = [&]()
        {
                Helper::ClearRightPanel();

                facility.displayStatus();

                displayRow = 12;

                // Display the upgrade assignment heading.
                Helper::MoveCursor(60, displayRow++);

                std::cout << "=========================="
                    << Helper::STEEL_BLUE
                    << " FACILITY UPGRADE ASSIGNMENT "
                    << Helper::RESET << "====";

                Helper::MoveCursor(60, displayRow++);

                std::cout << Helper::STEEL_BLUE
                    << Helper::ITALIC
                    << "Infrastructure is the architecture of survival."
                    << Helper::RESET;

                displayRow++;

                // Display the selected upgrade.
                Helper::MoveCursor(60, displayRow++);

                std::cout << Helper::ICE_BLUE
                    << upgradeNames[upgradeType]
                    << Helper::RESET;

                // Display current and target upgrade levels.
                Helper::MoveCursor(60, displayRow++);

                std::cout << "Upgrade Level: "
                    << currentLevel
                    << " -> "
                    << Helper::EMERALD
                    << currentLevel + 1
                    << Helper::RESET;

                // Display upgrade requirements.
                Helper::MoveCursor(60, displayRow++);

                std::cout << "Upgrade Cost: "
                    << upgradeCost
                    << " Credits";

                Helper::MoveCursor(60, displayRow++);

                std::cout << "Required Personnel: "
                    << requiredStaff;

                Helper::MoveCursor(60, displayRow++);

                std::cout << "Upgrade Duration: "
                    << upgradeDuration
                    << " Days";

                displayRow++;

                // Calculate personnel pagination.
                const Helper::PaginationInfo pagination =
                    Helper::CalculatePagination(
                        static_cast<int>(availableStaffIDs.size()),
                        staffPerPage,
                        currentPage
                    );

                currentPage = pagination.currentPage;

                // Display available personnel.
                Helper::MoveCursor(60, displayRow++);

                std::cout << Helper::CYAN
                    << "ELIGIBLE PERSONNEL"
                    << Helper::RESET
                    << " | Total: "
                    << availableStaffIDs.size();

                for (int i = pagination.startIndex;
                    i < pagination.endIndex;
                    ++i)
                {
                    const int staffID = availableStaffIDs[i];

                    const Staff* staff =
                        facility.findStaffById(staffID);

                    if (staff == nullptr)
                    {
                        continue;
                    }

                    // Determine whether the person is already selected.
                    const bool alreadySelected =
                        std::find(
                            selectedStaffIDs.begin(),
                            selectedStaffIDs.end(),
                            staffID
                        ) != selectedStaffIDs.end();

                    Helper::MoveCursor(60, displayRow++);

                    std::cout << "ID: "
                        << staffID
                        << " | Name: "
                        << staff->getStaffName()
                        << " | Skill: "
                        << staff->getSkillLevel()
                        << " | "
                        << (alreadySelected
                            ? Helper::CYAN
                            : Helper::EMERALD)
                        << (alreadySelected
                            ? "Selected"
                            : "Available")
                        << Helper::RESET;
                }

                displayRow++;

                // Display navigation while personnel selection is active.
                if (static_cast<int>(selectedStaffIDs.size()) <
                    requiredStaff)
                {
                    Helper::DisplayPaginationNavigation(
                        pagination,
                        60,
                        displayRow
                    );
                }

                // Display personnel selection progress.
                Helper::MoveCursor(60, displayRow++);

                std::cout << Helper::CYAN
                    << "Personnel Selected: "
                    << selectedStaffIDs.size()
                    << " / "
                    << requiredStaff
                    << Helper::RESET;

                return pagination;
        };

        // Collect the required personnel selections.
        while (static_cast<int>(selectedStaffIDs.size()) <
            requiredStaff)
        {
            const Helper::PaginationInfo pagination =
                displayAssignmentPage();

            // Display persistent validation feedback.
            if (!validationMessage.empty())
            {
                Helper::MoveCursor(60, displayRow++);

                std::cout << Helper::SCARLET
                    << validationMessage
                    << Helper::RESET;
            }

            // Request the next personnel ID.
            Helper::MoveCursor(60, ++displayRow);

            std::cout << "Enter Personnel ID "
                << selectedStaffIDs.size() + 1
                << " of "
                << requiredStaff
                << ": ";

            std::string input;

            if (!Helper::ReadMenuInput(input, true))
            {
                return;
            }

            validationMessage.clear();

            // Process pagination navigation.
            const Helper::PaginationResult navigationResult =
                Helper::ProcessPaginationInput(
                    input,
                    currentPage,
                    pagination.totalPages
                );

            if (navigationResult ==
                Helper::PaginationResult::PageChanged)
            {
                Sound::Play("Sounds/pageturn.wav");

                continue;
            }

            if (navigationResult ==
                Helper::PaginationResult::BoundaryReached)
            {
                Sound::PlayReject();

                validationMessage =
                    "No additional pages available in that direction.";

                continue;
            }

            // Convert the input into a personnel ID.
            int selectedID = -1;

            if (!Helper::TryParseInteger(input, selectedID))
            {
                selectedID = -1;
            }

            // Cancel without modifying facility state.
            if (selectedID == 0)
            {
                Sound::Play("Sounds/keypress.wav");

                Helper::ClearRightPanel();

                facility.displayStatus();

                return;
            }

            // Verify personnel availability.
            const bool available =
                std::find(
                    availableStaffIDs.begin(),
                    availableStaffIDs.end(),
                    selectedID
                ) != availableStaffIDs.end();

            // Prevent duplicate personnel selections.
            const bool alreadySelected =
                std::find(
                    selectedStaffIDs.begin(),
                    selectedStaffIDs.end(),
                    selectedID
                ) != selectedStaffIDs.end();

            if (!available || alreadySelected)
            {
                Sound::PlayReject();

                validationMessage =
                    "Invalid or already selected personnel ID.";

                continue;
            }

            // Store the selection without assigning personnel.
            selectedStaffIDs.push_back(selectedID);

            Sound::PlayAccept();
        }

        // Refresh the completed assignment interface.
        displayAssignmentPage();

        displayRow++;

        // Display final upgrade authorization.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::EMERALD
            << "All required personnel selected."
            << Helper::RESET;

        Helper::MoveCursor(60, displayRow++);

        std::cout << "[1] Confirm Upgrade | [SPACE] Cancel";

        Helper::MoveCursor(60, ++displayRow);

        std::cout << "Enter your choice: ";

        const int confirmation =
            Helper::ReadMenuChoice(true);

        // Cancel if authorization is not provided.
        if (confirmation != 1)
        {
            if (confirmation == 0)
            {
                Sound::Play("Sounds/keypress.wav");
            }
            else
            {
                Sound::PlayReject();
            }

            Helper::ClearRightPanel();

            facility.displayStatus();

            return;
        }

        // Begin the upgrade using the selected personnel.
        upgradeResult = facility.startFacilityUpgrade(
            upgradeType,
            selectedStaffIDs
        );
    }

    if (upgradeResult == UpgradeStartResult::Success)
    {
        // Play confirmation audio.
        Sound::PlayAccept();

        // Clear the personnel assignment interface.
        Helper::ClearRightPanel();

        facility.displayStatus();

        // Display the updated personnel roster.
        StaffInterface staffInterface(facility);

        staffInterface.displayStaffRoster(
            "Facility upgrade project started successfully!"
        );

        return;
    }
    else
    {
        // Play failure audio for an unsuccessful upgrade attempt.
        Sound::PlayReject();

        // Clear the previous interface and restore facility status.
        Helper::ClearRightPanel();

        facility.displayStatus();

        // Position the specific failure message.
        Helper::MoveCursor(60, 12);

        // Identify the reason the upgrade could not start.
        switch (upgradeResult)
        {
        case UpgradeStartResult::InvalidUpgrade:
            std::cout << Helper::SCARLET
                << "Invalid facility upgrade selection."
                << Helper::RESET;
            break;

        case UpgradeStartResult::MaximumLevelReached:
            std::cout << Helper::SCARLET
                << "This upgrade has already reached its maximum level."
                << Helper::RESET;
            break;

        case UpgradeStartResult::ProjectAlreadyActive:
            std::cout << Helper::SCARLET
                << "This upgrade is already under construction."
                << Helper::RESET;
            break;

        case UpgradeStartResult::PrerequisitesNotMet:
            std::cout << Helper::SCARLET
                << "Complete the Facility Expansion department to unlock this upgrade."
                << Helper::RESET;
            break;

        case UpgradeStartResult::InsufficientCredits:
            std::cout << Helper::SCARLET
                << "Insufficient credits to start this upgrade."
                << Helper::RESET;
            break;

        case UpgradeStartResult::InsufficientStaff:
            std::cout << Helper::SCARLET
                << "Not enough available staff to start this upgrade."
                << Helper::RESET;
            break;

        case UpgradeStartResult::AssignmentFailed:
            std::cout << Helper::SCARLET
                << "Unable to assign the required staff to this upgrade."
                << Helper::RESET;
            break;

        default:
            std::cout << Helper::SCARLET
                << "An unexpected upgrade error occurred."
                << Helper::RESET;
            break;
        }
    }

    // Allow the player to read the upgrade failure message.
    Helper::MoveCursor(60, 14);

    std::cout << "Press Enter to continue...";

    Helper::PauseConsoleWindow(true);
}

// ================= Facility Department Management ============

// Manage facility department construction interactions.
void FacilityInterface::manageFacilityDepartments()
{
    // Keep the department menu open until the player returns.
    while (true)
    {
        // Clear the previous department display.
        Helper::ClearRightPanel();

        // Display the current facility status above the department menu.
        facility.displayStatus();

        // Capture the facility department display output.
        const std::string departmentOutput =
            Helper::CaptureOutput([this]()
                {
                    facility.displayFacilityDepartments();
                });

        // Position the department heading in the right-hand panel.
        Helper::MoveCursor(60, 12);

        std::cout << "==========================================="
            << Helper::STEEL_BLUE
            << " FACILITY DEPARTMENTS "
            << Helper::RESET << "====";

        // Display the Foundation's development doctrine.
        Helper::MoveCursor(60, 13);

        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "Every foundation supports a greater purpose."
            << Helper::RESET;

        // Render department information and retrieve the next display row.
        short displayRow =
            Helper::RenderPositionedText(
                departmentOutput,
                60,
                14);

        // Display the return option beneath the department information.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "[SPACE] Return";

        // Leave a blank row before the menu divider.
        displayRow++;

        // Display the menu divider.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::STEEL_BLUE
            << "===================================================================="
            << Helper::RESET;

        // Position the selection prompt beneath the menu.
        Helper::MoveCursor(60, displayRow + 1);

        std::cout << "Enter your choice: ";

        // Read the department selection with Spacebar navigation enabled.
        const int choice = Helper::ReadMenuChoice(true);

        // Handle return navigation before validating department selections.
        if (choice == 0)
        {
            // Play dedicated return navigation audio.
            Sound::Play("Sounds/keypress.wav");

            // Clear the right panel before returning to the main menu.
            Helper::ClearRightPanel();

            // Restore the facility status display.
            facility.displayStatus();

            return;
        }

        // Handle invalid menu input.
        if (choice == -1)
        {
            // Play failure audio for invalid input.
            Sound::PlayReject();

            Helper::MoveCursor(60, displayRow + 2);

            std::cout << Helper::SCARLET
                << "Invalid input. Please enter a valid department number."
                << Helper::RESET;

            // Allow the player to read the validation message.
            Helper::MoveCursor(60, displayRow + 4);

            std::cout << "Press Enter to continue...";

            Helper::PauseConsoleWindow(true);

            continue;
        }

        if (choice >= 1 && choice <= 10)
        {
            const int department_type = choice - 1;

            // Validate construction eligibility before selecting personnel.
            DepartmentStartResult result =
                facility.validateDepartmentConstruction(department_type);

            if (result == DepartmentStartResult::Success)
            {
                // Retrieve department construction specifications.
                const std::string departmentName =
                    facility.getDepartmentName(department_type);

                const int constructionCost =
                    facility.getDepartmentCost(department_type);

                const int requiredStaff =
                    facility.getDepartmentRequiredStaff(department_type);

                const int constructionDuration =
                    facility.getDepartmentDuration(department_type);

                // Collect available personnel.
                std::vector<int> availableStaffIDs;

                for (const Staff* staff : facility.getStaffRoster())
                {
                    if (staff == nullptr)
                    {
                        continue;
                    }

                    const int staffID = staff->getStaffId();

                    if (facility.canAssignStaff(staffID))
                    {
                        availableStaffIDs.push_back(staffID);
                    }
                }

                // Configure personnel assignment pagination.
                constexpr int staffPerPage = 10;

                int currentPage = 0;

                std::vector<int> selectedStaffIDs;

                bool assignmentCancelled = false;

                std::string validationMessage;

                // Display the current personnel assignment page.
                auto displayAssignmentPage = [&]()
                    {
                        Helper::ClearRightPanel();

                        facility.displayStatus();

                        displayRow = 12;

                        // Display the construction heading.
                        Helper::MoveCursor(60, displayRow++);

                        std::cout << "=========================="
                            << Helper::STEEL_BLUE
                            << " DEPARTMENT CONSTRUCTION "
                            << Helper::RESET << "====";

                        Helper::MoveCursor(60, displayRow++);

                        std::cout << Helper::STEEL_BLUE
                            << Helper::ITALIC
                            << "Every foundation supports a greater purpose."
                            << Helper::RESET;

                        displayRow++;

                        // Display the selected department.
                        Helper::MoveCursor(60, displayRow++);

                        std::cout << Helper::ICE_BLUE
                            << departmentName
                            << Helper::RESET;

                        // Display construction requirements.
                        Helper::MoveCursor(60, displayRow++);

                        std::cout << "Construction Cost: "
                            << constructionCost
                            << " Credits";

                        Helper::MoveCursor(60, displayRow++);

                        std::cout << "Required Personnel: "
                            << requiredStaff;

                        Helper::MoveCursor(60, displayRow++);

                        std::cout << "Construction Duration: "
                            << constructionDuration
                            << " Days";

                        displayRow++;

                        // Calculate personnel pagination.
                        const Helper::PaginationInfo pagination =
                            Helper::CalculatePagination(
                                static_cast<int>(availableStaffIDs.size()),
                                staffPerPage,
                                currentPage
                            );

                        currentPage = pagination.currentPage;

                        // Display the available personnel heading.
                        Helper::MoveCursor(60, displayRow++);

                        std::cout << Helper::CYAN
                            << "ELIGIBLE PERSONNEL"
                            << Helper::RESET
                            << " | Total: "
                            << availableStaffIDs.size();

                        // Display personnel on the current page.
                        for (int i = pagination.startIndex;
                            i < pagination.endIndex;
                            ++i)
                        {
                            const int staffID = availableStaffIDs[i];

                            const Staff* staff =
                                facility.findStaffById(staffID);

                            if (staff == nullptr)
                            {
                                continue;
                            }

                            // Determine whether this person is already selected.
                            const bool alreadySelected =
                                std::find(
                                    selectedStaffIDs.begin(),
                                    selectedStaffIDs.end(),
                                    staffID
                                ) != selectedStaffIDs.end();

                            Helper::MoveCursor(60, displayRow++);

                            std::cout << "ID: "
                                << staffID
                                << " | Name: "
                                << staff->getStaffName()
                                << " | Skill: "
                                << staff->getSkillLevel()
                                << " | "
                                << (alreadySelected
                                    ? Helper::CYAN
                                    : Helper::EMERALD)
                                << (alreadySelected
                                    ? "Selected"
                                    : "Available")
                                << Helper::RESET;
                        }

                        displayRow++;

                        // Display shared pagination navigation.
                        Helper::DisplayPaginationNavigation(
                            pagination,
                            60,
                            displayRow
                        );

                        // Display personnel assignment progress.
                        Helper::MoveCursor(60, displayRow++);

                        std::cout << Helper::CYAN
                            << "Personnel Selected: "
                            << selectedStaffIDs.size()
                            << " / "
                            << requiredStaff
                            << Helper::RESET;

                        return pagination;
                    };

                // Collect the required personnel selections.
                while (static_cast<int>(selectedStaffIDs.size()) <
                    requiredStaff)
                {
                    const Helper::PaginationInfo pagination =
                        displayAssignmentPage();

                    // Display persistent validation feedback.
                    if (!validationMessage.empty())
                    {
                        Helper::MoveCursor(60, displayRow++);

                        std::cout << Helper::SCARLET
                            << validationMessage
                            << Helper::RESET;
                    }

                    // Request the next personnel selection.
                    Helper::MoveCursor(60, ++displayRow);

                    std::cout << "Enter Personnel ID "
                        << selectedStaffIDs.size() + 1
                        << " of "
                        << requiredStaff
                        << ": ";

                    std::string input;

                    if (!Helper::ReadMenuInput(input, true))
                    {
                        return;
                    }

                    validationMessage.clear();

                    // Process pagination commands.
                    const Helper::PaginationResult navigationResult =
                        Helper::ProcessPaginationInput(
                            input,
                            currentPage,
                            pagination.totalPages
                        );

                    if (navigationResult ==
                        Helper::PaginationResult::PageChanged)
                    {
                        Sound::Play("Sounds/pageturn.wav");

                        continue;
                    }

                    if (navigationResult ==
                        Helper::PaginationResult::BoundaryReached)
                    {
                        Sound::PlayReject();

                        validationMessage =
                            "No additional pages available in that direction.";

                        continue;
                    }

                    // Convert the input into a personnel ID.
                    int selectedID = -1;

                    if (!Helper::TryParseInteger(input, selectedID))
                    {
                        selectedID = -1;
                    }

                    // Allow cancellation without modifying facility state.
                    if (selectedID == 0)
                    {
                        Sound::Play("Sounds/keypress.wav");

                        assignmentCancelled = true;

                        break;
                    }

                    // Verify that the selected person is available.
                    const bool available =
                        std::find(
                            availableStaffIDs.begin(),
                            availableStaffIDs.end(),
                            selectedID
                        ) != availableStaffIDs.end();

                    // Prevent duplicate selections.
                    const bool alreadySelected =
                        std::find(
                            selectedStaffIDs.begin(),
                            selectedStaffIDs.end(),
                            selectedID
                        ) != selectedStaffIDs.end();

                    if (!available || alreadySelected)
                    {
                        Sound::PlayReject();

                        validationMessage =
                            "Invalid or already selected personnel ID.";

                        continue;
                    }

                    // Store the selection without assigning personnel yet.
                    selectedStaffIDs.push_back(selectedID);

                    Sound::PlayAccept();
                }

                // Return to department selection if cancelled.
                if (assignmentCancelled)
                {
                    continue;
                }

                // Refresh the completed personnel selection interface.
                displayAssignmentPage();

                displayRow++;

                // Display final construction confirmation.
                Helper::MoveCursor(60, displayRow++);

                std::cout << Helper::EMERALD
                    << "All required personnel selected."
                    << Helper::RESET;

                Helper::MoveCursor(60, displayRow++);

                std::cout << "[1] Confirm Construction | [SPACE] Cancel";

                Helper::MoveCursor(60, ++displayRow);

                std::cout << "Enter your choice: ";

                const int confirmation =
                    Helper::ReadMenuChoice(true);

                // Cancel construction if authorization is not provided.
                if (confirmation != 1)
                {
                    if (confirmation == 0)
                    {
                        Sound::Play("Sounds/keypress.wav");
                    }
                    else
                    {
                        Sound::PlayReject();
                    }

                    continue;
                }

                // Begin construction using the selected personnel.
                result = facility.startDepartmentConstructionDetailed(
                    department_type,
                    selectedStaffIDs
                );
            }

            if (result == DepartmentStartResult::Success)
            {
                // Play confirmation audio for successful construction.
                Sound::PlayAccept();

                // Clear the department selection interface.
                Helper::ClearRightPanel();

                // Refresh facility statistics after construction begins.
                facility.displayStatus();

                // Create a staff interface referencing the existing facility.
                StaffInterface staffInterface(facility);

                // Display the updated paginated staff roster with
                // persistent construction confirmation.
                staffInterface.displayStaffRoster(
                    "Department construction started successfully!"
                );
            }
            else
            {
                // Play failure audio for an unsuccessful construction attempt.
                Sound::PlayReject();

                // Position the construction failure message.
                Helper::MoveCursor(60, displayRow + 2);

                std::cout << Helper::SCARLET;

                // Display the specific construction failure reason.
                switch (result)
                {
                case DepartmentStartResult::InvalidDepartment:
                    std::cout << "Invalid department selection.";
                    break;

                case DepartmentStartResult::AlreadyBuilt:
                    std::cout << "This department has already been completed.";
                    break;

                case DepartmentStartResult::ProjectAlreadyActive:
                    std::cout << "Department construction is already in progress.";
                    break;

                case DepartmentStartResult::PrerequisitesNotMet:
                    std::cout << "Department prerequisites not met.";
                    break;

                case DepartmentStartResult::InsufficientCredits:
                    std::cout << "Insufficient credits to start construction.";
                    break;

                case DepartmentStartResult::InsufficientStaff:
                    std::cout << "Insufficient available personnel.";
                    break;

                default:
                    std::cout << "Unable to start department construction.";
                    break;
                }

                // Restore the default console color.
                std::cout << Helper::RESET;

                // Allow the player to read the construction failure.
                Helper::MoveCursor(60, displayRow + 4);

                std::cout << "Press Enter to continue...";

                Helper::PauseConsoleWindow(true);
            }
        }
        else
        {
            // Play failure audio for an invalid department selection.
            Sound::PlayReject();

            // Display the invalid selection message in the right panel.
            Helper::MoveCursor(60, displayRow + 2);

            std::cout << Helper::SCARLET
                << "Invalid department selection."
                << Helper::RESET;

            // Allow the player to read the validation message.
            Helper::MoveCursor(60, displayRow + 4);

            std::cout << "Press Enter to continue...";

            Helper::PauseConsoleWindow(true);
        }
    }
}
