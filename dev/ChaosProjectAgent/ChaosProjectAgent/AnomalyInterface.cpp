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

#include <iostream>
#include <string>
#include <vector>
#include <cctype>

// ===================== Constructor ==========================

// Initialize the anomaly management interface.
AnomalyInterface::AnomalyInterface(Facility& facility)
    : facility(facility)
{
}

// ================= Anomaly Management =======================

// Display the anomaly registry.
void AnomalyInterface::displayAnomalyRegistry()
{
    facility.displayAnomalies();
}

// ================= Artwork Presentation ======================

// Display the full artwork for a selected anomaly.
void AnomalyInterface::displayAnomalyArt(const std::string& anomalyID)
{
    // Clear the entire console for full-screen artwork viewing.
    Helper::ClearConsoleWindow();

    // Position the cursor at the beginning of the console.
    Helper::MoveCursor(0, 0);

    // Display the anomaly information heading.
    std::cout << "=================================================="
        << Helper::STEEL_BLUE
        << " ANOMALY INFO "
        << Helper::RESET
        << "==================================================\n\n";

    // Display the complete anomaly artwork and dossier.
    Subject::displaySubject(anomalyID);

    // Restore the default console formatting.
    std::cout << Helper::RESET;

    // Display the return prompt beneath the artwork.
    std::cout << "\n\nPress "
        << Helper::SCARLET
        << Helper::BLINK
        << "ENTER"
        << Helper::RESET
        << " to return to the facility...";

    // Wait for the player to acknowledge the artwork.
    Helper::PauseConsoleWindow(true);

    // Clear the artwork before restoring the main menu.
    Helper::ClearConsoleWindow();
}

// Display the collected anomaly viewer.
void AnomalyInterface::displayAnomalyViewer()
{
    // Define the right-hand panel position.
    constexpr short panelStart = 60;
    constexpr short panelTop = 14;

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

        // Display collected anomalies with selection numbers.
        for (const Anomaly& anomaly : anomalies)
        {
            // Retrieve the numeric anomaly ID.
            const int numericID = anomaly.getAnomalyId();

            // Generate the formatted anomaly designation.
            const std::string anomalyID =
                Helper::FormatAnomalyID(numericID);

            // Position each anomaly within the right panel.
            Helper::MoveCursor(panelStart, displayRow++);

            // Display the anomaly selection entry.
            std::cout << numericID << " - "
                << anomalyID << " - "
                << anomaly.getAnomalyName();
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

        std::cout << "Enter Anomaly ID to view (or 0 to return): ";

        std::string selectedID;
        std::getline(std::cin, selectedID);

        // Return to the main menu.
        if (selectedID == "0")
        {
            // Play confirmation audio for returning to the main menu.
            Sound::PlayAccept();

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
    // Display the anomalies so the player can choose one.
    facility.displayAnomalies();

    // Retrieve the current cursor position after displaying the registry.
    COORD anomalyPanelPosition = Helper::GetCursorPosition();

    // Position the maintenance prompt beneath the anomaly registry.
    Helper::MoveCursor(60, anomalyPanelPosition.Y + 1);

    std::cout << "Enter the ID of the anomaly to maintain: ";

    // Collect the selected anomaly ID.
    int anomalyId = Helper::ReadMenuChoice();

    if (anomalyId == -1)
    {
        // Play failure audio for invalid anomaly ID input.
        Sound::PlayReject();

        // Retrieve the current panel position.
        COORD errorPosition = Helper::GetCursorPosition();

        // Display the validation message beneath the prompt.
        Helper::MoveCursor(60, errorPosition.Y);

        std::cout << Helper::SCARLET
            << "Invalid anomaly ID input."
            << Helper::RESET;

        return;
    }

    // Set the amount of stability restored by maintenance.
    const int repairAmount = 25;

    // Attempt maintenance through the Facility system.
    if (facility.performAnomalyMaintenance(anomalyId, repairAmount))
    {
        // Play dedicated anomaly maintenance audio.
        Sound::Play("Sounds/cute.wav");

        // Display the successful maintenance result.
        COORD resultPosition = Helper::GetCursorPosition();
        Helper::MoveCursor(60, resultPosition.Y + 1);

        std::cout << Helper::EMERALD
            << "Maintenance completed successfully!"
            << Helper::RESET;
    }
    else
    {
        // Play failure audio for unsuccessful maintenance.
        Sound::PlayReject();

        // Display the maintenance failure result.
        COORD resultPosition = Helper::GetCursorPosition();
        Helper::MoveCursor(60, resultPosition.Y + 1);

        std::cout << Helper::SCARLET
            << "Maintenance failed. Verify the anomaly ID and facility resources."
            << Helper::RESET;
    }

    // Clear the maintenance interaction before displaying updated information.
    Helper::ClearRightPanel();

    // Display updated facility statistics.
    facility.displayStatus();

    // Display the updated anomaly registry beneath facility status.
    facility.displayAnomalies(14);
}
