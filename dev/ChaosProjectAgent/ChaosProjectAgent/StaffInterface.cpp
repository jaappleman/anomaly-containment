// ============================================================
// StaffInterface.cpp
// Purpose: Implements staff-related player interactions,
//          recruitment, dismissal, and roster presentation.
// ============================================================

// ======================== Includes ==========================

#include "StaffInterface.h"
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

#include <iostream>
#include <string>
#include <memory>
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
            Helper::GetCursorPosition().Y + 2;

        // Display the current page and total page count.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "Page: "
            << currentPage + 1
            << " of "
            << totalPages;

        displayRow++;

        // Display previous page navigation.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "[1] Previous Page";

        if (currentPage == 0)
        {
            std::cout << " (Unavailable)";
        }

        // Display next page navigation.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "[2] Next Page";

        if (currentPage >= totalPages - 1)
        {
            std::cout << " (Unavailable)";
        }

        // Display the return option.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "[0] Return";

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
        const int choice = Helper::ReadMenuChoice();

        // Reset the validation state.
        invalidSelection = false;

        switch (choice)
        {
        case 0:
            // Play confirmation audio for returning.
            Sound::PlayAccept();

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
    std::cout << "1. Researcher (200 Credits)";

    Helper::MoveCursor(60, displayRow++);
    std::cout << "2. Technician (150 Credits)";

    Helper::MoveCursor(60, displayRow++);
    std::cout << "3. Containment Specialist (200 Credits)";

    Helper::MoveCursor(60, displayRow++);
    std::cout << "4. Security Officer (200 Credits)";

    Helper::MoveCursor(60, displayRow++);
    std::cout << "5. Medical Officer (250 Credits)";

    Helper::MoveCursor(60, displayRow++);
    std::cout << "6. Mission Specialist (300 Credits)";

    Helper::MoveCursor(60, displayRow++);
    std::cout << "====================================================================";

    // Request the specialization selection.
    Helper::MoveCursor(60, displayRow);
    std::cout << "Select a specialization: ";

    int choice = Helper::ReadMenuChoice();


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
    std::cout << "Enter the staff member's name: ";

    // Collect the staff member's name.
    if (!std::getline(std::cin, staffName) || staffName.empty())
    {
        // Play failure audio for invalid staff name input.
        Sound::PlayReject();

        // Display the invalid name message in the right-hand panel.
        // Clear the name prompt from the right-hand panel.
        Helper::MoveCursor(60, displayRow + 1);
        std::cout << std::string(119, ' ');

        // Display the invalid name message on the cleared row.
        Helper::MoveCursor(60, displayRow + 1);

        std::cout << Helper::SCARLET
            << "Invalid staff name."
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
    // Display the dismissal heading in the right-hand panel.
    Helper::MoveCursor(60, 0);

    std::cout << "==============================================="
        << Helper::STEEL_BLUE
        << " STAFF DISMISSAL "
        << Helper::RESET
        << "====";

    // Display the interactive, paginated staff roster.
    displayStaffRoster();

    // Request the staff ID above the roster.
    Helper::MoveCursor(60, 12);
    std::cout << "Enter the ID of the staff member to dismiss: ";

    // Collect the selected staff ID.
    int staffId = Helper::ReadMenuChoice();

    if (staffId < 1)
    {
        // Play failure audio for invalid staff ID input.
        Sound::PlayReject();

        // Display the validation message beneath the prompt.
        Helper::MoveCursor(60, 13);

        std::cout << Helper::SCARLET
            << "Invalid staff ID."
            << Helper::RESET;

        return;
    }

    // Attempt to dismiss the selected staff member.
    if (facility.dismissStaff(staffId))
    {
        // Play confirmation audio for successful dismissal.
        Sound::PlayAccept();

        Helper::MoveCursor(60, 13);

        std::cout << Helper::EMERALD
            << "Staff member dismissed successfully!"
            << Helper::RESET;
    }
    else
    {
        // Play failure audio for unsuccessful dismissal.
        Sound::PlayReject();

        Helper::MoveCursor(60, 13);

        std::cout << Helper::SCARLET
            << "Dismissal failed. Verify the staff ID and assignment status."
            << Helper::RESET;
    }

    // Display updated facility status.
    facility.displayStatus();

    // Display the interactive, paginated staff roster.
    displayStaffRoster();
}

