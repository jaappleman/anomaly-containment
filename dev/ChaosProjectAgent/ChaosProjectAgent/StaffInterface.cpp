// ============================================================
// StaffInterface.cpp
// Purpose: Implements staff-related player interactions,
//          recruitment, dismissal, and roster presentation.
// ============================================================

// ======================== Includes ==========================

#include "StaffInterface.h"
#include "Engineer.h"
#include "Facility.h"
#include "Helper.h"
#include "Sound.h"
#include "Researcher.h"
#include "Technician.h"
#include "ContainmentSpecialist.h"
#include "SecurityOfficer.h"
#include "MedicalOfficer.h"
#include "MissionSpecialist.h"
#include "StaffSkillGenerator.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

// ===================== Constructor ==========================

// Initialize the staff management interface.
StaffInterface::StaffInterface(Facility& facility)
    : facility(facility)
{
}

// ================= Staff Management =========================

// Manage personnel registration, recruitment, and dismissal.
void StaffInterface::managePersonnel()
{
    // Track invalid menu selections.
    bool invalidSelection = false;

    // Keep personnel management open until the player returns.
    while (true)
    {
        // Retrieve the current personnel roster.
        const std::vector<const Staff*> roster =
            facility.getStaffRoster();

        int availablePersonnel = 0;
        int assignedPersonnel = 0;

        // Calculate current personnel availability.
        for (const Staff* staff : roster)
        {
            if (staff == nullptr)
            {
                continue;
            }

            if (facility.isStaffAvailable(staff->getStaffId()))
            {
                availablePersonnel++;
            }
            else
            {
                assignedPersonnel++;
            }
        }

        // Clear the previous interface and restore facility status.
        Helper::ClearRightPanel();

        facility.displayStatus();

        short displayRow = 12;

        // Display the personnel management heading.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "==========================================="
            << Helper::STEEL_BLUE
            << " PERSONNEL MANAGEMENT "
            << Helper::RESET
            << "====";

        // Display the Foundation's personnel doctrine.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "Individuals serve. The institution endures."
            << Helper::RESET;

        displayRow++;

        // Display the current personnel statistics.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "Registered Personnel: "
            << roster.size();

        Helper::MoveCursor(60, displayRow++);

        std::cout << "Available Personnel: "
            << Helper::EMERALD
            << availablePersonnel
            << Helper::RESET;

        Helper::MoveCursor(60, displayRow++);

        std::cout << "Assigned Personnel: "
            << Helper::AMBER
            << assignedPersonnel
            << Helper::RESET;

        displayRow++;

        // Display personnel management options.
        Helper::MoveCursor(60, displayRow++);
        std::cout << "[1] View Staff Roster";

        Helper::MoveCursor(60, displayRow++);
        std::cout << "[2] Recruit Personnel";

        Helper::MoveCursor(60, displayRow++);
        std::cout << "[3] Dismiss Personnel";

        Helper::MoveCursor(60, displayRow++);
        std::cout << "[SPACE] Return";

        // Display the navigation divider.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::STEEL_BLUE
            << "===================================================================="
            << Helper::RESET;

        // Display validation feedback when necessary.
        if (invalidSelection)
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout << Helper::SCARLET
                << "Invalid personnel management selection."
                << Helper::RESET;
        }

        // Display the selection prompt.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "Select an option: ";

        const int choice = Helper::ReadMenuChoice(true);

        invalidSelection = false;

        switch (choice)
        {
        case 1:
            // Open the registered personnel roster.
            Sound::PlayAccept();

            Helper::ClearRightPanel();

            facility.displayStatus();

            displayStaffRoster();

            break;

        case 2:
            // Open personnel recruitment.
            Sound::PlayAccept();

            Helper::ClearRightPanel();

            hireStaff();

            break;

        case 3:
            // Open personnel dismissal.
            Sound::PlayAccept();

            dismissStaff();

            break;

        case 0:
            // Return to the main facility interface.
            Sound::Play("Sounds/keypress.wav");

            Helper::ClearRightPanel();

            facility.displayStatus();

            return;

        default:
            // Reject invalid menu selections.
            Sound::PlayReject();

            invalidSelection = true;

            break;
        }
    }
}

// Display and navigate the facility staff roster.
void StaffInterface::displayStaffRoster(
    const std::string& status_message
)
{
    constexpr int staffPerPage = 5;

    // Track pagination and navigation feedback.
    int currentPage = 0;
    std::string navigationMessage;

    // Keep the roster open until the player returns.
    while (true)
    {
        // Retrieve the current personnel roster.
        const std::vector<const Staff*> roster =
            facility.getStaffRoster();

        // Calculate standardized pagination.
        const Helper::PaginationInfo pagination =
            Helper::CalculatePagination(
                static_cast<int>(roster.size()),
                staffPerPage,
                currentPage
            );

        // Keep the current page within valid boundaries.
        currentPage = pagination.currentPage;

        // Display the currently selected roster page.
        facility.displayStaffRoster(currentPage);

        // Preserve the cursor position beneath the roster.
        const auto rosterEndPosition =
            Helper::GetCursorPosition();

        // Initialize the display row beneath the roster.
        short displayRow = rosterEndPosition.Y;

        // Display persistent contextual feedback when provided.
        if (!status_message.empty())
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout << Helper::EMERALD
                << status_message
                << Helper::RESET;

            // Separate the confirmation from the personnel doctrine.
            displayRow++;
        }

        // Display the Foundation's personnel doctrine.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "Individuals serve. The institution endures."
            << Helper::RESET;

        displayRow++;

        // Display standardized pagination navigation.
        Helper::DisplayPaginationNavigation(
            pagination,
            60,
            displayRow
        );

        // Display navigation feedback when necessary.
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

        // Return to Personnel Management.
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

        // Reject unrecognized navigation commands.
        Sound::PlayReject();

        navigationMessage = "Invalid navigation selection.";
    }
}

// Allow the player to recruit a new staff member.
void StaffInterface::hireStaff()
{
    // Clear the previous interface and restore facility status.
    Helper::ClearRightPanel();

    facility.displayStatus();

    // Track the current row in the right-hand panel.
    short displayRow = 12;

    // Display the recruitment heading.
    Helper::MoveCursor(60, displayRow++);

    std::cout << "============================================="
        << Helper::STEEL_BLUE
        << " STAFF RECRUITMENT "
        << Helper::RESET
        << "====";

    // Display the Foundation's personnel doctrine.
    Helper::MoveCursor(60, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << Helper::ITALIC
        << "Individuals serve. The institution endures."
        << Helper::RESET;

    displayRow++;

    // Display available staff specializations.
    Helper::MoveCursor(60, displayRow++);
    std::cout << "[1] Researcher (200 Credits)";

    Helper::MoveCursor(60, displayRow++);
    std::cout << "[2] Technician (150 Credits)";

    Helper::MoveCursor(60, displayRow++);
    std::cout << "[3] Containment Specialist (200 Credits)";

    Helper::MoveCursor(60, displayRow++);
    std::cout << "[4] Security Officer (200 Credits)";

    Helper::MoveCursor(60, displayRow++);
    std::cout << "[5] Medical Officer (250 Credits)";

    Helper::MoveCursor(60, displayRow++);
    std::cout << "[6] Mission Specialist (300 Credits)";

    Helper::MoveCursor(60, displayRow++);
    std::cout << "[7] Engineer (350 Credits)";

    // Display the return navigation option.
    Helper::MoveCursor(60, displayRow++);
    std::cout << "[SPACE] Return";

    // Display the navigation divider.
    Helper::MoveCursor(60, displayRow++);
    std::cout << Helper::STEEL_BLUE
        << "===================================================================="
        << Helper::RESET;

    // Request the specialization selection.
    Helper::MoveCursor(60, displayRow);
    std::cout << "Select a specialization: ";

    // Read the specialization selection with Spacebar navigation enabled.
    const int choice = Helper::ReadMenuChoice(true);

    // Return to the main menu when SPACE or 0 is entered.
    if (choice == 0)
    {
        // Play dedicated return navigation audio.
        Sound::Play("Sounds/keypress.wav");

        return;
    }

    int hiringCost = 0;

    switch (choice)
    {
    case 1:
    case 3:
    case 4:
        hiringCost = 200;
        break;

    case 2:
        hiringCost = 150;
        break;

    case 5:
        hiringCost = 250;
        break;

    case 6:
        hiringCost = 300;
        break;

    case 7:
        hiringCost = 350;
        break;

    default:
        // Play failure audio for an invalid specialization.
        Sound::PlayReject();

        // Display the invalid selection message.
        Helper::MoveCursor(60, displayRow + 1);

        std::cout << Helper::SCARLET
            << "Invalid specialization selection."
            << Helper::RESET;

        // Allow the player to read the validation message.
        Helper::MoveCursor(60, displayRow + 3);

        std::cout << "Press ENTER to continue...";

        Helper::PauseConsoleWindow(true);

        Sound::Play("Sounds/keypress.wav");

        return;
    }

    // ================= Recruitment Affordability ===============

// Retrieve the Facility's available recruitment credits.
    const int availableCredits = facility.getCredits();

    // Reject unaffordable recruitment before generating skills
    // or constructing a staff object.
    if (availableCredits < hiringCost)
    {
        // Play failure audio for insufficient recruitment credits.
        Sound::PlayReject();

        // Display the recruitment rejection message.
        Helper::MoveCursor(60, displayRow + 1);

        std::cout << Helper::SCARLET
            << "Recruitment denied. Insufficient credits."
            << Helper::RESET;

        // Display the required recruitment cost.
        Helper::MoveCursor(60, displayRow + 3);

        std::cout << "Required Credits: "
            << hiringCost;

        // Display the currently available credits.
        Helper::MoveCursor(60, displayRow + 4);

        std::cout << "Available Credits: "
            << availableCredits;

        // Display the additional credits required.
        Helper::MoveCursor(60, displayRow + 5);

        std::cout << "Credit Shortfall: "
            << hiringCost - availableCredits;

        // Allow the player to read the recruitment diagnostics.
        Helper::MoveCursor(60, displayRow + 7);

        std::cout << "Press ENTER to continue...";

        Helper::PauseConsoleWindow(true);

        // Play dedicated return navigation audio.
        Sound::Play("Sounds/keypress.wav");

        return;
    }

    // Play confirmation audio for a valid and affordable
    // specialization selection.
    Sound::PlayAccept();

    // Store the staff member's name.
    std::string staffName;

    // Display the name prompt in the right-hand panel.
    Helper::MoveCursor(60, displayRow + 1);
    std::cout << "Enter the staff member's name (1-30 characters): ";

    // Define the maximum permitted staff name length.
    constexpr std::size_t maxNameLength = 30;

    // Collect the staff member's name.
    const bool nameInputSuccessful =
        static_cast<bool>(std::getline(std::cin, staffName));

    // Remove leading whitespace.
    staffName.erase(
        staffName.begin(),
        std::find_if(
            staffName.begin(),
            staffName.end(),
            [](unsigned char character)
            {
                return !std::isspace(character);
            }
        )
    );

    // Remove trailing whitespace.
    staffName.erase(
        std::find_if(
            staffName.rbegin(),
            staffName.rend(),
            [](unsigned char character)
            {
                return !std::isspace(character);
            }
        ).base(),
        staffName.end()
    );

    // Detect characters incompatible with saving or console display.
    const bool containsInvalidCharacters = std::any_of(
        staffName.begin(),
        staffName.end(),
        [](unsigned char character)
        {
            return character == '|' ||
                std::iscntrl(character);
        }
    );

    // Validate the processed staff name.
    if (!nameInputSuccessful ||
        staffName.empty() ||
        staffName.length() > maxNameLength ||
        containsInvalidCharacters)
    {
        // Play failure audio for invalid staff name input.
        Sound::PlayReject();

        // Clear the name prompt from the right-hand panel.
        Helper::MoveCursor(60, displayRow + 1);
        std::cout << std::string(119, ' ');

        // Display the validation message.
        Helper::MoveCursor(60, displayRow + 1);

        std::cout << Helper::SCARLET
            << "Invalid staff name. Use 1-30 characters without '|'."
            << Helper::RESET;

        return;
    }

    // Advance the display row.
    displayRow += 2;

    // Automatically generate staff skill based on facility development.
    int skillLevel = StaffSkillGenerator::generateSkill(
        facility,
        choice
    );

    // Display the recruit's generated skill in the right-hand panel.
    Helper::MoveCursor(60, displayRow);
    std::cout << "Generated Staff Skill: "
        << skillLevel << "/20";

    // Advance to the next display row.
    displayRow++;

    

    std::unique_ptr<Staff> newStaff;

    // Create the appropriate staff specialization.
    switch (choice)
    {
    case 1:
        newStaff = std::make_unique<Researcher>(
            staffName, hiringCost, skillLevel);
        break;

    case 2:
        newStaff = std::make_unique<Technician>(
            staffName, hiringCost, skillLevel);
        break;

    case 3:
        newStaff = std::make_unique<ContainmentSpecialist>(
            staffName, hiringCost, skillLevel);
        break;

    case 4:
        newStaff = std::make_unique<SecurityOfficer>(
            staffName, hiringCost, skillLevel);
        break;

    case 5:
        newStaff = std::make_unique<MedicalOfficer>(
            staffName, hiringCost, skillLevel);
        break;

    case 6:
        newStaff = std::make_unique<MissionSpecialist>(
            staffName, hiringCost, skillLevel);
        break;

    case 7:
        newStaff = std::make_unique<Engineer>(
            staffName, hiringCost, skillLevel);
        break;
    }

    // Transfer ownership to the Facility if hiring succeeds.
    if (facility.hireStaff(std::move(newStaff)))
    {
        // Play confirmation audio for successful recruitment.
        Sound::PlayAccept();

        // Clear the recruitment interface.
        Helper::ClearRightPanel();

        // Display updated facility status.
        facility.displayStatus();

        // Display the updated roster with persistent confirmation.
        displayStaffRoster(
            "Staff member hired successfully!"
        );
    }
    else
    {
        // Play failure audio for unsuccessful recruitment.
        Sound::PlayReject();

        // Display the recruitment failure message.
        Helper::MoveCursor(60, displayRow + 1);

        std::cout << Helper::SCARLET
            << "Hiring failed. Check available credits."
            << Helper::RESET;

        // Allow the player to read the failure message.
        Helper::MoveCursor(60, displayRow + 3);

        std::cout << "Press ENTER to continue...";

        Helper::PauseConsoleWindow(true);

        Sound::Play("Sounds/keypress.wav");
    }
}

// Allow the player to dismiss an available staff member.
void StaffInterface::dismissStaff()
{
    constexpr int staffPerPage = 10;

    // Track pagination and contextual feedback.
    int currentPage = 0;
    std::string statusMessage;
    bool successfulDismissal = false;

    // Keep the dismissal interface open until the player returns.
    while (true)
    {
        // Retrieve the current personnel roster.
        const std::vector<const Staff*> roster =
            facility.getStaffRoster();

        // Calculate pagination using the current roster size.
        const Helper::PaginationInfo pagination =
            Helper::CalculatePagination(
                static_cast<int>(roster.size()),
                staffPerPage,
                currentPage
            );

        // Keep the current page valid after dismissal.
        currentPage = pagination.currentPage;

        // Clear the previous interface and restore facility status.
        Helper::ClearRightPanel();

        facility.displayStatus();

        short displayRow = 12;

        // Display the dismissal heading.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "==============================================="
            << Helper::STEEL_BLUE
            << " STAFF DISMISSAL "
            << Helper::RESET
            << "====";

        // Display the Foundation's personnel doctrine.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "Individuals serve. The institution endures."
            << Helper::RESET;

        displayRow++;

        // Display the total number of registered personnel.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::CYAN
            << "REGISTERED PERSONNEL"
            << Helper::RESET
            << " | Total: "
            << roster.size();

        // Handle an empty personnel roster.
        if (roster.empty())
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout << "No registered personnel.";
        }

        // Display personnel on the current page.
        for (int i = pagination.startIndex;
            i < pagination.endIndex;
            i++)
        {
            const Staff* staff = roster[i];

            if (staff == nullptr)
            {
                continue;
            }

            const bool available =
                facility.isStaffAvailable(staff->getStaffId());

            Helper::MoveCursor(60, displayRow++);

            std::cout << "ID: "
                << staff->getStaffId()
                << " | Name: "
                << staff->getStaffName()
                << " | "
                << staff->getStaffType()
                << " | Skill: "
                << staff->getSkillLevel()
                << " | "
                << (available
                    ? Helper::EMERALD
                    : Helper::SCARLET)
                << (available
                    ? "Available"
                    : "Unavailable")
                << Helper::RESET;
        }

        displayRow++;

        // Display standardized pagination navigation.
        Helper::DisplayPaginationNavigation(
            pagination,
            60,
            displayRow
        );

        // Display contextual dismissal or validation feedback.
        if (!statusMessage.empty())
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout
                << (successfulDismissal
                    ? Helper::EMERALD
                    : Helper::SCARLET)
                << statusMessage
                << Helper::RESET;
        }

        // Display the dismissal selection prompt.
        Helper::MoveCursor(60, ++displayRow);

        std::cout << "Enter Staff ID to dismiss: ";

        std::string input;

        if (!Helper::ReadMenuInput(input, true))
        {
            return;
        }

        // Reset previous feedback.
        statusMessage.clear();
        successfulDismissal = false;

        // Handle return navigation.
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

            statusMessage =
                "No additional pages available in that direction.";

            continue;
        }

        // Validate the selected personnel ID.
        int staffId = 0;

        if (!Helper::TryParseInteger(input, staffId) ||
            staffId < 1)
        {
            Sound::PlayReject();

            statusMessage = "Invalid staff ID.";

            continue;
        }

        // Attempt dismissal through the Facility system.
        if (facility.dismissStaff(staffId))
        {
            Sound::PlayAccept();

            successfulDismissal = true;

            statusMessage =
                "Staff member dismissed successfully!";
        }
        else
        {
            Sound::PlayReject();

            statusMessage =
                "Dismissal failed. Verify the staff ID and assignment status.";
        }
    }
}