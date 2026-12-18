
#include "Anomaly.h"
#include "AnomalyDiscovery.h"
#include "DiscoveryTypes.h"
#include "Facility.h"
#include "FieldOps.h"
#include "Helper.h"
#include "Mission.h"
#include "MissionSpecialist.h"
#include "Sound.h"
#include "Staff.h"
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// ============================================================
// FieldOps.cpp
// Purpose: Implements mission selection, personnel assignment,
//          mission progression, and completed mission rewards.
// ============================================================

// ===================== Constructor ==========================

// Initialize Field Operations with the existing Facility
// and centralized anomaly discovery service.
FieldOperations::FieldOperations(
    Facility& facility_reference,
    AnomalyDiscovery& anomaly_discovery
)
    : facility(facility_reference),
    anomalyDiscovery(anomaly_discovery)
{
}

// ================= Mission Database Access ===================

// Provide access to the mission database.
MissionDatabase& FieldOperations::getMissionDatabase()
{
    return missionDatabase;
}

// Provide read-only access to the mission database.
const MissionDatabase& FieldOperations::getMissionDatabase() const
{
    return missionDatabase;
}

// ================= Field Operations Interface ===============

// Manage the Field Operations interface.
void FieldOperations::manageFieldOperations()
{
    // Verify that the Operations Center has been completed.
    if (!facility.isDepartmentBuilt(0))
    {
        // Play failure audio for restricted Field Operations access.
        Sound::PlayReject();

        // Display the access restriction in the right-hand panel.
        Helper::ClearRightPanel();
        Helper::MoveCursor(60, 0);

        std::cout << Helper::SCARLET
            << "ACCESS DENIED"
            << Helper::RESET;

        Helper::MoveCursor(60, 2);

        std::cout << "The Operations Center must be completed "
            << "to access Field Operations.";

        return;
    }

    // Play confirmation audio after Field Operations access is authorized.
    Sound::PlayAccept();

    // Keep Field Operations open until the player returns.
    while (true)
    {
        // Clear the previous Field Operations display.
        Helper::ClearRightPanel();

        // Display the Field Operations heading.
        Helper::MoveCursor(60, 0);

        std::cout << "==================================="
            << Helper::STEEL_BLUE
            << " FIELD OPERATIONS "
            << Helper::RESET << "====";

        // Display the Foundation's Field Operations doctrine.
        Helper::MoveCursor(60, 1);

        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "Beyond the perimeter, certainty ends."
            << Helper::RESET;

        // Display the available Field Operations options.
        Helper::MoveCursor(60, 2);
        std::cout << "[1] Standard Mission Board";

        Helper::MoveCursor(60, 3);

        // Display Intelligence Mission access status.
        if (facility.isDepartmentBuilt(7))
        {
            std::cout << Helper::CYAN
                << "[2] Intelligence Mission Board"
                << Helper::RESET;
        }
        else
        {
            std::cout << Helper::SCARLET
                << "[2] Intelligence Mission Board [LOCKED]"
                << Helper::RESET;
        }

        Helper::MoveCursor(60, 4);
        std::cout << "[3] Active Missions";

        Helper::MoveCursor(60, 5);
        std::cout << "[SPACE] Return";

        // Display the menu divider.
        Helper::MoveCursor(60, 7);

        std::cout << Helper::STEEL_BLUE
            << "===================================================================="
            << Helper::RESET;

        // Position the selection prompt.
        Helper::MoveCursor(60, 9);

        std::cout << "Enter your choice: ";

        // Read the selection with Spacebar navigation enabled.
        const int choice = Helper::ReadMenuChoice(true);

        switch (choice)
        {
        case 1:
            // Open the Standard Mission Board.
            Sound::PlayAccept();

            displayMissionBoard(MissionType::Standard);
            break;

        case 2:
            // Play confirmation audio only when access is authorized.
            if (facility.isDepartmentBuilt(7))
            {
                Sound::PlayAccept();
            }

            // Open the Intelligence Mission Board.
            // Authorization is enforced within displayMissionBoard().
            displayMissionBoard(MissionType::Intelligence);
            break;

        case 3:
            // Play confirmation audio for viewing active missions.
            Sound::PlayAccept();

            // Display active missions from both classifications.
            displayActiveMissions();
            break;

        case 0:
            // Play dedicated return navigation audio.
            Sound::Play("Sounds/keypress.wav");

            // Clear the right panel before returning.
            Helper::ClearRightPanel();

            // Restore the facility status display.
            facility.displayStatus();

            return;

        default:
            // Play failure audio for invalid menu input.
            Sound::PlayReject();

            // Display invalid input feedback.
            Helper::MoveCursor(60, 10);

            std::cout << Helper::SCARLET
                << "Invalid selection. Please try again."
                << Helper::RESET;

            Helper::MoveCursor(60, 12);
            std::cout << "Press Enter to continue...";

            Helper::PauseConsoleWindow(true);
            break;
        }
    }
}

// ================= Mission Board ============================

// Display the paginated Mission Board for the requested classification.
void FieldOperations::displayMissionBoard(MissionType mission_type)
{
    // Restrict Intelligence Missions until the Intelligence Division
    // has been completed.
    if (mission_type == MissionType::Intelligence &&
        !facility.isDepartmentBuilt(7))
    {
        Sound::PlayReject();

        Helper::ClearRightPanel();
        Helper::MoveCursor(60, 0);

        std::cout << Helper::SCARLET
            << "ACCESS DENIED"
            << Helper::RESET;

        Helper::MoveCursor(60, 2);

        std::cout << "The Intelligence Division must be completed "
            << "to access Intelligence Missions.";

        Helper::MoveCursor(60, 4);

        std::cout << "Press Enter to continue...";

        Helper::PauseConsoleWindow(true);

        return;
    }

    constexpr int missionsPerPage = 5;

    // Track pagination and contextual feedback.
    int currentPage = 0;
    std::string navigationMessage;

    // Continue displaying pages until the player returns.
    while (true)
    {
        // Clear the previous display.
        Helper::ClearRightPanel();

        // Collect available missions matching the requested classification.
        std::vector<const Mission*> availableMissions;

        for (const Mission& mission : missionDatabase.getMissions())
        {
            // Exclude missions belonging to another classification.
            if (mission.getMissionType() != mission_type)
            {
                continue;
            }

            // Exclude active and completed missions.
            if (mission.getIsActive() || mission.getIsCompleted())
            {
                continue;
            }

            availableMissions.push_back(&mission);
        }

        // Calculate standardized pagination.
        const Helper::PaginationInfo pagination =
            Helper::CalculatePagination(
                static_cast<int>(availableMissions.size()),
                missionsPerPage,
                currentPage
            );

        // Keep the current page within valid boundaries.
        currentPage = pagination.currentPage;

        short displayRow = 0;

        // Display the heading for the requested mission classification.
        Helper::MoveCursor(60, displayRow++);

        if (mission_type == MissionType::Intelligence)
        {
            std::cout << "====================================="
                << Helper::CYAN
                << " INTELLIGENCE MISSION BOARD "
                << Helper::RESET
                << "====";
        }
        else
        {
            std::cout << "========================================="
                << Helper::STEEL_BLUE
                << " STANDARD MISSION BOARD "
                << Helper::RESET
                << "====";
        }

        // Display the Foundation's field operations doctrine.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "Beyond the perimeter, certainty ends."
            << Helper::RESET;

        displayRow++;

        // Handle an empty Mission Board.
        if (availableMissions.empty())
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout << "No missions currently available.";
        }

        // Display the missions for the current page.
        for (int i = pagination.startIndex;
            i < pagination.endIndex;
            i++)
        {
            const Mission& mission = *availableMissions[i];

            // Display mission ID and name.
            Helper::MoveCursor(60, displayRow++);

            std::cout << "Mission "
                << mission.getMissionID()
                << ": "
                << mission.getMissionName();

            // Display mission location.
            Helper::MoveCursor(60, displayRow++);

            std::cout << "Location: "
                << mission.getMissionLocation();

            // Display staffing and mission requirements.
            Helper::MoveCursor(60, displayRow++);

            std::cout << "Staff: "
                << mission.getRequiredStaff()
                << " | Difficulty: "
                << mission.getDifficulty()
                << "/5 | Duration: "
                << mission.getDuration()
                << " days";

            // Display mission rewards.
            Helper::MoveCursor(60, displayRow++);

            std::cout << "Rewards: "
                << mission.getCreditReward()
                << " credits | "
                << mission.getResearchReward()
                << " research";

            // Display the mission description with automatic word wrapping.
            std::istringstream descriptionStream(
                mission.getMissionDescription());

            std::string word;
            std::string descriptionLine = "Description: ";

            constexpr std::size_t maxDescriptionWidth = 110;

            // Read the description one word at a time.
            while (descriptionStream >> word)
            {
                // Determine whether a space is needed.
                const std::size_t separator =
                    descriptionLine.back() == ' ' ? 0 : 1;

                // Check whether the next word exceeds the available width.
                if (descriptionLine.size() + separator + word.size()
            > maxDescriptionWidth)
                {
                    Helper::MoveCursor(60, displayRow++);

                    std::cout << descriptionLine;

                    // Indent the continuation line.
                    descriptionLine = "             " + word;
                }
                else
                {
                    if (separator > 0)
                    {
                        descriptionLine += ' ';
                    }

                    descriptionLine += word;
                }
            }

            // Display the final description line.
            Helper::MoveCursor(60, displayRow++);

            std::cout << descriptionLine;

            // Leave a blank row between missions.
            displayRow++;
        }

        // Display standardized pagination navigation.
        Helper::DisplayPaginationNavigation(
            pagination,
            60,
            displayRow
        );

        // Display mission selection when missions are available.
        if (!availableMissions.empty())
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout << "[1] Select a Mission";
        }

        // Display contextual navigation feedback.
        if (!navigationMessage.empty())
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout << Helper::SCARLET
                << navigationMessage
                << Helper::RESET;
        }

        // Display the selection prompt.
        Helper::MoveCursor(60, ++displayRow);

        std::cout << "Select an option: ";

        std::string input;

        if (!Helper::ReadMenuInput(input, true))
        {
            return;
        }

        // Reset previous navigation feedback.
        navigationMessage.clear();

        // Return to Field Operations.
        if (input == "0")
        {
            Sound::Play("Sounds/keypress.wav");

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

        // Open the mission selection interface for the current classification.
        if (input == "1" && !availableMissions.empty())
        {
            Sound::PlayAccept();

            selectMission(mission_type);

            continue;
        }

        // Reject invalid menu selections.
        Sound::PlayReject();

        navigationMessage = "Invalid selection.";
    }
}

// ================= Active Missions ==========================

// Display all currently active missions using pagination.
void FieldOperations::displayActiveMissions() const
{
    constexpr int missionsPerPage = 5;

    // Track pagination and contextual feedback.
    int currentPage = 0;
    std::string navigationMessage;

    // Continue displaying pages until the player returns.
    while (true)
    {
        // Clear the previous right-panel display.
        Helper::ClearRightPanel();

        // Collect active missions from both classifications.
        std::vector<const Mission*> activeMissions;

        for (const Mission& mission : missionDatabase.getMissions())
        {
            if (mission.getIsActive())
            {
                activeMissions.push_back(&mission);
            }
        }

        // Calculate standardized pagination.
        const Helper::PaginationInfo pagination =
            Helper::CalculatePagination(
                static_cast<int>(activeMissions.size()),
                missionsPerPage,
                currentPage
            );

        // Keep the current page within valid boundaries.
        currentPage = pagination.currentPage;

        short displayRow = 0;

        // Display the Active Missions heading.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "=============================================="
            << Helper::STEEL_BLUE
            << " ACTIVE MISSIONS "
            << Helper::RESET
            << "====";

        // Display the Foundation's field operations doctrine.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "Beyond the perimeter, certainty ends."
            << Helper::RESET;

        displayRow++;

        // Display the total number of active missions.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::CYAN
            << "ACTIVE MISSIONS"
            << Helper::RESET
            << " | Total: "
            << activeMissions.size();

        displayRow++;

        // Handle an empty active mission registry.
        if (activeMissions.empty())
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout << "There are currently no active missions.";

            displayRow++;
        }

        // Display active missions for the current page.
        for (int i = pagination.startIndex;
            i < pagination.endIndex;
            i++)
        {
            const Mission& mission = *activeMissions[i];

            // Display mission ID and classification.
            Helper::MoveCursor(60, displayRow++);

            std::cout << "Mission ID: "
                << mission.getMissionID()
                << " | ";

            if (mission.getMissionType() ==
                MissionType::Intelligence)
            {
                std::cout << Helper::CYAN
                    << "INTELLIGENCE"
                    << Helper::RESET;
            }
            else
            {
                std::cout << Helper::STEEL_BLUE
                    << "STANDARD"
                    << Helper::RESET;
            }

            // Display the mission name.
            Helper::MoveCursor(60, displayRow++);

            std::cout << "Mission: "
                << mission.getMissionName();

            // Display the mission location.
            Helper::MoveCursor(60, displayRow++);

            std::cout << "Location: "
                << mission.getMissionLocation();

            // Display mission progression and assigned personnel.
            Helper::MoveCursor(60, displayRow++);

            std::cout << "Days Remaining: "
                << mission.getDaysRemaining()
                << " | Assigned Staff: "
                << facility.getMissionAssignedStaffCount(
                    mission.getMissionID());

            // Display the mission separator.
            Helper::MoveCursor(60, displayRow++);

            std::cout
                << "---------------------------------------------------";

            // Leave spacing between active missions.
            displayRow++;
        }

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

        // Display the selection prompt.
        Helper::MoveCursor(60, ++displayRow);

        std::cout << "Select an option: ";

        std::string input;

        if (!Helper::ReadMenuInput(input, true))
        {
            return;
        }

        // Reset previous navigation feedback.
        navigationMessage.clear();

        // Return to Field Operations.
        if (input == "0")
        {
            Sound::Play("Sounds/keypress.wav");

            return;
        }

        // Process standardized pagination commands.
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

        // Reject navigation beyond available pages.
        if (navigationResult ==
            Helper::PaginationResult::BoundaryReached)
        {
            Sound::PlayReject();

            navigationMessage =
                "No additional pages available in that direction.";

            continue;
        }

        // Reject unsupported navigation commands.
        Sound::PlayReject();

        navigationMessage = "Invalid selection.";
    }
}

// ================= Mission Selection ========================

// Manage mission selection and deployment for the requested classification.
void FieldOperations::selectMission(MissionType mission_type)
{
    // Verify authorization before allowing Intelligence Mission selection.
    if (mission_type == MissionType::Intelligence &&
        !facility.isDepartmentBuilt(7))
    {
        Sound::PlayReject();

        Helper::MoveCursor(
            60,
            Helper::GetCursorPosition().Y + 1
        );

        std::cout << Helper::SCARLET
            << "Intelligence Division authorization required."
            << Helper::RESET;

        Helper::MoveCursor(
            60,
            Helper::GetCursorPosition().Y + 2
        );

        std::cout << "Press Enter to continue...";

        Helper::PauseConsoleWindow(true);

        return;
    }

    // Preserve the Mission Board while displaying the selection prompt.
    COORD currentPosition = Helper::GetCursorPosition();

    // Position the mission ID prompt beneath the existing menu prompt.
    Helper::MoveCursor(60, currentPosition.Y + 1);

    std::cout << "Enter Mission ID to inspect (or SPACE to return): ";

    // Read the mission ID with Spacebar navigation enabled.
    const int missionID = Helper::ReadMenuChoice(true);

    // Return to the Mission Board before validating the mission ID.
    if (missionID == 0)
    {
        Sound::Play("Sounds/keypress.wav");

        return;
    }

    Mission* mission = missionDatabase.getMissionByID(missionID);

    // Verify that the requested mission exists.
    if (mission == nullptr)
    {
        // Play failure audio for an invalid mission ID.
        Sound::PlayReject();

        short resultRow = Helper::GetCursorPosition().Y + 1;

        Helper::MoveCursor(60, resultRow);

        std::cout << Helper::SCARLET
            << "Invalid mission ID."
            << Helper::RESET;

        return;
    }

    // Verify that the mission belongs to the current Mission Board.
    if (mission->getMissionType() != mission_type)
    {
        // Play failure audio for a classification mismatch.
        Sound::PlayReject();

        short resultRow = Helper::GetCursorPosition().Y + 1;

        Helper::MoveCursor(60, resultRow);

        std::cout << Helper::SCARLET
            << "This mission is not available on the current Mission Board."
            << Helper::RESET;

        return;
    }

    // Verify that the selected mission remains available.
    if (mission->getIsActive() || mission->getIsCompleted())
    {
        // Play failure audio for an unavailable mission.
        Sound::PlayReject();

        short resultRow = Helper::GetCursorPosition().Y + 1;

        Helper::MoveCursor(60, resultRow);

        std::cout << Helper::SCARLET
            << "This mission is no longer available."
            << Helper::RESET;

        return;
    }

    // Play confirmation audio for a valid mission selection.
    Sound::PlayAccept();

    // Clear the Mission Board before displaying deployment details.
    Helper::ClearRightPanel();

    // Display the selected mission heading.
    Helper::MoveCursor(60, 0);

    std::cout << "=================================================="
        << Helper::STEEL_BLUE
        << " MISSION SELECTED "
        << Helper::RESET << "====";

    // Display the selected mission details in the right-hand panel.
    short displayRow = 2;

    Helper::MoveCursor(60, displayRow++);
    std::cout << "Mission: " << mission->getMissionName();

    Helper::MoveCursor(60, displayRow++);
    std::cout << "Location: " << mission->getMissionLocation();

    Helper::MoveCursor(60, displayRow++);
    std::cout << "Duration: " << mission->getDuration() << " days";

    Helper::MoveCursor(60, displayRow++);
    std::cout << "Staff Required: " << mission->getRequiredStaff();

    Helper::MoveCursor(60, displayRow++);
    std::cout << "Difficulty: " << mission->getDifficulty() << "/5";

    Helper::MoveCursor(60, displayRow++);
    std::cout << "Credit Reward: " << mission->getCreditReward();

    Helper::MoveCursor(60, displayRow++);
    std::cout << "Research Reward: " << mission->getResearchReward();

    // Track the position of the deployment menu.
    short deploymentRow = displayRow + 1;

    // Display the deployment menu heading.
    Helper::MoveCursor(60, deploymentRow++);

    std::cout << "=============================================="
        << Helper::STEEL_BLUE
        << " MISSION DEPLOYMENT "
        << Helper::RESET << "====";

    // Display the available deployment options.
    Helper::MoveCursor(60, deploymentRow++);

    std::cout << "[1] Launch Mission";

    Helper::MoveCursor(60, deploymentRow++);

    std::cout << "[SPACE] Return";

    // Display the menu divider.
    Helper::MoveCursor(60, deploymentRow++);

    std::cout << Helper::STEEL_BLUE
        << "===================================================================="
        << Helper::RESET;

    // Position the selection prompt.
    Helper::MoveCursor(60, deploymentRow + 1);

    std::cout << "Enter your choice: ";

    // Read the deployment selection with Spacebar navigation enabled.
    const int choice = Helper::ReadMenuChoice(true);

    switch (choice)
    {
    case 1:
        // Play confirmation audio for opening staff assignment.
        Sound::PlayAccept();

        // Assign the required staff members to the mission.
        assignMissionStaff(mission);

        // Check whether the assignment was cancelled or abandoned.
        if (!facility.hasMissionAssignment(mission->getMissionID()))
        {
            short resultRow = Helper::GetCursorPosition().Y + 1;

            Helper::MoveCursor(60, resultRow++);
            std::cout << "Mission deployment cancelled.";

            break;
        }

        // Verify that all required staff members were assigned.
        if (!hasRequiredMissionStaff(mission))
        {
            short resultRow = Helper::GetCursorPosition().Y + 1;

            Helper::MoveCursor(60, resultRow++);
            std::cout << "Mission deployment cancelled.";

            Helper::MoveCursor(60, resultRow++);
            std::cout << "Insufficient staff assigned.";

            break;
        }

        // Attempt to deploy the mission.
        if (mission->startMission())
        {
            // Play confirmation audio for successful deployment.
            Sound::PlayAccept();

            short resultRow = Helper::GetCursorPosition().Y + 1;

            Helper::MoveCursor(60, resultRow++);
            std::cout << Helper::EMERALD
                << "Mission successfully deployed!"
                << Helper::RESET;

            Helper::MoveCursor(60, resultRow++);
            std::cout << "Mission: "
                << mission->getMissionName();

            Helper::MoveCursor(60, resultRow++);
            std::cout << "Duration: "
                << mission->getDuration() << " days";
        }
        else
        {
            // Release assigned personnel when mission initiation fails.
            facility.unregisterMissionAssignment(mission->getMissionID());

            // Play failure audio for unsuccessful deployment.
            Sound::PlayReject();

            short resultRow = Helper::GetCursorPosition().Y + 1;

            Helper::MoveCursor(60, resultRow++);
            std::cout << Helper::SCARLET
                << "Mission deployment failed."
                << Helper::RESET;
        }

        break;

    case 0:
        // Play dedicated return navigation audio.
        Sound::Play("Sounds/keypress.wav");

        // Return to the Mission Board without deploying the mission.
        return;

    default:
    {
        // Play failure audio for an invalid deployment selection.
        Sound::PlayReject();

        short resultRow = Helper::GetCursorPosition().Y + 1;

        Helper::MoveCursor(60, resultRow++);
        std::cout << Helper::SCARLET
            << "Invalid choice. Returning to Mission Board."
            << Helper::RESET;

        break;
    }
    }
}

// ================= Available Mission Staff ==================

// Display staff members available for mission assignment.
void FieldOperations::displayAvailableMissionStaff() const
{
    // Track the current output row in the right-hand panel.
    short displayRow = Helper::GetCursorPosition().Y;

    // Display the available mission staff heading.
    Helper::MoveCursor(60, displayRow++);
    std::cout << "========================================"
        << Helper::STEEL_BLUE
        << " AVAILABLE MISSION STAFF "
        << Helper::RESET << "====";

    bool availableStaffFound = false;

    // Display each available staff member on a single line.
    for (const Staff* staff : facility.getStaffRoster())
    {
        if (staff == nullptr ||
            !facility.canAssignStaff(staff->getStaffId()))
        {
            continue;
        }

        availableStaffFound = true;

        // Identify Mission Specialists through their derived type.
        const MissionSpecialist* specialist =
            dynamic_cast<const MissionSpecialist*>(staff);

        Helper::MoveCursor(60, displayRow++);

        // Highlight personnel trained for field operations.
        if (specialist != nullptr)
        {
            std::cout << Helper::AMBER;
        }

        // Display shared personnel information.
        std::cout << "ID: " << staff->getStaffId()
            << " | Name: " << staff->getStaffName()
            << " | Skill: " << staff->getSkillLevel()
            << " | Condition: " << staff->getStaffCondition();

        // Display additional Mission Specialist information.
        if (specialist != nullptr)
        {
            std::cout << " | Mission Proficiency: "
                << specialist->getMissionProficiency()
                << "%"
                << Helper::RESET;
        }
    }

    // Display a message if no staff are available.
    if (!availableStaffFound)
    {
        Helper::MoveCursor(60, displayRow++);
        std::cout << "No staff members are currently available.";
    }
}

// ================= Mission Staff Assignment =================

// Coordinate personnel assignment for the selected mission.
void FieldOperations::assignMissionStaff(Mission* mission)
{
    if (mission == nullptr)
    {
        Sound::PlayReject();
        return;
    }

    const int missionID = mission->getMissionID();
    const int requiredStaff = mission->getRequiredStaff();

    constexpr int staffPerPage = 10;

    int currentPage = 0;
    short displayRow = 12;

    std::vector<int> availableStaffIDs;
    std::vector<int> selectedStaffIDs;

    std::string validationMessage;

    // Collect personnel currently eligible for deployment.
    for (const Staff* staff : facility.getStaffRoster())
    {
        if (staff != nullptr &&
            facility.canAssignStaff(staff->getStaffId()))
        {
            availableStaffIDs.push_back(staff->getStaffId());
        }
    }

    // Verify that sufficient personnel are available.
    if (static_cast<int>(availableStaffIDs.size()) < requiredStaff)
    {
        Sound::PlayReject();

        Helper::ClearRightPanel();
        facility.displayStatus();

        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::SCARLET
            << "Insufficient available personnel."
            << Helper::RESET;

        return;
    }

    // Display the assignment interface and current personnel page.
    auto displayAssignmentPage = [&](bool showNavigation)
        {
            Helper::ClearRightPanel();

            facility.displayStatus();

            displayRow = 12;

            Helper::MoveCursor(60, displayRow++);

            std::cout << "======================================="
                << Helper::STEEL_BLUE
                << " MISSION STAFF ASSIGNMENT "
                << Helper::RESET << "====";

            Helper::MoveCursor(60, displayRow++);

            std::cout << Helper::STEEL_BLUE
                << Helper::ITALIC
                << "Beyond the perimeter, certainty ends."
                << Helper::RESET;

            displayRow++;

            // Display the selected mission information.
            Helper::MoveCursor(60, displayRow++);

            std::cout << Helper::ICE_BLUE
                << mission->getMissionName()
                << Helper::RESET;

            Helper::MoveCursor(60, displayRow++);
            std::cout << "Location: "
                << mission->getMissionLocation();

            Helper::MoveCursor(60, displayRow++);
            std::cout << "Mission Duration: "
                << mission->getDuration() << " Days";

            Helper::MoveCursor(60, displayRow++);
            std::cout << "Mission Difficulty: "
                << mission->getDifficulty() << "/5";

            Helper::MoveCursor(60, displayRow++);
            std::cout << "Required Personnel: "
                << requiredStaff;

            displayRow++;

            // Calculate the current personnel page.
            const Helper::PaginationInfo pagination =
                Helper::CalculatePagination(
                    static_cast<int>(availableStaffIDs.size()),
                    staffPerPage,
                    currentPage
                );

            currentPage = pagination.currentPage;

            Helper::MoveCursor(60, displayRow++);

            std::cout << Helper::CYAN
                << "AVAILABLE MISSION PERSONNEL"
                << Helper::RESET
                << " | Total: "
                << availableStaffIDs.size();

            // Display personnel on the current page.
            for (int i = pagination.startIndex;
                i < pagination.endIndex;
                i++)
            {
                const int staffID = availableStaffIDs[i];

                const Staff* staff =
                    facility.findStaffById(staffID);

                if (staff == nullptr)
                {
                    continue;
                }

                // Determine whether this staff member is selected.
                const bool alreadySelected =
                    std::find(
                        selectedStaffIDs.begin(),
                        selectedStaffIDs.end(),
                        staffID
                    ) != selectedStaffIDs.end();

                // Identify personnel trained for field operations.
                const MissionSpecialist* specialist =
                    dynamic_cast<const MissionSpecialist*>(staff);

                Helper::MoveCursor(60, displayRow++);

                // Highlight Mission Specialists.
                if (specialist != nullptr)
                {
                    std::cout << Helper::AMBER;
                }

                std::cout << "ID: " << staffID
                    << " | Name: " << staff->getStaffName()
                    << " | Skill: " << staff->getSkillLevel()
                    << " | Condition: "
                    << staff->getStaffCondition() << "%";

                // Preserve Mission Specialist proficiency information.
                if (specialist != nullptr)
                {
                    std::cout << " | Mission Proficiency: "
                        << specialist->getMissionProficiency()
                        << "%";
                }

                std::cout << Helper::RESET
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

            // Hide pagination controls during final confirmation.
            if (showNavigation)
            {
                Helper::DisplayPaginationNavigation(
                    pagination,
                    60,
                    displayRow
                );
            }

            // Display the live personnel selection counter.
            Helper::MoveCursor(60, displayRow++);

            std::cout << Helper::CYAN
                << "Personnel Selected: "
                << selectedStaffIDs.size()
                << " / "
                << requiredStaff
                << Helper::RESET;

            return pagination;
        };

    // Select personnel until the mission requirements are met.
    while (static_cast<int>(selectedStaffIDs.size()) < requiredStaff)
    {
        const Helper::PaginationInfo pagination =
            displayAssignmentPage(true);

        // Display validation feedback.
        if (!validationMessage.empty())
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout << Helper::SCARLET
                << validationMessage
                << Helper::RESET;
        }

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

        // Process pagination before validating personnel IDs.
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

        int staffID = -1;

        // Validate numeric personnel input.
        if (!Helper::TryParseInteger(input, staffID))
        {
            Sound::PlayReject();

            validationMessage =
                "Invalid input. Please enter a valid Personnel ID.";

            continue;
        }

        // Cancel without modifying facility assignments.
        if (staffID == 0)
        {
            Sound::Play("Sounds/keypress.wav");
            return;
        }

        // Verify that the selected staff member is available.
        const bool available =
            std::find(
                availableStaffIDs.begin(),
                availableStaffIDs.end(),
                staffID
            ) != availableStaffIDs.end();

        // Prevent duplicate personnel selections.
        const bool alreadySelected =
            std::find(
                selectedStaffIDs.begin(),
                selectedStaffIDs.end(),
                staffID
            ) != selectedStaffIDs.end();

        if (!available || alreadySelected)
        {
            Sound::PlayReject();

            validationMessage =
                "Invalid or already selected personnel.";

            continue;
        }

        // Store the selection without assigning personnel yet.
        selectedStaffIDs.push_back(staffID);

        Sound::PlayAccept();
    }

    // Display the completed selection without pagination controls.
    displayAssignmentPage(false);

    Helper::MoveCursor(60, ++displayRow);

    std::cout << Helper::EMERALD
        << "All required personnel selected."
        << Helper::RESET;

    Helper::MoveCursor(60, displayRow++);

    std::cout << "[1] Confirm Deployment | [SPACE] Cancel";

    Helper::MoveCursor(60, ++displayRow);

    std::cout << "Enter your choice: ";

    const int confirmation = Helper::ReadMenuChoice(true);

    // Cancel deployment without modifying personnel assignments.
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

        return;
    }

    // Register the confirmed mission assignment.
    if (!facility.registerMissionAssignment(missionID))
    {
        Sound::PlayReject();

        Helper::MoveCursor(60, ++displayRow);

        std::cout << Helper::SCARLET
            << "Unable to register mission assignment."
            << Helper::RESET;

        return;
    }

    // Commit the selected personnel to the mission.
    for (int staffID : selectedStaffIDs)
    {
        if (!facility.assignStaffToMission(missionID, staffID))
        {
            // Roll back any assignments made during this attempt.
            abandonMissionAssignment(missionID);

            Sound::PlayReject();

            Helper::MoveCursor(
                60,
                Helper::GetCursorPosition().Y + 2
            );

            std::cout << Helper::SCARLET
                << "Unable to assign the selected personnel."
                << Helper::RESET;

            return;
        }
    }
}

// ================= Abandon Mission Assignment ===============

// Abandon the mission assignment and release assigned staff.
void FieldOperations::abandonMissionAssignment(int missionID)
{
    // Position assignment results beneath the current prompt.
    short resultRow = Helper::GetCursorPosition().Y + 1;

    // Verify that a mission assignment exists.
    if (!facility.hasMissionAssignment(missionID))
    {
        // Play failure audio when no assignment exists.
        Sound::PlayReject();

        Helper::MoveCursor(60, resultRow);

        std::cout << Helper::SCARLET
            << "No mission assignment exists to abandon."
            << Helper::RESET;

        return;
    }

    // Attempt to release the assigned staff.
    if (!facility.unregisterMissionAssignment(missionID))
    {
        // Play failure audio for unsuccessful abandonment.
        Sound::PlayReject();

        Helper::MoveCursor(60, resultRow);

        std::cout << Helper::SCARLET
            << "Unable to abandon mission assignment."
            << Helper::RESET;

        return;
    }

    // Play confirmation audio for successful abandonment.
    Sound::PlayAccept();

    // Confirm that the mission assignment was abandoned.
    Helper::MoveCursor(60, resultRow++);

    std::cout << Helper::YELLOW
        << "Mission assignment abandoned."
        << Helper::RESET;

    // Confirm that assigned personnel have been released.
    Helper::MoveCursor(60, resultRow++);

    std::cout << "All assigned staff have been released.";
}

// ================= Mission Staffing Validation =============

// Verify that the mission has sufficient assigned personnel.
bool FieldOperations::hasRequiredMissionStaff(const Mission* mission) const
{
    if (mission == nullptr)
    {
        return false;
    }

    return facility.getMissionAssignedStaffCount(mission->getMissionID())
        >= mission->getRequiredStaff();
}



// ================= Mission Progression ======================

// Advance all currently active missions.
void FieldOperations::processMissionProgress()
{
    // Track the current output row in the right-hand panel.
    short displayRow = 1;

    for (Mission& mission : missionDatabase.getMissions())
    {
        if (!mission.getIsActive())
        {
            continue;
        }

        mission.advanceMission();

        // Display the mission's progress.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "Mission Progress: "
            << mission.getMissionName()
            << " | Days Remaining: "
            << mission.getDaysRemaining();

        // Display a completion message when the mission finishes.
        if (mission.getIsCompleted())
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout << "Mission completed: "
                << mission.getMissionName();
        }

        // Leave spacing before the next mission.
        displayRow++;
    }
}

// Evaluate mission discovery and acquire an eligible anomaly.
const Anomaly* FieldOperations::processMissionDiscovery(
    const Mission& mission
) const
{
    // Verify that the completed mission qualifies for discovery.
    if (!anomalyDiscovery.isMissionDiscoveryEligible(mission))
    {
        return nullptr;
    }

    // Execute the independent mission discovery probability roll.
    if (!anomalyDiscovery.rollMissionDiscovery(mission))
    {
        return nullptr;
    }

    // Select the discovery pool based on the mission classification.
    const DiscoveryPool discoveryPool =
        mission.getMissionType() == MissionType::Intelligence
        ? DiscoveryPool::Intelligence
        : DiscoveryPool::Standard;

    // Select an eligible anomaly from the mission's discovery pool.
    const Anomaly* discoveredAnomaly =
        anomalyDiscovery.selectRandomEligibleAnomaly(discoveryPool);

    // Stop if no eligible anomaly remains.
    if (discoveredAnomaly == nullptr)
    {
        return nullptr;
    }

    // Generate starting stability based on the mission outcome.
    const int startingStability =
        anomalyDiscovery.generateMissionStartingStability(mission);

    // Reject invalid starting stability.
    if (startingStability < 0 || startingStability > 100)
    {
        return nullptr;
    }

    // Register the discovered anomaly with the facility.
    if (!anomalyDiscovery.acquireAnomaly(
        *discoveredAnomaly, startingStability))
    {
        return nullptr;
    }

    // Return the master anomaly after successful acquisition.
    return discoveredAnomaly;
}

// ================= Completed Mission Processing =============

// Resolve completed missions and distribute their rewards.
void FieldOperations::processCompletedMissions()
{
    for (Mission& mission : missionDatabase.getMissions())
    {
        // Ignore missions that have not completed.
        if (!mission.getIsCompleted())
        {
            continue;
        }

        // Prevent previously processed missions from
        // receiving duplicate rewards.
        if (mission.getRewardsProcessed())
        {
            continue;
        }

        // Reject completed missions without an assignment record.
        if (!facility.hasMissionAssignment(mission.getMissionID()))
        {
            continue;
        }

        // Reject completed missions with an incorrect personnel count.
        if (facility.getMissionAssignedStaffCount(
            mission.getMissionID()) != mission.getRequiredStaff())
        {
            continue;
        }

        // Calculate the mission outcome if it remains unresolved.
        if (mission.getOutcome() == MissionOutcome::Pending)
        {
            int totalProficiency = 0;
            int specialistCount = 0;

            std::vector<int> assignedStaffIDs =
                facility.getMissionAssignedStaffIDs(
                    mission.getMissionID());

            for (int staffID : assignedStaffIDs)
            {
                Staff* staff = facility.findStaffById(staffID);

                MissionSpecialist* specialist =
                    dynamic_cast<MissionSpecialist*>(staff);

                if (specialist != nullptr)
                {
                    totalProficiency +=
                        specialist->getMissionProficiency();

                    specialistCount++;
                }
            }

            int averageProficiency = 0;

            if (specialistCount > 0)
            {
                averageProficiency =
                    totalProficiency / specialistCount;
            }

            mission.calculateOutcome(averageProficiency);
        }

        // Verify that the mission qualifies for reward processing
        // before modifying facility resources or assignments.
        if (!mission.canProcessRewards())
        {
            continue;
        }

        // Preserve assigned personnel before removing the assignment.
        const std::vector<int> returningStaffIDs =
            facility.getMissionAssignedStaffIDs(
                mission.getMissionID());

        // Release assigned staff and remove the assignment record.
        if (!facility.unregisterMissionAssignment(
            mission.getMissionID()))
        {
            continue;
        }

        // Determine the condition penalty based on the mission outcome.
        int conditionPenalty = 0;

        switch (mission.getOutcome())
        {
        case MissionOutcome::PartialSuccess:
            conditionPenalty = 5;
            break;

        case MissionOutcome::Failure:
            conditionPenalty = 10;
            break;

        case MissionOutcome::CriticalIncident:
            conditionPenalty = 20;
            break;

        case MissionOutcome::Success:
        case MissionOutcome::Pending:
            break;
        }

        // Track the total condition lost by returning personnel.
        int totalConditionLost = 0;

        // Apply the outcome penalty to each returning staff member.
        for (int staffID : returningStaffIDs)
        {
            totalConditionLost +=
                facility.applyStaffConditionPenalty(
                    staffID,
                    conditionPenalty
                );
        }
                

        // Calculate mission rewards based on the outcome.
        int creditsEarned = 0;
        int researchEarned = 0;

        switch (mission.getOutcome())
        {
        case MissionOutcome::Success:
            creditsEarned = mission.getCreditReward();
            researchEarned = mission.getResearchReward();
            break;

        case MissionOutcome::PartialSuccess:
            creditsEarned = mission.getCreditReward() / 2;
            researchEarned = mission.getResearchReward() / 2;
            break;

        case MissionOutcome::Failure:
        case MissionOutcome::CriticalIncident:
        case MissionOutcome::Pending:
            break;
        }

        // Identify the originating mission for resource accounting.
        const std::string source =
            "Mission | ID: " +
            std::to_string(mission.getMissionID()) +
            " | " +
            mission.getMissionName();

        // Distribute and attribute earned credit rewards.
        if (creditsEarned > 0)
        {
            facility.adjustCredits(
                creditsEarned,
                source
            );
        }

        // Distribute and attribute earned research rewards.
        if (researchEarned > 0)
        {
            facility.addResearchPoints(
                researchEarned,
                source
            );
        }

        // Evaluate the completed mission for anomaly discovery.
        const Anomaly* discoveredAnomaly =
            processMissionDiscovery(mission);

        // Mark reward and discovery processing as completed.
        mission.markRewardsProcessed();

        // Display the mission name and color-coded outcome.
        std::cout << mission.getMissionName() << " | ";

        switch (mission.getOutcome())
        {
        case MissionOutcome::Success:
            std::cout << Helper::EMERALD
                << "SUCCESS";
            break;

        case MissionOutcome::PartialSuccess:
            std::cout << Helper::AMBER
                << "PARTIAL SUCCESS";
            break;

        case MissionOutcome::Failure:
            std::cout << Helper::SCARLET
                << "FAILURE";
            break;

        case MissionOutcome::CriticalIncident:
            std::cout << Helper::SCARLET
                << "CRITICAL INCIDENT";
            break;

        case MissionOutcome::Pending:
            std::cout << Helper::WHITE
                << "PENDING";
            break;
        }

        std::cout << Helper::RESET << '\n';

        // Display numerical changes using consistent colors and signs.
        const auto displayChange = [](int value)
            {
                if (value > 0)
                {
                    std::cout << Helper::EMERALD << "+" << value;
                }
                else if (value < 0)
                {
                    std::cout << Helper::SCARLET << value;
                }
                else
                {
                    std::cout << Helper::WHITE << "0";
                }

                std::cout << Helper::RESET;
            };

        // Display compact mission rewards.
        std::cout << "Credits: ";
        displayChange(creditsEarned);

        std::cout << " | Research: ";
        displayChange(researchEarned);
        std::cout << '\n';

        // Confirm the release of assigned personnel.
        std::cout
            << "Assigned staff have returned to the facility.\n";

        // Report additional condition loss from the mission outcome.
        if (totalConditionLost > 0)
        {
            std::cout << "Personnel Condition Lost: ";

            displayChange(-totalConditionLost);

            std::cout << " points\n";
        }

        // Report a successfully acquired anomaly.
        if (discoveredAnomaly != nullptr)
        {
            std::cout << Helper::EMERALD
                << "Anomaly Acquired: "
                << Helper::RESET
                << discoveredAnomaly->getAnomalyName()
                << '\n';
        }

        // Separate individual completed mission reports.
        std::cout << '\n';
    }
}