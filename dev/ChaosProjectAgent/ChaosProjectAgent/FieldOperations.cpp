
#include "FieldOperations.h"
#include "Facility.h"
#include "Mission.h"
#include "Staff.h"
#include "MissionSpecialist.h"
#include "Helper.h"
#include "Sound.h"
#include "Anomaly.h"
#include "AnomalyDiscovery.h"
#include "DiscoveryTypes.h"

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cstddef>

// ============================================================
// FieldOperations.cpp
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
        std::cout << "[1] Mission Board";

        Helper::MoveCursor(60, 3);
        std::cout << "[2] Active Missions";

        Helper::MoveCursor(60, 4);
        std::cout << "[SPACE] Return";

        // Display the menu divider.
        Helper::MoveCursor(60, 6);

        // Display the menu divider.
        Helper::MoveCursor(60, 6);

        std::cout << Helper::STEEL_BLUE
            << "===================================================================="
            << Helper::RESET;

        // Position the selection prompt.
        Helper::MoveCursor(60, 8);

        std::cout << "Enter your choice: ";

        // Read the selection with Spacebar navigation enabled.
        const int choice = Helper::ReadMenuChoice(true);

        switch (choice)
        {
        case 1:
            // Play confirmation audio for opening the Mission Board.
            Sound::PlayAccept();

            displayMissionBoard();
            break;

        case 2:
            // Play confirmation audio for viewing active missions.
            Sound::PlayAccept();

            // Display active missions and handle return navigation.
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
            Helper::MoveCursor(60, 9);

            std::cout << Helper::SCARLET
                << "Invalid selection. Please try again."
                << Helper::RESET;

            Helper::MoveCursor(60, 11);
            std::cout << "Press Enter to continue...";

            Helper::PauseConsoleWindow(true);
            break;
        }
    }
}

// ================= Mission Board ============================

// Display the paginated Mission Board.
void FieldOperations::displayMissionBoard()
{
    // Track the current Mission Board page.
    int currentPage = 0;

    // Display five missions per page.
    const int missionsPerPage = 5;

    // Continue displaying pages until the player returns.
    while (true)
    {
        // Clear the previous display.
        Helper::ClearRightPanel();

        // Collect missions that are available for deployment.
        std::vector<const Mission*> availableMissions;

        for (const Mission& mission : missionDatabase.getMissions())
        {
            if (mission.getIsActive() || mission.getIsCompleted())
                continue;

            availableMissions.push_back(&mission);
        }

        // Calculate the total number of pages.
        int totalPages =
            (static_cast<int>(availableMissions.size()) + missionsPerPage - 1)
            / missionsPerPage;

        if (totalPages == 0)
            totalPages = 1;

        // Keep the current page within the valid range.
        if (currentPage >= totalPages)
            currentPage = totalPages - 1;

        // Display the Mission Board heading.
        Helper::MoveCursor(60, 0);

        std::cout << "=================================================="
            << Helper::STEEL_BLUE
            << " MISSION BOARD "
            << Helper::RESET << "====";

        // Display the current page number.
        Helper::MoveCursor(60, 1);

        std::cout << "Page: " << currentPage + 1
            << " of " << totalPages;

        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "\tBeyond the perimeter, certainty ends."
            << Helper::RESET;

        // Determine which missions belong on this page.
        int firstMission = currentPage * missionsPerPage;
        int lastMission = firstMission + missionsPerPage;

        if (lastMission > static_cast<int>(availableMissions.size()))
            lastMission = static_cast<int>(availableMissions.size());

        // Display the missions for the current page.
        short displayRow = 3;

        for (int i = firstMission; i < lastMission; i++)
        {
            const Mission& mission = *availableMissions[i];

            // Display mission ID and name.
            Helper::MoveCursor(60, displayRow++);
            std::cout << "Mission " << mission.getMissionID()
                << ": " << mission.getMissionName();

            // Display mission location.
            Helper::MoveCursor(60, displayRow++);
            std::cout << "Location: " << mission.getMissionLocation();

            // Display staffing and mission requirements.
            Helper::MoveCursor(60, displayRow++);
            std::cout << "Staff: " << mission.getRequiredStaff()
                << " | Difficulty: " << mission.getDifficulty()
                << "/5 | Duration: " << mission.getDuration()
                << " days";

            // Display mission rewards.
            Helper::MoveCursor(60, displayRow++);
            std::cout << "Rewards: " << mission.getCreditReward()
                << " credits | " << mission.getResearchReward()
                << " research";

            // Display the mission description with automatic word wrapping.
            std::istringstream descriptionStream(
                mission.getMissionDescription());

            std::string word;
            std::string descriptionLine = "Description: ";

            // Limit description lines to prevent console overflow.
            const std::size_t maxDescriptionWidth = 110;

            // Read the description one word at a time.
            while (descriptionStream >> word)
            {
                // Determine whether a space is needed before the next word.
                std::size_t separator = descriptionLine.back() == ' ' ? 0 : 1;

                // Check whether the next word exceeds the available width.
                if (descriptionLine.size() + separator + word.size()
                    > maxDescriptionWidth)
                {
                    // Display the current description line.
                    Helper::MoveCursor(60, displayRow++);
                    std::cout << descriptionLine;

                    // Indent the continuation line.
                    descriptionLine = "             " + word;
                }
                else
                {
                    // Add the next word to the current line.
                    if (separator > 0)
                        descriptionLine += ' ';

                    descriptionLine += word;
                }
            }

            // Display the final description line.
            Helper::MoveCursor(60, displayRow++);
            std::cout << descriptionLine;

            // Leave a blank row between missions.
            displayRow++;
        }

        // Display the available navigation options.
        displayRow++;

        Helper::MoveCursor(60, displayRow++);
        std::cout << " [P] Previous Page";

        if (currentPage == 0)
        {
            std::cout << " (None)";
        }

        Helper::MoveCursor(60, displayRow++);
        std::cout << " [N] Next Page";

        if (currentPage >= totalPages - 1)
        {
            std::cout << " (None)";
        }

        Helper::MoveCursor(60, displayRow++);
        std::cout << " [1] Select a Mission";

        Helper::MoveCursor(60, displayRow++);
        std::cout << " [SPACE] Return";

        // Display the navigation divider.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::STEEL_BLUE
            << "===================================================================="
            << Helper::RESET;

        // Display the selection prompt.
        Helper::MoveCursor(60, displayRow++);
        std::cout << "Select an option: ";

        // Read numeric or alphabetic navigation input.
        std::string input;

        if (!Helper::ReadMenuInput(input, true))
        {
            return;
        }

        // Return to Field Operations.
        if (input == "0")
        {
            Sound::Play("Sounds/keypress.wav");

            return;
        }

        // Navigate to the previous page.
        if (input == "P" || input == "p")
        {
            if (currentPage > 0)
            {
                currentPage--;

                Sound::Play("Sounds/pageturn.wav");
            }
            else
            {
                Sound::PlayReject();
            }

            continue;
        }

        // Navigate to the next page.
        if (input == "N" || input == "n")
        {
            if (currentPage < totalPages - 1)
            {
                currentPage++;

                Sound::Play("Sounds/pageturn.wav");
            }
            else
            {
                Sound::PlayReject();
            }

            continue;
        }

        // Open the mission selection interface.
        if (input == "1")
        {
            Sound::PlayAccept();

            selectMission();

            continue;
        }

        // Play failure audio for invalid menu input.
        Sound::PlayReject();

        // Display invalid selection feedback.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::SCARLET
            << "Invalid selection."
            << Helper::RESET;

        // Display the continuation prompt.
        Helper::MoveCursor(60, displayRow + 1);

        std::cout << "Press "
            << Helper::BLINK
            << Helper::SCARLET
            << "ENTER"
            << Helper::RESET
            << " to continue...";

        Helper::PauseConsoleWindow(true);
    }
}

// ================= Active Missions ==========================

// Display all currently active missions.
void FieldOperations::displayActiveMissions() const
{
    // Clear the previous right-panel display.
    Helper::ClearRightPanel();

    // Track the current output row.
    short displayRow = 0;

    // Display the Active Missions heading.
    Helper::MoveCursor(60, displayRow++);

    std::cout << "=============================================="
        << Helper::STEEL_BLUE
        << " ACTIVE MISSIONS "
        << Helper::RESET << "====";

    bool activeMissionsFound = false;

    // Display each currently active mission.
    for (const Mission& mission : missionDatabase.getMissions())
    {
        if (!mission.getIsActive())
        {
            continue;
        }

        activeMissionsFound = true;

        Helper::MoveCursor(60, displayRow++);
        std::cout << "Mission ID: " << mission.getMissionID();

        Helper::MoveCursor(60, displayRow++);
        std::cout << "Mission: " << mission.getMissionName();

        Helper::MoveCursor(60, displayRow++);
        std::cout << "Location: " << mission.getMissionLocation();

        Helper::MoveCursor(60, displayRow++);
        std::cout << "Days Remaining: " << mission.getDaysRemaining();

        Helper::MoveCursor(60, displayRow++);
        std::cout << "Assigned Staff: "
            << facility.getMissionAssignedStaffCount(
                mission.getMissionID());

        Helper::MoveCursor(60, displayRow++);
        std::cout << "---------------------------------------------------";

        // Leave spacing between active missions.
        displayRow++;
    }

    // Display a message if no missions are currently active.
    if (!activeMissionsFound)
    {
        Helper::MoveCursor(60, displayRow++);
        std::cout << "There are currently no active missions.";
    }

    Helper::MoveCursor(60, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << Helper::ITALIC
        << "Beyond the perimeter, certainty ends."
        << Helper::RESET;

    // Display the return navigation option.
    Helper::MoveCursor(60, displayRow++);
    std::cout << "[SPACE] Return";

    // Display the navigation divider.
    Helper::MoveCursor(60, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "===================================================================="
        << Helper::RESET;

    // Wait for the player to return to Field Operations.
    while (true)
    {
        Helper::MoveCursor(60, displayRow);
        std::cout << "Select an option: ";

        const int choice = Helper::ReadMenuChoice(true);

        if (choice == 0)
        {
            Sound::Play("Sounds/keypress.wav");

            return;
        }

        // Reject unsupported navigation commands.
        Sound::PlayReject();

        Helper::MoveCursor(60, displayRow + 1);

        std::cout << Helper::SCARLET
            << "Invalid selection. Press SPACE to return."
            << Helper::RESET;

        // Clear the previous input before displaying the prompt again.
        Helper::MoveCursor(60, displayRow);
        std::cout << std::string(110, ' ');
    }
}

// ================= Mission Selection ========================

// Manage mission selection and deployment.
void FieldOperations::selectMission()
{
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
        if (!facility.isStaffAvailable(staff->getStaffId()))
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
    // Track the current output row in the right-hand panel.
    short displayRow = 0;

    if (mission == nullptr)
    {
        // Play failure audio for an invalid mission.
        Sound::PlayReject();

        Helper::MoveCursor(60, displayRow++);
        std::cout << Helper::SCARLET
            << "Invalid mission." << Helper::RESET;
        return;
    }

    // Register the mission assignment if one does not already exist.
    if (!facility.registerMissionAssignment(mission->getMissionID()))
    {
        // Play failure audio for unsuccessful assignment registration.
        Sound::PlayReject();

        Helper::MoveCursor(60, displayRow++);
        std::cout << Helper::SCARLET
            << "Unable to register mission assignment."
            << Helper::RESET;
        return;
        
    }

    // Store feedback between assignment attempts.
    std::string assignmentMessage;
    bool assignmentError = false;

    // Assign staff until the mission has its required personnel.
    while (facility.getMissionAssignedStaffCount(mission->getMissionID())
        < mission->getRequiredStaff())
    {
        // Refresh the right-hand panel for each assignment attempt.
        Helper::ClearRightPanel();

        // Reset the output position.
        displayRow = 0;

        // Display the mission staff assignment heading.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "======================================="
            << Helper::STEEL_BLUE
            << " MISSION STAFF ASSIGNMENT "
            << Helper::RESET << "====";

        Helper::MoveCursor(60, displayRow++);
        std::cout << "Mission: " << mission->getMissionName();

        Helper::MoveCursor(60, displayRow++);
        std::cout << "Staff Required: "
            << mission->getRequiredStaff();

        // Display feedback from the previous assignment attempt.
        if (!assignmentMessage.empty())
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout << (assignmentError
                ? Helper::SCARLET
                : Helper::EMERALD)
                << assignmentMessage
                << Helper::RESET;
        }

        // Display the current number of assigned staff.
        Helper::MoveCursor(60, displayRow++);
        std::cout << "Currently Assigned: "
            << facility.getMissionAssignedStaffCount(mission->getMissionID());

        // Display the available staff roster beneath the assignment count.
        Helper::MoveCursor(60, displayRow);
        displayAvailableMissionStaff();

        // Continue beneath the available staff roster.
        displayRow = Helper::GetCursorPosition().Y + 1;

        // Display the return navigation option.
        Helper::MoveCursor(60, displayRow++);
        std::cout << "[SPACE] Return";

        // Display the navigation divider.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::STEEL_BLUE
            << "===================================================================="
            << Helper::RESET;

        // Request the ID of a staff member to assign.
        Helper::MoveCursor(60, displayRow++);
        std::cout << "Enter Staff ID to assign: ";

        // Read input with Spacebar navigation enabled.
        std::string input;

        if (!Helper::ReadMenuInput(input, true))
        {
            abandonMissionAssignment(mission->getMissionID());
            return;
        }

        // Validate the entered staff ID.
        int staffID = 0;

        if (!Helper::TryParseInteger(input, staffID))
        {
            // Play failure audio for invalid staff ID input.
            Sound::PlayReject();

            assignmentMessage =
                "Invalid input. Please enter a valid Staff ID.";

            assignmentError = true;

            continue;
        }

        // Cancel the assignment and release all assigned personnel.
        if (staffID == 0 || staffID == -1)
        {
            abandonMissionAssignment(mission->getMissionID());

            Sound::Play("Sounds/keypress.wav");

            return;
        }

        if (!facility.assignStaffToMission(mission->getMissionID(), staffID))
        {
            // Play failure audio for unsuccessful staff assignment.
            Sound::PlayReject();

            assignmentMessage =
                "Unable to assign staff member. Check the ID and availability.";

            assignmentError = true;

            continue;
        }

        assignmentMessage =
            "Staff member successfully assigned.";

        assignmentError = false;
    }

    // Play confirmation audio for a successful staff assignment
    // unless the final assignment will trigger deployment audio.
    if (!hasRequiredMissionStaff(mission))
    {
        Sound::PlayAccept();
    }

    Helper::MoveCursor(60, displayRow++);
    std::cout << Helper::EMERALD
        << "Staff member successfully assigned."
        << Helper::RESET;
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

    // Select an eligible anomaly from the standard discovery pool.
    const Anomaly* discoveredAnomaly =
        anomalyDiscovery.selectRandomEligibleAnomaly(
            DiscoveryPool::Standard
        );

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

        // Release assigned staff and remove the assignment record.
        if (!facility.unregisterMissionAssignment(
            mission.getMissionID()))
        {
            continue;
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

        // Distribute mission rewards.
        facility.adjustCredits(creditsEarned);
        facility.addResearchPoints(researchEarned);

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