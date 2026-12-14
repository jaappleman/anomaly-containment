// ============================================================
// AnomalyInterface.cpp
// Purpose: Implements anomaly-related player interactions,
//          registry presentation, artwork viewing, and
//          maintenance operations.
// ============================================================

// ======================== Includes ==========================

#include "AnomalyInterface.h"
#include "Facility.h"
#include "Helper.h"
#include "Subject.h"
#include "Sound.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>
#include <vector>

// ===================== Constructor ==========================

// Initialize the anomaly management interface.
AnomalyInterface::AnomalyInterface(Facility& facility)
    : facility(facility)
{
}

// ================= Anomaly Management =======================

// Display the paginated anomaly registry.
void AnomalyInterface::displayAnomalyRegistry()
{
    // Track the currently displayed page.
    int currentPage = 0;

    // Store validation feedback between page refreshes.
    bool invalidSelection = false;

    while (true)
    {
        // Clear the previous display and restore facility status.
        Helper::ClearRightPanel();

        facility.displayStatus();

        // Retrieve the total number of registry pages.
        const int totalPages = facility.getAnomalyPageCount();

        // Display the current page of registered anomalies.
        facility.displayAnomalies(12, currentPage);

        // Position navigation beneath the anomaly entries.
        short displayRow = Helper::GetCursorPosition().Y + 1;

        // Display the current page number.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "Page: "
            << currentPage + 1
            << " of "
            << totalPages;

        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "\tNothing escapes observation."
            << Helper::RESET;

        // Display previous-page navigation.
        Helper::MoveCursor(60, displayRow++);

        std::cout << " [1] Previous Page";

        if (currentPage == 0)
        {
            std::cout << Helper::ITALIC << " (None)" << Helper::RESET;
        }

        std::cout << " [2] Next Page";

        if (currentPage >= totalPages - 1)
        {
            std::cout << Helper::ITALIC << " (None)" << Helper::RESET;
        }

        std::cout << " [SPACE] Return";

        // Display the standard navigation divider.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::STEEL_BLUE
            << "===================================================================="
            << Helper::RESET;

        // Display validation feedback.
        if (invalidSelection)
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout << Helper::SCARLET
                << "Invalid selection or page unavailable."
                << Helper::RESET;
        }

        // Request a navigation command.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "Select an option: ";

        const int choice = Helper::ReadMenuChoice(true);

        invalidSelection = false;

        switch (choice)
        {
        case 0:
            // Return to the main facility interface.
            Sound::Play("Sounds/keypress.wav");

            Helper::ClearRightPanel();

            facility.displayStatus();

            return;

        case 1:
            // Navigate to the previous page.
            if (currentPage > 0)
            {
                currentPage--;

                Sound::Play("Sounds/pageturn.wav");
            }
            else
            {
                Sound::PlayReject();

                invalidSelection = true;
            }

            break;

        case 2:
            // Navigate to the next page.
            if (currentPage < totalPages - 1)
            {
                currentPage++;

                Sound::Play("Sounds/pageturn.wav");
            }
            else
            {
                Sound::PlayReject();

                invalidSelection = true;
            }

            break;

        default:
            // Reject invalid navigation commands.
            Sound::PlayReject();

            invalidSelection = true;

            break;
        }
    }
}

// ================= Artwork Presentation ======================

// Display the full artwork for a selected or newly acquired anomaly.
void AnomalyInterface::displayAnomalyArt(
    const std::string& anomalyID,
    bool newly_acquired,
    int starting_stability
)
{
    // Clear the entire console for full-screen artwork viewing.
    Helper::ClearConsoleWindow();

    // Play the anomaly artwork background music.
    Sound::PlayMusic("Sounds/anxiety.wav", true);
    Sound::SetMusicVolume(15);

    // Position the cursor at the beginning of the console.
    Helper::MoveCursor(0, 0);

    // Display the appropriate anomaly heading.
    std::cout << "==================================================";

    if (newly_acquired)
    {
        std::cout << Helper::EMERALD
            << " ANOMALY ACQUIRED ";
    }
    else
    {
        std::cout << Helper::STEEL_BLUE
            << " ANOMALY INFO ";
    }

    std::cout << Helper::RESET
        << "==================================================\n\n";

    // Display the complete anomaly artwork and dossier.
    Subject::displaySubject(anomalyID);

    // Restore the default console formatting.
    std::cout << Helper::RESET;

    // Display starting stability for newly acquired anomalies.
    if (newly_acquired && starting_stability >= 0)
    {
        std::cout << "\n\n"
            << Helper::EMERALD
            << "ANOMALY SUCCESSFULLY REGISTERED"
            << Helper::RESET
            << "\nStarting Stability: "
            << starting_stability << "%";
    }

    // Display the return prompt beneath the artwork.
    std::cout << "\n\nPress "
        << Helper::SCARLET
        << Helper::BLINK
        << "ENTER"
        << Helper::RESET
        << " to return to the facility...";

    // Wait for the player to acknowledge the artwork.
    Helper::PauseConsoleWindow(true);

    // Restore the background music assigned to the current facility day.
    Sound::PlayDailyMusic(facility.getCurrentDay());

    // Clear the artwork before restoring the main menu.
    Helper::ClearConsoleWindow();
}

// Display the collected anomaly viewer.
void AnomalyInterface::displayAnomalyViewer()
{
    // Define the right-hand panel position.
    constexpr short panelStart = 60;
    constexpr short panelTop = 12;

    // Retrieve the collected anomalies.
    const std::vector<Anomaly>& anomalies =
        facility.getAnomalies();

    // Check whether any anomalies have been collected.
    if (anomalies.empty())
    {
        Helper::MoveCursor(panelStart, panelTop);

        std::cout << "No collected anomalies available.";

        return;
    }

    // Create a temporary collection of non-owning anomaly pointers.
    std::vector<const Anomaly*> sortedAnomalies;

    sortedAnomalies.reserve(anomalies.size());

    // Store the address of each collected anomaly.
    for (const Anomaly& anomaly : anomalies)
    {
        sortedAnomalies.push_back(&anomaly);
    }

    // Sort the display collection by ascending anomaly ID.
    std::sort(
        sortedAnomalies.begin(),
        sortedAnomalies.end(),
        [](const Anomaly* first, const Anomaly* second)
        {
            return first->getAnomalyId() <
                second->getAnomalyId();
        }
    );

    // Store the validation message between selection attempts.
    bool invalidSelection = false;

    // Keep the viewer open until the player exits
    // or selects a collected anomaly.
    while (true)
    {
        // Initialize the current display row.
        short displayRow = panelTop;

        // Display the collected anomalies heading.
        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << "==========================================="
            << Helper::STEEL_BLUE
            << " COLLECTED ANOMALIES "
            << Helper::RESET
            << "====";

        // Leave a blank row beneath the heading.
        displayRow++;

        // Display collected anomalies in ascending designation order.
        for (const Anomaly* anomaly : sortedAnomalies)
        {
            // Retrieve the numeric anomaly ID.
            const int numericID = anomaly->getAnomalyId();

            // Generate the formatted anomaly designation.
            const std::string anomalyID =
                Helper::FormatAnomalyID(numericID);

            // Position each anomaly within the right panel.
            Helper::MoveCursor(panelStart, displayRow++);

            // Display the anomaly selection entry.
            std::cout << numericID << " - "
                << anomalyID << " - "
                << anomaly->getAnomalyName();
        }

        // Display the menu divider.
        Helper::MoveCursor(panelStart, ++displayRow);

        std::cout << "====================================================================";

        // Display the previous validation result, if necessary.
        if (invalidSelection)
        {
            Helper::MoveCursor(panelStart, ++displayRow);

            std::cout << Helper::SCARLET
                << "Anomaly not found in collected registry."
                << Helper::RESET;
        }

        // Position the selection prompt.
        Helper::MoveCursor(panelStart, displayRow + 2);

        std::cout << "Enter Anomaly ID to view (or SPACE to return): ";

        // Read alphanumeric input with Spacebar navigation enabled.
        std::string selectedID;

        if (!Helper::ReadMenuInput(selectedID, true))
        {
            return;
        }

        // Return to the main menu when SPACE or 0 is entered.
        if (selectedID == "0")
        {
            // Play confirmation audio for returning to the main menu.
            Sound::Play("Sounds/keypress.wav");

            return;
        }

        // Normalize the selected ID to uppercase.
        for (char& character : selectedID)
        {
            character = static_cast<char>(
                std::toupper(
                    static_cast<unsigned char>(character)));
        }

        // Allow numeric IDs without the AX prefix.
        if (selectedID.length() == 3 &&
            std::isdigit(static_cast<unsigned char>(selectedID[0])) &&
            std::isdigit(static_cast<unsigned char>(selectedID[1])) &&
            std::isdigit(static_cast<unsigned char>(selectedID[2])))
        {
            selectedID = "AX" + selectedID;
        }

        // Check whether the selected anomaly is collected.
        bool found = false;

        for (const Anomaly& anomaly : anomalies)
        {
            // Retrieve the numeric anomaly ID.
            const int numericID = anomaly.getAnomalyId();

            // Generate the formatted anomaly designation.
            const std::string currentID =
                Helper::FormatAnomalyID(numericID);

            // Generate the supported numeric selection formats.
            const std::string numberedSelection =
                std::to_string(numericID);

            const std::string numericSelection =
                currentID.substr(2);

            // Accept the numbered selection, full AX ID,
            // or three-digit numeric ID.
            if (selectedID == numberedSelection ||
                selectedID == currentID ||
                selectedID == numericSelection)
            {
                selectedID = currentID;
                found = true;
                break;
            }
        }

        // Keep the viewer open when the selection is invalid.
        if (!found)
        {
            // Play failure audio for an invalid anomaly selection.
            Sound::PlayReject();

            invalidSelection = true;
            continue;
        }

        // Play dedicated artwork opening audio.
        Sound::Play("Sounds/opendisplay.wav");

        displayAnomalyArt(selectedID);

        return;
    }
}

// ================= Anomaly Maintenance =======================

// Allow the player to perform anomaly maintenance.
void AnomalyInterface::performAnomalyMaintenance()
{
    // Track the currently displayed anomaly page.
    int currentPage = 0;

    // Store maintenance and validation feedback between refreshes.
    std::string statusMessage;
    bool successfulMaintenance = false;

    // Define the amount of stability restored by maintenance.
    constexpr int repairAmount = 25;

    // Keep the maintenance interface open until the player returns.
    while (true)
    {
        // Clear the previous display.
        Helper::ClearRightPanel();

        // Display current facility resources.
        facility.displayStatus();

        // Retrieve the total number of anomaly pages.
        const int totalPages = facility.getAnomalyPageCount();

        // Display the current page of registered anomalies.
        facility.displayAnomalies(12, currentPage);

        // Position navigation beneath the anomaly entries.
        short displayRow = Helper::GetCursorPosition().Y + 1;

        // Display the current page number.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "Page: "
            << currentPage + 1
            << " of "
            << totalPages;

        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "\tContainment precedes comprehension."
            << Helper::RESET;

        // Display previous-page navigation.
        Helper::MoveCursor(60, displayRow++);

        std::cout << " [P] Previous Page";

        if (currentPage == 0)
        {
            std::cout << Helper::ITALIC << " (None)" << Helper::RESET;
        }

        std::cout << " [N] Next Page";

        if (currentPage >= totalPages - 1)
        {
            std::cout << Helper::ITALIC << " (None)" << Helper::RESET;
        }

        std::cout << " [SPACE] Return";

        // Display the standard navigation divider.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::STEEL_BLUE
            << "===================================================================="
            << Helper::RESET;

        // Display the previous maintenance or validation result.
        if (!statusMessage.empty())
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout
                << (successfulMaintenance
                    ? Helper::EMERALD
                    : Helper::SCARLET)
                << statusMessage
                << Helper::RESET;
        }

        // Request an anomaly ID or navigation command.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "Enter Anomaly ID or navigation command: ";

        std::string input;

        // Read input with Spacebar navigation enabled.
        if (!Helper::ReadMenuInput(input, true))
        {
            return;
        }

        // Reset feedback before processing the next command.
        statusMessage.clear();
        successfulMaintenance = false;

        // Return to the main facility interface.
        if (input == "0")
        {
            Sound::Play("Sounds/keypress.wav");

            Helper::ClearRightPanel();

            facility.displayStatus();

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

        // Validate and convert the selected anomaly ID.
        int anomalyId = 0;

        if (!Helper::TryParseInteger(input, anomalyId) ||
            anomalyId < 1)
        {
            Sound::PlayReject();

            statusMessage = "Invalid anomaly ID input.";

            continue;
        }

        // Attempt maintenance through the Facility system.
        if (facility.performAnomalyMaintenance(
            anomalyId, repairAmount))
        {
            // Play dedicated anomaly maintenance audio.
            Sound::Play("Sounds/cute.wav");

            successfulMaintenance = true;

            statusMessage =
                "Maintenance completed successfully!";
        }
        else
        {
            // Play failure audio for unsuccessful maintenance.
            Sound::PlayReject();

            statusMessage =
                "Maintenance failed. Verify the anomaly ID and facility resources.";
        }
    }
}