#include "TechInterface.h"
#include "Facility.h"
#include "Helper.h"
#include "Sound.h"
#include "Tech.h"
#include "Engineer.h"
#include "Staff.h"
#include "TechArt.h"
#include <cctype>
#include <sstream>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <string>
#include <iostream>

// ============================================================
// TechInterface.cpp
// Purpose: Implements technology-related player interactions,
//          development assignments, registry presentation,
//          unlocked benefits, and artwork viewing.
// ============================================================

// ===================== Constructor ==========================

// Initialize the technology management interface.
TechInterface::TechInterface(Facility& facility)
    : facility(facility)
{
}

// ================= Technology Management ====================

// Manage the Technology Management interface.
void TechInterface::manageTechnologies(
    const std::function<void()>& restoreMainMenu)
{
    // Play confirmation audio when entering Technology Management.
    Sound::PlayAccept();

    // Keep Technology Management open until the player returns.
    while (true)
    {
        // Clear the previous technology display.
        Helper::ClearRightPanel();

        // Display the Technology Management heading.
        Helper::MoveCursor(60, 0);

        std::cout << "==========================="
            << Helper::STEEL_BLUE
            << " TECHNOLOGY MANAGEMENT "
            << Helper::RESET << "====";

        // Display the Foundation's technology doctrine.
        Helper::MoveCursor(60, 1);

        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "Understanding becomes capability."
            << Helper::RESET;

        // Display the available technology management options.
        Helper::MoveCursor(60, 2);
        std::cout << "[1] Technology Registry";

        Helper::MoveCursor(60, 3);
        std::cout << "[2] Initiate Technology Development";

        Helper::MoveCursor(60, 4);
        std::cout << "[3] Active Development Projects";

        Helper::MoveCursor(60, 5);
        std::cout << "[4] Unlocked Technologies";

        Helper::MoveCursor(60, 6);
        std::cout << "[5] Technology Artwork Viewer";

        Helper::MoveCursor(60, 7);
        std::cout << "[SPACE] Return";

        // Display the menu divider.
        Helper::MoveCursor(60, 9);

        std::cout << Helper::STEEL_BLUE
            << "===================================================================="
            << Helper::RESET;

        // Position the selection prompt.
        Helper::MoveCursor(60, 11);

        std::cout << "Enter your choice: ";

        // Read the selection with Spacebar navigation enabled.
        const int choice = Helper::ReadMenuChoice(true);

        switch (choice)
        {
        case 1:
            Sound::PlayAccept();
            displayTechnologyRegistry();
            break;

        case 2:
            // Verify that the Engineering Workshop is completed.
            if (!facility.isDepartmentBuilt(2))
            {
                Sound::PlayReject();

                Helper::MoveCursor(60, 13);

                std::cout << Helper::SCARLET
                    << "ACCESS DENIED"
                    << Helper::RESET;

                Helper::MoveCursor(60, 14);

                std::cout << "The Engineering Workshop must be completed "
                    << "before technology development can begin.";

                Helper::MoveCursor(60, 16);
                std::cout << "Press Enter to continue...";

                Helper::PauseConsoleWindow(true);
                break;
            }

            Sound::PlayAccept();
            initiateTechnologyDevelopment();
            break;

        case 3:
            Sound::PlayAccept();
            displayActiveDevelopmentProjects();
            break;

        case 4:
            Sound::PlayAccept();
            displayUnlockedTechnologies();
            break;

        case 5:
            Sound::PlayAccept();

            // Open the technology artwork viewer.
            displayTechnologyArtwork(restoreMainMenu);

            break;

        case 0:
            // Play dedicated return navigation audio.
            Sound::Play("Sounds/keypress.wav");

            // Restore the facility status display.
            Helper::ClearRightPanel();
            facility.displayStatus();

            return;

        default:
            // Play failure audio for invalid menu input.
            Sound::PlayReject();

            Helper::MoveCursor(60, 12);

            std::cout << Helper::SCARLET
                << "Invalid selection. Please try again."
                << Helper::RESET;

            Helper::MoveCursor(60, 14);
            std::cout << "Press Enter to continue...";

            Helper::PauseConsoleWindow(true);
            break;
        }
    }
}

// ================= Technology Registry ======================

// Display the paginated technology registry.
void TechInterface::displayTechnologyRegistry()
{
    constexpr int technologiesPerPage = 10;

    // Track pagination and contextual feedback.
    int currentPage = 0;
    std::string navigationMessage;

    // Keep the registry open until the player returns.
    while (true)
    {
        // Retrieve the facility's technology registry.
        const std::vector<Tech>& technologies =
            facility.getTechnologies();

        const int totalTechnologies =
            static_cast<int>(technologies.size());

        // Calculate standardized pagination.
        const Helper::PaginationInfo pagination =
            Helper::CalculatePagination(
                totalTechnologies,
                technologiesPerPage,
                currentPage
            );

        // Keep the current page within valid boundaries.
        currentPage = pagination.currentPage;

        // Clear the previous display and restore facility status.
        Helper::ClearRightPanel();

        facility.displayStatus();

        short displayRow = 12;

        // Display the technology registry heading.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "============================="
            << Helper::STEEL_BLUE
            << " TECHNOLOGY REGISTRY "
            << Helper::RESET
            << "====";

        // Display the Foundation's technology doctrine.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "Understanding becomes capability."
            << Helper::RESET;

        displayRow++;

        // Count technologies by development status.
        int unlockedCount = 0;
        int activeCount = 0;

        for (const Tech& tech : technologies)
        {
            if (tech.getIsUnlocked())
            {
                unlockedCount++;
            }
            else if (tech.getIsUnderDevelopment())
            {
                activeCount++;
            }
        }

        const int availableCount =
            totalTechnologies - unlockedCount - activeCount;

        // Display the technology registry totals.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "Registered Technologies: "
            << totalTechnologies;

        Helper::MoveCursor(60, displayRow++);

        std::cout << "Unlocked: "
            << Helper::EMERALD
            << unlockedCount
            << Helper::RESET
            << " | Under Development: "
            << Helper::CYAN
            << activeCount
            << Helper::RESET
            << " | Available: "
            << Helper::AMBER
            << availableCount
            << Helper::RESET;

        displayRow++;

        // Handle an empty technology registry.
        if (technologies.empty())
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout << "No registered technologies available.";
        }

        // Display technologies on the current page.
        for (int index = pagination.startIndex;
            index < pagination.endIndex;
            index++)
        {
            const Tech& tech = technologies[index];

            Helper::MoveCursor(60, displayRow++);

            // Display the formatted technology designation.
            std::cout << Helper::ICE_BLUE
                << "AT"
                << std::right
                << std::setfill('0')
                << std::setw(3)
                << tech.getTechID()
                << std::setfill(' ')
                << Helper::RESET
                << " | "
                << tech.getTechName();

            // Display information relevant to the current state.
            if (tech.getIsUnlocked())
            {
                std::cout << " | "
                    << Helper::EMERALD
                    << "UNLOCKED"
                    << Helper::RESET;
            }
            else if (tech.getIsUnderDevelopment())
            {
                std::cout << " | "
                    << Helper::CYAN
                    << "UNDER DEVELOPMENT"
                    << Helper::RESET
                    << " | "
                    << tech.getDevelopmentProgress()
                    << "/"
                    << tech.getDevelopmentRequired()
                    << " DP";
            }
            else
            {
                std::cout << " | "
                    << Helper::AMBER
                    << "LOCKED"
                    << Helper::RESET
                    << " | Cost: "
                    << tech.getResearchCost()
                    << " RP"
                    << " | Required: "
                    << tech.getDevelopmentRequired()
                    << " DP";
            }
        }

        displayRow++;

        // Display standardized pagination navigation.
        Helper::DisplayPaginationNavigation(
            pagination,
            60,
            displayRow
        );

        // Display contextual navigation feedback.
        if (!navigationMessage.empty())
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout << Helper::SCARLET
                << navigationMessage
                << Helper::RESET;
        }

        // Display the navigation prompt.
        Helper::MoveCursor(60, ++displayRow);

        std::cout << "Select an option: ";

        std::string input;

        if (!Helper::ReadMenuInput(input, true))
        {
            return;
        }

        // Reset previous navigation feedback.
        navigationMessage.clear();

        // Return to Technology Management.
        if (input == "0")
        {
            Sound::Play("Sounds/keypress.wav");

            Helper::ClearRightPanel();

            return;
        }

        // Process standardized pagination commands.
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

            navigationMessage =
                "No additional pages available in that direction.";

            continue;
        }

        // Reject invalid navigation commands.
        Sound::PlayReject();

        navigationMessage = "Invalid navigation selection.";
    }
}

// ================= Technology Development ===================

// Initiate technology development and assign available Engineers.
void TechInterface::initiateTechnologyDevelopment()
{
    // Configure available technology pagination.
    constexpr int technologiesPerPage = 10;
    int currentPage = 0;

    // Track navigation boundary feedback.
    bool invalidNavigation = false;

    while (true)
    {
        Helper::ClearRightPanel();
        facility.displayStatus();

        short displayRow = 12;

        // Display the technology development heading.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "=========================="
            << Helper::STEEL_BLUE
            << " TECHNOLOGY DEVELOPMENT "
            << Helper::RESET << "====";

        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "Understanding becomes capability."
            << Helper::RESET;

        displayRow++;

        // Collect technologies eligible for development.
        std::vector<const Tech*> availableTechnologies;

        for (const Tech& tech : facility.getTechnologies())
        {
            if (!tech.getIsUnlocked() &&
                !tech.getIsUnderDevelopment())
            {
                availableTechnologies.push_back(&tech);
            }
        }

        // Calculate the current page boundaries.
        const Helper::PaginationInfo pagination =
            Helper::CalculatePagination(
                static_cast<int>(availableTechnologies.size()),
                technologiesPerPage,
                currentPage
            );

        // Synchronize the current page.
        currentPage = pagination.currentPage;

        // Display available technologies on the current page.
        for (int i = pagination.startIndex;
            i < pagination.endIndex;
            ++i)
        {
            const Tech& tech = *availableTechnologies[i];

            Helper::MoveCursor(60, displayRow++);

            std::cout << "[" << tech.getTechID() << "] "
                << Helper::ICE_BLUE
                << "AT"
                << std::right
                << std::setfill('0')
                << std::setw(3)
                << tech.getTechID()
                << std::setfill(' ')
                << Helper::RESET
                << " | "
                << tech.getTechName()
                << " | Cost: "
                << tech.getResearchCost()
                << " RP | Required: "
                << tech.getDevelopmentRequired()
                << " DP";
        }

        // Handle the absence of available technologies.
        if (availableTechnologies.empty())
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout << "No technologies available for development.";

            Helper::MoveCursor(60, ++displayRow);

            std::cout << "Press Enter to continue...";

            Helper::PauseConsoleWindow(true);

            return;
        }

        // Leave space before the pagination controls.
        displayRow++;

        // Display shared pagination navigation.
        Helper::DisplayPaginationNavigation(
            pagination,
            60,
            displayRow
        );

        // Display navigation boundary feedback.
        if (invalidNavigation)
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout << Helper::SCARLET
                << "No additional pages available in that direction."
                << Helper::RESET;
        }

        Helper::MoveCursor(60, ++displayRow);
        std::cout << Helper::STEEL_BLUE
            << "===================================================================="
            << Helper::RESET;

        Helper::MoveCursor(60, ++displayRow);
        std::cout << "Enter Technology ID: ";

        // Read technology selections and navigation commands.
        std::string input;

        if (!Helper::ReadMenuInput(input, true))
        {
            return;
        }

        // Reset previous navigation feedback.
        invalidNavigation = false;

        // Process shared pagination commands.
        const Helper::PaginationResult navigationResult =
            Helper::ProcessPaginationInput(
                input,
                currentPage,
                pagination.totalPages
            );

        // Handle successful page navigation.
        if (navigationResult ==
            Helper::PaginationResult::PageChanged)
        {
            Sound::Play("Sounds/pageturn.wav");

            continue;
        }

        // Reject navigation beyond available page boundaries.
        if (navigationResult ==
            Helper::PaginationResult::BoundaryReached)
        {
            Sound::PlayReject();

            invalidNavigation = true;

            continue;
        }

        // Convert the remaining input into a technology ID.
        int choice = -1;

        if (!Helper::TryParseInteger(input, choice))
        {
            choice = -1;
        }

        // Return to Technology Management.
        if (choice == 0)
        {
            Sound::Play("Sounds/keypress.wav");
            return;
        }

        // Retrieve the selected technology.
        const Tech* tech = facility.findTechById(choice);

        // Validate the selected technology.
        if (tech == nullptr ||
            tech->getIsUnlocked() ||
            tech->getIsUnderDevelopment())
        {
            Sound::PlayReject();

            Helper::MoveCursor(60, ++displayRow);

            std::cout << Helper::SCARLET
                << "Invalid or unavailable technology."
                << Helper::RESET;

            Helper::MoveCursor(60, ++displayRow);
            std::cout << "Press Enter to continue...";

            Helper::PauseConsoleWindow(true);
            continue;
        }

        // Verify sufficient research points.
        if (facility.getResearchPoints() < tech->getResearchCost())
        {
            Sound::PlayReject();

            Helper::MoveCursor(60, ++displayRow);

            std::cout << Helper::SCARLET
                << "Insufficient research points."
                << Helper::RESET;

            Helper::MoveCursor(60, ++displayRow);
            std::cout << "Press Enter to continue...";

            Helper::PauseConsoleWindow(true);
            continue;
        }

        Sound::PlayAccept();

        // Store eligible Engineer IDs.
        std::vector<int> availableEngineerIDs;

        for (const Staff* staff : facility.getStaffRoster())
        {
            const Engineer* engineer =
                dynamic_cast<const Engineer*>(staff);

            if (engineer != nullptr &&
                facility.canAssignStaff(engineer->getStaffId()))
            {
                availableEngineerIDs.push_back(
                    engineer->getStaffId()
                );
            }
        }

        // Verify that at least one Engineer is available.
        if (availableEngineerIDs.empty())
        {
            Sound::PlayReject();

            Helper::MoveCursor(60, ++displayRow);

            std::cout << Helper::SCARLET
                << "No available Engineers."
                << Helper::RESET;

            Helper::MoveCursor(60, ++displayRow);
            std::cout << "Press Enter to continue...";

            Helper::PauseConsoleWindow(true);
            continue;
        }

        // Render the technology assignment heading.
        auto displayAssignmentHeader = [&]()
            {
                Helper::ClearRightPanel();
                facility.displayStatus();

        displayRow = 12;

        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::STEEL_BLUE
            << "TECHNOLOGY DEVELOPMENT ASSIGNMENT"
            << Helper::RESET;

        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::ICE_BLUE
            << "AT"
            << std::setfill('0')
            << std::setw(3)
            << tech->getTechID()
            << std::setfill(' ')
            << Helper::RESET
            << " | "
            << tech->getTechName();

        Helper::MoveCursor(60, displayRow++);

        std::cout << "Research Cost: "
            << tech->getResearchCost()
            << " RP";

        Helper::MoveCursor(60, displayRow++);

        std::cout << "Development Required: "
            << tech->getDevelopmentRequired()
            << " DP";

        // Display the technology's passive operational benefit.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::EMERALD
            << "Passive Benefit: ";

        switch (tech->getEffectType())
        {
        case TechEffect::POWER_GENERATION:
            std::cout << "+" << tech->getEffectAmount()
                << " Daily Power";
            break;

        case TechEffect::FACILITY_STABILITY:
            std::cout << "+" << tech->getEffectAmount()
                << "% Daily Facility Stability";
            break;

        case TechEffect::CONTAINMENT_ENHANCEMENT:
            std::cout << "-" << tech->getEffectAmount()
                << "% Daily Anomaly Decay";
            break;

        case TechEffect::RESEARCH_GENERATION:
            std::cout << "+" << tech->getEffectAmount()
                << " Daily Research Points";
            break;

        case TechEffect::FUNDING_ENHANCEMENT:
            std::cout << "+" << tech->getEffectAmount()
                << " Daily Credits";
            break;
        }

        std::cout << Helper::RESET;

        displayRow++;
            };
        // Configure Engineer assignment pagination.
        constexpr int engineersPerPage = 10;
        int engineerPage = 0;

        // Store the requested and selected personnel.
        int engineerCount = 0;
        std::vector<int> selectedEngineerIDs;

        bool assignmentCancelled = false;
        std::string validationMessage;

        // Render the paginated Engineer assignment interface.
        auto displayEngineerPage = [&]()
            {
                displayAssignmentHeader();

                // Calculate the current Engineer page boundaries.
                const Helper::PaginationInfo pagination =
                    Helper::CalculatePagination(
                        static_cast<int>(availableEngineerIDs.size()),
                        engineersPerPage,
                        engineerPage
                    );

                engineerPage = pagination.currentPage;

                // Display the personnel heading.
                Helper::MoveCursor(60, displayRow++);

                std::cout << Helper::CYAN
                    << "AVAILABLE ENGINEERS"
                    << Helper::RESET
                    << " | Total: "
                    << availableEngineerIDs.size();

                // Display Engineers on the current page.
                for (int i = pagination.startIndex;
                    i < pagination.endIndex;
                    ++i)
                {
                    const int staffID = availableEngineerIDs[i];

                    const Staff* staff =
                        facility.findStaffById(staffID);

                    if (staff == nullptr)
                    {
                        continue;
                    }

                    // Determine whether this Engineer is already selected.
                    const bool alreadySelected =
                        std::find(
                            selectedEngineerIDs.begin(),
                            selectedEngineerIDs.end(),
                            staffID
                        ) != selectedEngineerIDs.end();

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

                // Display shared pagination navigation.
                displayRow++;

                Helper::DisplayPaginationNavigation(
                    pagination,
                    60,
                    displayRow
                );

                // Display the current assignment progress.
                if (engineerCount > 0)
                {
                    Helper::MoveCursor(60, displayRow++);

                    std::cout << Helper::CYAN
                        << "Engineers Selected: "
                        << selectedEngineerIDs.size()
                        << " / "
                        << engineerCount
                        << Helper::RESET;
                }

                return pagination;
            };

        // Request the assignment count and personnel selections.
        while (engineerCount == 0 ||
            static_cast<int>(selectedEngineerIDs.size())
            < engineerCount)
        {
            // Refresh the assignment interface.
            const Helper::PaginationInfo pagination =
                displayEngineerPage();

            // Display previous validation feedback.
            if (!validationMessage.empty())
            {
                Helper::MoveCursor(60, displayRow++);

                std::cout << Helper::SCARLET
                    << validationMessage
                    << Helper::RESET;
            }

            Helper::MoveCursor(60, ++displayRow);

            // Request the assignment count or next Engineer ID.
            if (engineerCount == 0)
            {
                std::cout << "Enter number of Engineers to assign: ";
            }
            else
            {
                std::cout << "Enter Engineer ID "
                    << selectedEngineerIDs.size() + 1
                    << " of "
                    << engineerCount
                    << ": ";
            }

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
                    engineerPage,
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

            // Convert the remaining input into a numeric selection.
            int selection = -1;

            if (!Helper::TryParseInteger(input, selection))
            {
                selection = -1;
            }

            // Allow cancellation before committing assignments.
            if (selection == 0)
            {
                Sound::Play("Sounds/keypress.wav");

                assignmentCancelled = true;
                break;
            }

            // Validate the requested number of Engineers.
            if (engineerCount == 0)
            {
                if (selection < 1 ||
                    selection >
                    static_cast<int>(availableEngineerIDs.size()))
                {
                    Sound::PlayReject();

                    validationMessage =
                        "Invalid number of Engineers.";

                    continue;
                }

                engineerCount = selection;

                Sound::PlayAccept();

                continue;
            }

            // Verify that the selected Engineer is available.
            const bool available =
                std::find(
                    availableEngineerIDs.begin(),
                    availableEngineerIDs.end(),
                    selection
                ) != availableEngineerIDs.end();

            // Prevent duplicate personnel selections.
            const bool alreadySelected =
                std::find(
                    selectedEngineerIDs.begin(),
                    selectedEngineerIDs.end(),
                    selection
                ) != selectedEngineerIDs.end();

            if (!available || alreadySelected)
            {
                Sound::PlayReject();

                validationMessage =
                    "Invalid or already selected Engineer.";

                continue;
            }

            // Preserve the selected Engineer across page changes.
            selectedEngineerIDs.push_back(selection);

            Sound::PlayAccept();
        }

        // Return to technology selection if assignment was cancelled.
        if (assignmentCancelled)
        {
            continue;
        }

        // Refresh the interface with the final personnel selections.
        displayEngineerPage();

        // Calculate the combined daily development contribution.
        int dailyDevelopment = 0;

        // Determine the Advanced Development Division bonus.
        const int developmentBonus =
            facility.isDepartmentBuilt(8) ? 3 : 0;

        for (int staffID : selectedEngineerIDs)
        {
            const Engineer* engineer =
                dynamic_cast<const Engineer*>(
                    facility.findStaffById(staffID)
                    );

            if (engineer != nullptr)
            {
                dailyDevelopment +=
                    engineer->getSkillLevel() + developmentBonus;
            }
        }

        // Display the estimated development duration.
        Helper::MoveCursor(60, ++displayRow);

        std::cout << "Daily Development: "
            << dailyDevelopment
            << " DP";

        if (dailyDevelopment > 0)
        {
            const int estimatedDays =
                (tech->getDevelopmentRequired() - 1)
                / dailyDevelopment + 1;

            Helper::MoveCursor(60, ++displayRow);

            std::cout << "Estimated Completion: "
                << estimatedDays
                << " days";
        }

        // Request final authorization.
        Helper::MoveCursor(60, ++displayRow);

        std::cout << "[1] Confirm Development"
            << " | [SPACE] Cancel";

        Helper::MoveCursor(60, ++displayRow);
        std::cout << "Enter your choice: ";

        const int confirmation =
            Helper::ReadMenuChoice(true);

        if (confirmation != 1)
        {
            if (confirmation == 0)
            {
                Sound::Play("Sounds/keypress.wav");
            }
            else
            {
                Sound::PlayReject();

                Helper::MoveCursor(60, ++displayRow);
                std::cout << Helper::SCARLET
                    << "Invalid confirmation. Development cancelled."
                    << Helper::RESET;

                Helper::MoveCursor(60, ++displayRow);
                std::cout << "Press Enter to continue...";

                Helper::PauseConsoleWindow(true);
            }

            continue;
        }

        // Attempt to initiate technology development.
        const TechStartResult result =
            facility.startTechDevelopment(
                tech->getTechID(),
                selectedEngineerIDs
            );

        // Display the development initiation result.
        Helper::MoveCursor(60, ++displayRow);

        if (result == TechStartResult::Success)
        {
            Sound::PlayAccept();

            std::cout << Helper::EMERALD
                << "Technology development started successfully!"
                << Helper::RESET;
        }
        else
        {
            Sound::PlayReject();

            std::cout << Helper::SCARLET;

            switch (result)
            {
            case TechStartResult::InvalidTechnology:
                std::cout << "Invalid technology selection.";
                break;

            case TechStartResult::AlreadyUnlocked:
                std::cout << "Technology is already unlocked.";
                break;

            case TechStartResult::DevelopmentAlreadyActive:
                std::cout << "Development is already in progress.";
                break;

            case TechStartResult::PrerequisitesNotMet:
                std::cout << "Technology prerequisites not met.";
                break;

            case TechStartResult::InsufficientResearch:
                std::cout << "Insufficient research points.";
                break;

            case TechStartResult::InsufficientEngineers:
                std::cout << "Insufficient available Engineers.";
                break;

            case TechStartResult::InvalidEngineer:
                std::cout << "Invalid Engineer selection.";
                break;

            case TechStartResult::AssignmentFailed:
                std::cout << "Engineer assignment failed.";
                break;

            default:
                std::cout << "Unable to initiate development.";
                break;
            }

            std::cout << Helper::RESET;
        }

        Helper::MoveCursor(60, ++displayRow);
        std::cout << "Press Enter to continue...";

        Helper::PauseConsoleWindow(true);

        if (result == TechStartResult::Success)
        {
            return;
        }
    }
}

// ================= Active Development Projects =============

// Display active technology development projects.
void TechInterface::displayActiveDevelopmentProjects()
{
    // Configure active development project pagination.
    constexpr int projectsPerPage = 3;
    int currentPage = 0;

    bool invalidNavigation = false;

    while (true)
    {
        // Clear the previous display and restore facility status.
        Helper::ClearRightPanel();

        facility.displayStatus();

        short displayRow = 12;

        // Display the active development projects heading.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "=========================="
            << Helper::STEEL_BLUE
            << " ACTIVE DEVELOPMENT PROJECTS "
            << Helper::RESET << "====";

        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "Understanding becomes capability."
            << Helper::RESET;

        displayRow++;

        // Collect active technology development projects.
        std::vector<const Tech*> activeProjects;

        for (const Tech& tech : facility.getTechnologies())
        {
            if (tech.getIsUnderDevelopment())
            {
                activeProjects.push_back(&tech);
            }
        }

        // Display the total number of active projects.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::CYAN
            << "Active Projects: "
            << activeProjects.size()
            << Helper::RESET;

        displayRow++;

        // Calculate the current page boundaries.
        const Helper::PaginationInfo pagination =
            Helper::CalculatePagination(
                static_cast<int>(activeProjects.size()),
                projectsPerPage,
                currentPage
            );

        currentPage = pagination.currentPage;

        // Display active projects on the current page.
        for (int i = pagination.startIndex;
            i < pagination.endIndex;
            ++i)
        {
            const Tech& tech = *activeProjects[i];

            // Display the technology designation and name.
            Helper::MoveCursor(60, displayRow++);

            std::cout << Helper::ICE_BLUE
                << "AT"
                << std::right
                << std::setfill('0')
                << std::setw(3)
                << tech.getTechID()
                << std::setfill(' ')
                << Helper::RESET
                << " | "
                << tech.getTechName()
                << " | "
                << Helper::CYAN
                << "UNDER DEVELOPMENT"
                << Helper::RESET;

            // Retrieve the current development progress.
            const int progress =
                tech.getDevelopmentProgress();

            const int required =
                tech.getDevelopmentRequired();

            const int remaining = required - progress;

            const int completionPercentage =
                (progress * 100) / required;

            // Display development progress.
            Helper::MoveCursor(60, displayRow++);

            std::cout << "Development Progress: "
                << progress
                << "/"
                << required
                << " DP ("
                << completionPercentage
                << "%)";

            // Retrieve assigned Engineer IDs.
            const std::vector<int> assignedStaffIDs =
                facility.getTechAssignedStaffIDs(
                    tech.getTechID()
                );

            // Calculate combined daily development.
            int dailyDevelopment = 0;

            // Determine the Advanced Development Division bonus.
            const int developmentBonus =
                facility.isDepartmentBuilt(8) ? 3 : 0;

            for (int staffID : assignedStaffIDs)
            {
                const Engineer* engineer =
                    dynamic_cast<const Engineer*>(
                        facility.findStaffById(staffID)
                        );

                if (engineer != nullptr)
                {
                    dailyDevelopment +=
                        engineer->getSkillLevel() + developmentBonus;
                }
            }

            // Display daily development contribution.
            Helper::MoveCursor(60, displayRow++);

            std::cout << "Daily Development: "
                << Helper::EMERALD
                << "+"
                << dailyDevelopment
                << " DP"
                << Helper::RESET;

            // Display estimated development duration.
            Helper::MoveCursor(60, displayRow++);

            std::cout << "Estimated Days Remaining: ";

            if (dailyDevelopment > 0 && remaining > 0)
            {
                const int estimatedDays =
                    (remaining - 1) / dailyDevelopment + 1;

                std::cout << estimatedDays;
            }
            else if (remaining <= 0)
            {
                std::cout << "0";
            }
            else
            {
                std::cout << Helper::SCARLET
                    << "Unavailable"
                    << Helper::RESET;
            }

            // Display assigned Engineers.
            Helper::MoveCursor(60, displayRow++);

            std::cout << Helper::CYAN
                << "Assigned Engineers: "
                << assignedStaffIDs.size()
                << Helper::RESET;

            for (int staffID : assignedStaffIDs)
            {
                const Staff* staff =
                    facility.findStaffById(staffID);

                if (staff == nullptr)
                {
                    continue;
                }

                Helper::MoveCursor(60, displayRow++);

                std::cout << "  ID: "
                    << staff->getStaffId()
                    << " | Name: "
                    << staff->getStaffName()
                    << " | Skill: "
                    << staff->getSkillLevel();
            }

            // Separate individual development projects.
            displayRow++;
        }

        // Handle the absence of active projects.
        if (activeProjects.empty())
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout
                << "No active technology development projects.";
        }

        // Display shared pagination navigation.
        displayRow++;

        Helper::DisplayPaginationNavigation(
            pagination,
            60,
            displayRow
        );

        // Display invalid navigation feedback.
        if (invalidNavigation)
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout << Helper::SCARLET
                << "Invalid or unavailable navigation option."
                << Helper::RESET;
        }

        // Display the standard navigation divider.
        Helper::MoveCursor(60, ++displayRow);

        std::cout << Helper::STEEL_BLUE
            << "===================================================================="
            << Helper::RESET;

        // Request a navigation command.
        Helper::MoveCursor(60, ++displayRow);

        std::cout << "Enter your choice: ";

        std::string input;

        if (!Helper::ReadMenuInput(input, true))
        {
            return;
        }

        // Return to Technology Management.
        if (input == "0")
        {
            Sound::Play("Sounds/keypress.wav");
            return;
        }

        // Process shared pagination navigation.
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

            invalidNavigation = false;

            continue;
        }

        // Reject invalid or unavailable navigation.
        Sound::PlayReject();

        invalidNavigation = true;
    }
}

// ================= Unlocked Technologies ====================

// Display unlocked technologies and their operational benefits.
void TechInterface::displayUnlockedTechnologies()
{
    // Configure unlocked technology pagination.
    constexpr int technologiesPerPage = 10;
    int currentPage = 0;

    bool invalidNavigation = false;

    while (true)
    {
    // Clear the previous display and restore facility status.
    Helper::ClearRightPanel();

    facility.displayStatus();

    short displayRow = 12;

    // Display the unlocked technologies heading.
    Helper::MoveCursor(60, displayRow++);

    std::cout << "=============================="
        << Helper::STEEL_BLUE
        << " UNLOCKED TECHNOLOGIES "
        << Helper::RESET << "====";

    Helper::MoveCursor(60, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << Helper::ITALIC
        << "Understanding becomes capability."
        << Helper::RESET;

    displayRow++;

    // Collect all unlocked technologies.
    std::vector<const Tech*> unlockedTechnologies;

    for (const Tech& tech : facility.getTechnologies())
    {
        if (tech.getIsUnlocked())
        {
            unlockedTechnologies.push_back(&tech);
        }
    }

    // Record the total number of unlocked technologies.
    const int unlockedCount =
        static_cast<int>(unlockedTechnologies.size());

    // Calculate the current page boundaries.
    const Helper::PaginationInfo pagination =
        Helper::CalculatePagination(
            unlockedCount,
            technologiesPerPage,
            currentPage
        );

    // Synchronize the current page.
    currentPage = pagination.currentPage;

    // Display unlocked technologies on the current page.
    for (int i = pagination.startIndex;
        i < pagination.endIndex;
        ++i)
    {
        const Tech& tech = *unlockedTechnologies[i];

        // Display the technology designation and name.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::ICE_BLUE
            << "AT"
            << std::right
            << std::setfill('0')
            << std::setw(3)
            << tech.getTechID()
            << std::setfill(' ')
            << Helper::RESET
            << " | "
            << tech.getTechName()
            << " | "
            << Helper::EMERALD
            << "UNLOCKED"
            << Helper::RESET;

        // Display the technology's passive benefit.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "  Passive Benefit: "
            << Helper::EMERALD;

        switch (tech.getEffectType())
        {
        case TechEffect::POWER_GENERATION:
            std::cout << "+"
                << tech.getEffectAmount()
                << " Daily Power";
            break;

        case TechEffect::FACILITY_STABILITY:
            std::cout << "+"
                << tech.getEffectAmount()
                << "% Daily Facility Stability";
            break;

        case TechEffect::CONTAINMENT_ENHANCEMENT:
            std::cout << "-"
                << tech.getEffectAmount()
                << "% Daily Anomaly Stability Decay";
            break;

        case TechEffect::RESEARCH_GENERATION:
            std::cout << "+"
                << tech.getEffectAmount()
                << " Daily Research Points";
            break;

        case TechEffect::FUNDING_ENHANCEMENT:
            std::cout << "+"
                << tech.getEffectAmount()
                << " Daily Credits";
            break;
        }

        std::cout << Helper::RESET;

        displayRow++;
    }

    // Handle the absence of unlocked technologies.
    if (unlockedCount == 0)
    {
        Helper::MoveCursor(60, displayRow++);

        std::cout << "No technologies have been unlocked.";
    }
    else
    {
        // Display cumulative technology benefits.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::CYAN
            << "CUMULATIVE TECHNOLOGY BENEFITS"
            << Helper::RESET;

        Helper::MoveCursor(60, displayRow++);

        std::cout << "Unlocked Technologies: "
            << unlockedCount;

        // Retrieve cumulative passive effect values.
        const int powerBonus =
            facility.getTechEffectBonus(
                TechEffect::POWER_GENERATION);

        const int stabilityBonus =
            facility.getTechEffectBonus(
                TechEffect::FACILITY_STABILITY);

        const int containmentBonus =
            facility.getTechEffectBonus(
                TechEffect::CONTAINMENT_ENHANCEMENT);

        const int researchBonus =
            facility.getTechEffectBonus(
                TechEffect::RESEARCH_GENERATION);

        const int fundingBonus =
            facility.getTechEffectBonus(
                TechEffect::FUNDING_ENHANCEMENT);

        // Display cumulative power generation.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "Daily Power Generation: "
            << Helper::EMERALD
            << "+" << powerBonus
            << Helper::RESET;

        // Display cumulative facility stability restoration.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "Daily Facility Stability: "
            << Helper::EMERALD
            << "+" << stabilityBonus << "%"
            << Helper::RESET;

        // Display cumulative anomaly decay reduction.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "Daily Anomaly Decay Reduction: "
            << Helper::EMERALD
            << containmentBonus << "%"
            << Helper::RESET;

        // Display cumulative research generation.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "Daily Research Generation: "
            << Helper::EMERALD
            << "+" << researchBonus << " RP"
            << Helper::RESET;

        // Display cumulative funding enhancement.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "Daily Funding Enhancement: "
            << Helper::EMERALD
            << "+" << fundingBonus << " Credits"
            << Helper::RESET;

        displayRow++;

        // Explain when passive benefits become operational.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::ITALIC
            << "Passive benefits begin on the operational day "
            << "following development completion."
            << Helper::RESET;
    }

    // Display shared pagination navigation.
    displayRow++;

    Helper::DisplayPaginationNavigation(
        pagination,
        60,
        displayRow
    );

    // Display invalid navigation feedback.
    if (invalidNavigation)
    {
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::SCARLET
            << "Invalid or unavailable navigation option."
            << Helper::RESET;
    }

    // Display the standard navigation divider.
    Helper::MoveCursor(60, ++displayRow);

    std::cout << Helper::STEEL_BLUE
        << "===================================================================="
        << Helper::RESET;

    // Request a navigation command.
    Helper::MoveCursor(60, ++displayRow);

    std::cout << "Enter your choice: ";

    std::string input;

    if (!Helper::ReadMenuInput(input, true))
    {
        return;
    }

    // Return to Technology Management.
    if (input == "0")
    {
        Sound::Play("Sounds/keypress.wav");
        return;
    }

    // Process shared pagination navigation.
    const Helper::PaginationResult navigationResult =
        Helper::ProcessPaginationInput(
            input,
            currentPage,
            pagination.totalPages
        );

    // Handle successful page navigation.
    if (navigationResult ==
        Helper::PaginationResult::PageChanged)
    {
        Sound::Play("Sounds/pageturn.wav");

        invalidNavigation = false;

        continue;
    }

    // Reject invalid or unavailable navigation.
    Sound::PlayReject();

    invalidNavigation = true;
    }
}

// ================= Technology Artwork =======================

// Display artwork for registered technologies.
void TechInterface::displayTechnologyArtwork(
    const std::function<void()>& restoreMainMenu)
{
    // Configure technology artwork pagination.
    constexpr int technologiesPerPage = 10;
    int currentPage = 0;

    // Track attempts to navigate beyond available pages.
    bool invalidNavigation = false;
    
    // Store validation feedback between display refreshes.
    bool invalidSelection = false;

    while (true)
    {
        // Clear the previous display and restore facility status.
        Helper::ClearRightPanel();

        facility.displayStatus();

        short displayRow = 12;

        // Display the technology artwork heading.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "============================="
            << Helper::STEEL_BLUE
            << " TECHNOLOGY ARTWORK VIEWER "
            << Helper::RESET << "====";

        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "Understanding becomes capability."
            << Helper::RESET;

        displayRow++;

        // Retrieve the registered technologies.
        const std::vector<Tech>& technologies =
            facility.getTechnologies();

        // Calculate the current page boundaries.
        const Helper::PaginationInfo pagination =
            Helper::CalculatePagination(
                static_cast<int>(technologies.size()),
                technologiesPerPage,
                currentPage
            );

        // Synchronize the current page with validated boundaries.
        currentPage = pagination.currentPage;

        // Display technology artwork entries on the current page.
        for (int i = pagination.startIndex;
            i < pagination.endIndex;
            ++i)
        {
            const Tech& tech = technologies[i];
            Helper::MoveCursor(60, displayRow++);

            std::cout << "[" << tech.getTechID() << "] "
                << Helper::ICE_BLUE
                << "AT"
                << std::right
                << std::setfill('0')
                << std::setw(3)
                << tech.getTechID()
                << std::setfill(' ')
                << Helper::RESET
                << " | "
                << tech.getTechName();

            // Display the current technology status.
            if (tech.getIsUnlocked())
            {
                std::cout << " | "
                    << Helper::EMERALD
                    << "UNLOCKED"
                    << Helper::RESET;
            }
            else if (tech.getIsUnderDevelopment())
            {
                std::cout << " | "
                    << Helper::CYAN
                    << "UNDER DEVELOPMENT"
                    << Helper::RESET;
            }
            else
            {
                std::cout << " | "
                    << Helper::AMBER
                    << "LOCKED"
                    << Helper::RESET;
            }
        }

        // Handle an empty technology registry.
        if (technologies.empty())
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout << "No registered technologies available.";
        }

        // Leave space before the pagination controls.
        displayRow++;

        // Display shared pagination navigation.
        Helper::DisplayPaginationNavigation(
            pagination,
            60,
            displayRow
        );

        // Display navigation boundary feedback.
        if (invalidNavigation)
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout << Helper::SCARLET
                << "No additional pages available in that direction."
                << Helper::RESET;
        }

        // Display the standard navigation divider.
        Helper::MoveCursor(60, ++displayRow);

        std::cout << Helper::STEEL_BLUE
            << "===================================================================="
            << Helper::RESET;

        // Display previous validation feedback.
        if (invalidSelection)
        {
            Helper::MoveCursor(60, ++displayRow);

            std::cout << Helper::SCARLET
                << "Technology not found in registered catalog."
                << Helper::RESET;
        }

        // Request a technology designation.
        Helper::MoveCursor(60, ++displayRow);

        std::cout << "Enter Technology ID: ";

        std::string selectedID;

        if (!Helper::ReadMenuInput(selectedID, true))
        {
            return;
        }

        // Handle return navigation.
        if (selectedID == "0")
        {
            Sound::Play("Sounds/keypress.wav");
            return;
        }

        // Reset previous navigation feedback.
        invalidNavigation = false;

        // Process shared pagination commands.
        const Helper::PaginationResult navigationResult =
            Helper::ProcessPaginationInput(
                selectedID,
                currentPage,
                pagination.totalPages
            );

        // Handle successful page navigation.
        if (navigationResult ==
            Helper::PaginationResult::PageChanged)
        {
            Sound::Play("Sounds/pageturn.wav");

            invalidSelection = false;

            continue;
        }

        // Reject navigation beyond available page boundaries.
        if (navigationResult ==
            Helper::PaginationResult::BoundaryReached)
        {
            Sound::PlayReject();

            invalidNavigation = true;
            invalidSelection = false;

            continue;
        }

        // Normalize the selected designation to uppercase.
        for (char& character : selectedID)
        {
            character = static_cast<char>(
                std::toupper(
                    static_cast<unsigned char>(character)
                )
                );
        }

        // Locate the selected registered technology.
        const Tech* selectedTech = nullptr;

        std::string formattedID;

        for (const Tech& tech : technologies)
        {
            // Generate the formatted technology designation.
            std::ostringstream designation;

            designation << "AT"
                << std::setfill('0')
                << std::setw(3)
                << tech.getTechID();

            const std::string currentID =
                designation.str();

            // Accept numeric and formatted technology IDs.
            if (selectedID == currentID ||
                selectedID == currentID.substr(2) ||
                selectedID == std::to_string(tech.getTechID()))
            {
                selectedTech = &tech;

                formattedID = currentID;

                break;
            }
        }

        // Reject unregistered technology selections.
        if (selectedTech == nullptr)
        {
            Sound::PlayReject();

            invalidSelection = true;

            continue;
        }

        invalidSelection = false;

        // Stop background music for the artwork presentation.
        Sound::StopMusic();

        // Play dedicated artwork opening audio.
        Sound::Play("Sounds/developedtech.wav");

        // Clear the entire console for the artwork presentation.
        Helper::ClearConsoleWindow();

        // Position the cursor at the beginning of the console.
        Helper::MoveCursor(0, 0);

        // Display the technology artwork directly.
        TechArt::displayTech(formattedID);

        // Restore default console formatting.
        std::cout << Helper::RESET;

        // Display the return prompt beneath the artwork.
        std::cout << "\n\nPress "
            << Helper::SCARLET
            << Helper::BLINK
            << "ENTER"
            << Helper::RESET
            << " to return to the technology viewer...";

        // Wait for player acknowledgement.
        Helper::PauseConsoleWindow(true);

        // Play dedicated return navigation audio.
        Sound::Play("Sounds/keypress.wav");

        // Restore the background music for the current facility day.
        Sound::PlayDailyMusic(facility.getCurrentDay());

        // Restore the main facility interface.
        restoreMainMenu();
    }
}