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
#include "StaffInterface.h"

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

// ================= Facility Upgrades ========================

// Allow the player to view and initiate facility upgrades.
void FacilityInterface::manageFacilityUpgrades()
{
    const std::string upgradeNames[] =
    {
        "Power Infrastructure",
        "Containment Systems",
        "Facility Expansion",
        "Research Laboratories"
    };

    // Check whether all currently available upgrades are complete.
    bool allUpgradesComplete = true;

    for (int i = 0; i < 4; i++)
    {
        if (facility.getUpgradeLevel(i) < 3)
        {
            allUpgradesComplete = false;
            break;
        }
    }

    // Position the facility upgrades heading in the right-hand panel.
    Helper::MoveCursor(60, 12);

    std::cout << "============================================="
        << Helper::STEEL_BLUE
        << " FACILITY UPGRADES "
        << Helper::RESET << "====\n";

    // Display the Foundation's infrastructure doctrine.
    Helper::MoveCursor(60, 13);

    std::cout << Helper::STEEL_BLUE
        << Helper::ITALIC
        << "Infrastructure is the architecture of survival."
        << Helper::RESET;

    // Display upgrade options and their requirements in the right panel.
    short displayRow = 14;

    for (int i = 0; i < 4; i++)
    {
        Helper::MoveCursor(60, displayRow++);

        std::cout << "[" << i + 1 << "] " << upgradeNames[i]
            << " | Cost: " << facility.getUpgradeCost(i)
            << " Credits";

        Helper::MoveCursor(60, displayRow++);

        std::cout << "   | Staff: "
            << facility.getUpgradeRequiredStaff(i)
            << " | Duration: "
            << facility.getUpgradeDuration(i)
            << " Days";
    }

    // Notify the player when all currently available upgrades are complete.
    if (allUpgradesComplete)
    {
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::EMERALD
            << "All currently available facility upgrades are complete."
            << Helper::RESET;

        Helper::MoveCursor(60, displayRow++);

        std::cout << "Additional upgrades may become available "
            << "following Facility Expansion.";
    }

    // Display the return option beneath the upgrade choices.
    Helper::MoveCursor(60, displayRow++);

    std::cout << "[SPACE] Return";

    // Display the menu divider.
    Helper::MoveCursor(60, displayRow++);
    Helper::MoveCursor(60, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "===================================================================="
        << Helper::RESET;

    // Display current facility upgrade progress beneath the menu.
    facility.displayFacilityUpgrades();

    // Position the upgrade selection prompt beneath the upgrade information.
    Helper::MoveCursor(60, displayRow + 1);

    std::cout << "Select an upgrade: ";
    // Read the upgrade selection with Spacebar navigation enabled.
    const int choice = Helper::ReadMenuChoice(true);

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

    if (choice < 1 || choice > 4)
    {
        // Play failure audio for an invalid upgrade selection.
        Sound::PlayReject();

        // Display the invalid selection message in the right panel.
        Helper::MoveCursor(60, 27);

        std::cout << Helper::SCARLET
            << "Invalid upgrade selection."
            << Helper::RESET;

        return;
    }

    int upgradeType = choice - 1;

    // Store the result of the upgrade attempt.
    UpgradeStartResult upgradeResult =
        facility.startFacilityUpgrade(upgradeType);

    if (upgradeResult == UpgradeStartResult::Success)
    {
        // Play confirmation audio for successful upgrade initiation.
        Sound::PlayAccept();

        // Display the successful upgrade result.
        Helper::MoveCursor(60, 27);

        std::cout << Helper::EMERALD
            << "Facility upgrade project started successfully!"
            << Helper::RESET;
    }
    else
    {
        // Play failure audio for an unsuccessful upgrade attempt.
        Sound::PlayReject();

        // Position the specific failure message in the right panel.
        Helper::MoveCursor(60, 27);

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

    // Refresh facility statistics after the upgrade attempt.
    facility.displayStatus();

    // Refresh current upgrade levels and active projects.
    facility.displayFacilityUpgrades();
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
            int department_type = choice - 1;

            // Attempt construction and retrieve the detailed result.
            const DepartmentStartResult result =
                facility.startDepartmentConstructionDetailed(department_type);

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
