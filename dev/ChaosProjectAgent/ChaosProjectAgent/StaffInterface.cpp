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

// ===================== Constructor ==========================

// Initialize the staff management interface.
StaffInterface::StaffInterface(Facility& facility)
    : facility(facility)
{
}

// ================= Staff Management =========================

// Display and navigate the facility staff roster.
void StaffInterface::displayStaffRoster(
    const std::string& status_message
)
{
    // Begin on the first roster page.
    int currentPage = 0;

    // Track invalid navigation selections.
    bool invalidSelection = false;

    // Keep the roster open until the player returns.
    while (true)
    {
        // Retrieve the total number of available pages.
        const int totalPages =
            facility.getStaffRosterPageCount();

        // Display the currently selected roster page.
        facility.displayStaffRoster(currentPage);

        // Preserve the cursor position beneath the rendered roster.
        const auto rosterEndPosition =
            Helper::GetCursorPosition();

        // Display contextual feedback above the roster when provided.
        if (!status_message.empty())
        {
            Helper::MoveCursor(60, 12);

            std::cout << Helper::EMERALD
                << status_message
                << Helper::RESET;
        }

        // Restore the cursor position for roster navigation.
        Helper::MoveCursor(
            rosterEndPosition.X,
            rosterEndPosition.Y
        );

        // Position navigation beneath the displayed roster.
        short displayRow =
            Helper::GetCursorPosition().Y + 0;

        // Display the Foundation's personnel doctrine.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "Page: "
            << currentPage + 1
            << " of "
            << totalPages;
        
        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "\tIndividuals serve. The institution endures."
            << Helper::RESET;

        // Display previous page navigation.
        Helper::MoveCursor(60, displayRow++);

        std::cout << " [1] Previous Page";

        if (currentPage == 0)
        {
            std::cout << " (None)";
        }

        std::cout << " [2] Next Page";

        if (currentPage >= totalPages - 1)
        {
            std::cout << " (None)";
        }

        std::cout << " [SPACE] Return";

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
                << "Invalid selection or page unavailable."
                << Helper::RESET;
        }

        // Position the navigation prompt.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "Select an option: ";

        // Read and validate the player's selection.
        const int choice = Helper::ReadMenuChoice(true);

        // Reset the validation state.
        invalidSelection = false;

        switch (choice)
        {
        case 0:
            // Play dedicated return navigation audio.
            Sound::Play("Sounds/keypress.wav");

            return;

        case 1:
            // Navigate to the previous page.
            if (currentPage > 0)
            {
                currentPage--;

                // Play page navigation audio.
                Sound::Play("Sounds/pageturn.wav");
            }
            else
            {
                // Play failure audio when the previous page is unavailable.
                Sound::PlayReject();

                invalidSelection = true;
            }

            break;

        case 2:
            // Navigate to the next page.
            if (currentPage < totalPages - 1)
            {
                currentPage++;

                // Play page navigation audio.
                Sound::Play("Sounds/pageturn.wav");
            }
            else
            {
                // Play failure audio when the next page is unavailable.
                Sound::PlayReject();

                invalidSelection = true;
            }

            break;

        default:
            // Play failure audio for invalid navigation input.
            Sound::PlayReject();

            invalidSelection = true;
            break;
        }
    }
}

// Allow the player to recruit a new staff member.
void StaffInterface::hireStaff()
{
    // Track the current row in the right-hand panel.
    short displayRow = 0;

    // Display the recruitment heading.
    Helper::MoveCursor(60, displayRow++);

    std::cout << "============================================="
        << Helper::STEEL_BLUE
        << " STAFF RECRUITMENT "
        << Helper::RESET
        << "====";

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

        // Display the invalid selection message in the right-hand panel.
        Helper::MoveCursor(60, displayRow + 1);

        std::cout << Helper::SCARLET
            << "Invalid specialization selection."
            << Helper::RESET;

        return;
    }

    // Play confirmation audio for a valid specialization.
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

        Helper::MoveCursor(60, displayRow + 1);
        std::cout << Helper::EMERALD
            << "Staff member hired successfully!"
            << Helper::RESET;
    }
    else
    {
        // Play failure audio for unsuccessful recruitment.
        Sound::PlayReject();

        Helper::MoveCursor(60, displayRow + 1);
        std::cout << Helper::SCARLET
            << "Hiring failed. Check available credits."
            << Helper::RESET;
    }

    // Clear the recruitment interface before displaying updated information.
    Helper::ClearRightPanel();

    // Display updated facility status.
    facility.displayStatus();

    // Display the interactive, paginated staff roster.
    displayStaffRoster();
}

// Allow the player to dismiss an available staff member.
void StaffInterface::dismissStaff()
{
    // Begin on the first roster page.
    int currentPage = 0;

    // Store validation and dismissal feedback.
    std::string statusMessage;
    bool successfulDismissal = false;

    // Keep the dismissal interface open until the player returns.
    while (true)
    {
        // Retrieve the total number of available pages.
        const int totalPages =
            facility.getStaffRosterPageCount();

        // Keep the current page valid after dismissing staff.
        if (currentPage >= totalPages)
        {
            currentPage = totalPages - 1;
        }

        if (currentPage < 0)
        {
            currentPage = 0;
        }

        // Clear the previous interface.
        Helper::ClearRightPanel();

        // Display the dismissal heading.
        Helper::MoveCursor(60, 0);

        std::cout << "==============================================="
            << Helper::STEEL_BLUE
            << " STAFF DISMISSAL "
            << Helper::RESET
            << "====";

        // Display the current roster page.
        facility.displayStaffRoster(currentPage);

        // Preserve the cursor position beneath the roster.
        short displayRow = Helper::GetCursorPosition().Y;

        // Display contextual feedback when available.
        if (!statusMessage.empty())
        {
            Helper::MoveCursor(60, 12);

            std::cout
                << (successfulDismissal
                    ? Helper::EMERALD
                    : Helper::SCARLET)
                << statusMessage
                << Helper::RESET;
        }

        // Display the current page number.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "Page: "
            << currentPage + 1
            << " of "
            << totalPages;

        // Display previous page navigation.
        Helper::MoveCursor(60, displayRow++);

        std::cout << " [P] Previous Page";

        if (currentPage == 0)
        {
            std::cout << " (None)";
        }

        std::cout << " [N] Next Page";

        if (currentPage >= totalPages - 1)
        {
            std::cout << " (None)";
        }

        std::cout << " [SPACE] Return";

        // Display the navigation divider.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::STEEL_BLUE
            << "===================================================================="
            << Helper::RESET;

        // Display the selection prompt.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "Enter Staff ID or navigation command: ";

        // Read numeric or alphabetic input.
        std::string input;

        if (!Helper::ReadMenuInput(input, true))
        {
            return;
        }

        // Reset previous feedback.
        statusMessage.clear();
        successfulDismissal = false;

        // Return when SPACE or 0 is entered.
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

                statusMessage = "Previous page unavailable.";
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

                statusMessage = "Next page unavailable.";
            }

            continue;
        }

        // Store the selected staff ID.
        int staffId = 0;

        // Validate the numeric staff ID.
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
