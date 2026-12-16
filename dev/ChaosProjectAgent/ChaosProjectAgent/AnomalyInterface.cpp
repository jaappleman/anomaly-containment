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

    // Define the number of anomalies displayed per page.
    constexpr int anomaliesPerPage = 10;

    // Begin on the first page.
    int currentPage = 0;

    // Store validation feedback between selection attempts.
    std::string validationMessage;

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

    // Keep the viewer open until the player exits
    // or selects a collected anomaly.
    while (true)
    {
        // Clear the previous page and restore facility statistics.
        Helper::ClearRightPanel();
        facility.displayStatus();

        // Calculate the current pagination boundaries.
        const Helper::PaginationInfo pagination =
            Helper::CalculatePagination(
                static_cast<int>(sortedAnomalies.size()),
                anomaliesPerPage,
                currentPage
            );

        // Synchronize the current page with the validated page.
        currentPage = pagination.currentPage;

        // Initialize the current display row.
        short displayRow = panelTop;

        // Display the collected anomalies heading.
        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << "==========================================="
            << Helper::STEEL_BLUE
            << " COLLECTED ANOMALIES "
            << Helper::RESET
            << "====";

        // Display the Foundation's observation doctrine.
        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "Nothing escapes observation."
            << Helper::RESET;

        // Leave a blank row beneath the heading.
        displayRow++;

        // Display the total number of collected anomalies.
        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::CYAN
            << "COLLECTED ANOMALIES"
            << Helper::RESET
            << " | Total: "
            << sortedAnomalies.size();

        // Display anomalies belonging to the current page.
        for (int i = pagination.startIndex;
            i < pagination.endIndex;
            ++i)
        {
            const Anomaly* anomaly = sortedAnomalies[i];

            // Retrieve the numeric anomaly ID.
            const int numericID = anomaly->getAnomalyId();

            // Generate the formatted anomaly designation.
            const std::string anomalyID =
                Helper::FormatAnomalyID(numericID);

            // Position each anomaly within the right panel.
            Helper::MoveCursor(panelStart, displayRow++);

            // Display the anomaly selection entry.
            std::cout << Helper::ICE_BLUE
                << anomalyID
                << Helper::RESET
                << " | "
                << anomaly->getAnomalyName();
        }

        // Leave a blank row before pagination controls.
        displayRow++;

        // Display shared pagination navigation.
        Helper::DisplayPaginationNavigation(
            pagination,
            panelStart,
            displayRow
        );

        // Display contextual validation feedback.
        if (!validationMessage.empty())
        {
            Helper::MoveCursor(panelStart, displayRow++);

            std::cout << Helper::SCARLET
                << validationMessage
                << Helper::RESET;
        }

        // Position the selection prompt.
        Helper::MoveCursor(panelStart, ++displayRow);

        std::cout << "Enter Anomaly ID to view: ";

        // Read alphanumeric input with Spacebar navigation enabled.
        std::string selectedID;

        if (!Helper::ReadMenuInput(selectedID, true))
        {
            return;
        }

        // Reset previous validation feedback.
        validationMessage.clear();

        // Return to the main menu when SPACE or 0 is entered.
        if (selectedID == "0")
        {
            Sound::Play("Sounds/keypress.wav");

            return;
        }

        // Process shared pagination navigation.
        const Helper::PaginationResult navigationResult =
            Helper::ProcessPaginationInput(
                selectedID,
                currentPage,
                pagination.totalPages
            );

        // Refresh the display after changing pages.
        if (navigationResult ==
            Helper::PaginationResult::PageChanged)
        {
            Sound::Play("Sounds/pageturn.wav");

            continue;
        }

        // Reject navigation beyond the available pages.
        if (navigationResult ==
            Helper::PaginationResult::BoundaryReached)
        {
            Sound::PlayReject();

            validationMessage =
                "No additional pages available in that direction.";

            continue;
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

        // Search the entire collected registry,
        // regardless of the currently displayed page.
        for (const Anomaly& anomaly : anomalies)
        {
            const int numericID = anomaly.getAnomalyId();

            const std::string currentID =
                Helper::FormatAnomalyID(numericID);

            const std::string numberedSelection =
                std::to_string(numericID);

            const std::string numericSelection =
                currentID.substr(2);

            // Accept all supported anomaly ID formats.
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
            Sound::PlayReject();

            validationMessage =
                "Anomaly not found in collected registry.";

            continue;
        }

        // Play dedicated artwork opening audio.
        Sound::Play("Sounds/opendisplay.wav");

        displayAnomalyArt(selectedID);

        return;
    }
}

// ================= Anomaly Maintenance =======================

// Allow the player to monitor registered anomalies
// and perform containment maintenance.
void AnomalyInterface::performAnomalyMaintenance()
{
    constexpr int anomaliesPerPage = 10;
    constexpr int repairAmount = 25;

    // Track pagination and contextual feedback.
    int currentPage = 0;
    std::string statusMessage;
    bool successfulMaintenance = false;

    // Keep the maintenance interface open until the player returns.
    while (true)
    {
        // Retrieve the registered anomalies.
        const std::vector<Anomaly>& anomalies =
            facility.getAnomalies();

        // Create a temporary collection of non-owning anomaly pointers.
        std::vector<const Anomaly*> sortedAnomalies;

        sortedAnomalies.reserve(anomalies.size());

        for (const Anomaly& anomaly : anomalies)
        {
            sortedAnomalies.push_back(&anomaly);
        }

        // Sort anomalies by ascending designation.
        std::sort(
            sortedAnomalies.begin(),
            sortedAnomalies.end(),
            [](const Anomaly* first, const Anomaly* second)
            {
                return first->getAnomalyId() <
                    second->getAnomalyId();
            }
        );

        // Calculate standardized pagination.
        const Helper::PaginationInfo pagination =
            Helper::CalculatePagination(
                static_cast<int>(sortedAnomalies.size()),
                anomaliesPerPage,
                currentPage
            );

        currentPage = pagination.currentPage;

        // Clear the previous interface and restore facility status.
        Helper::ClearRightPanel();

        facility.displayStatus();

        short displayRow = 12;

        // Display the anomaly management heading.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "==========================================="
            << Helper::STEEL_BLUE
            << " ANOMALY MANAGEMENT "
            << Helper::RESET
            << "====";

        // Display the Foundation's containment doctrine.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "Containment precedes comprehension."
            << Helper::RESET;

        displayRow++;

        // Display maintenance information.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "Maintenance Cost: 50 Credits | 10 Power";

        Helper::MoveCursor(60, displayRow++);

        std::cout << "Stability Restoration: "
            << Helper::EMERALD
            << "+" << repairAmount << "%"
            << Helper::RESET
            << " (Maximum 100%)";

        displayRow++;

        // Display the registered anomaly count.
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::CYAN
            << "REGISTERED ANOMALIES"
            << Helper::RESET
            << " | Total: "
            << sortedAnomalies.size();

        // Handle an empty anomaly registry.
        if (sortedAnomalies.empty())
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout << "No registered anomalies.";
        }

        // Display anomalies on the current page.
        for (int i = pagination.startIndex;
            i < pagination.endIndex;
            i++)
        {
            const Anomaly* anomaly = sortedAnomalies[i];

            const int stability =
                anomaly->getStability();

            // Determine the appropriate containment status color.
            const std::string stabilityColor =
                stability >= 70
                ? Helper::EMERALD
                : stability > 30
                ? Helper::AMBER
                : Helper::SCARLET;

            // Display the condensed anomaly entry.
            Helper::MoveCursor(60, displayRow++);

            std::cout << Helper::ICE_BLUE
                << Helper::FormatAnomalyID(
                    anomaly->getAnomalyId())
                << Helper::RESET
                << " | "
                << anomaly->getAnomalyName()
                << " | Stability: "
                << stabilityColor
                << stability << "%"
                << " | "
                << anomaly->getStatus()
                << Helper::RESET;
        }

        displayRow++;

        // Display standardized pagination navigation.
        Helper::DisplayPaginationNavigation(
            pagination,
            60,
            displayRow
        );

        // Display maintenance or validation feedback.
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

        // Display the maintenance selection prompt.
        Helper::MoveCursor(60, ++displayRow);

        std::cout << "Select Anomaly ID to perform maintenance: ";

        std::string input;

        if (!Helper::ReadMenuInput(input, true))
        {
            return;
        }

        // Reset previous feedback.
        statusMessage.clear();
        successfulMaintenance = false;

        // Handle return navigation.
        if (input == "0")
        {
            Sound::Play("Sounds/keypress.wav");

            Helper::ClearRightPanel();

            facility.displayStatus();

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

        // Normalize the anomaly designation to uppercase.
        for (char& character : input)
        {
            character = static_cast<char>(
                std::toupper(
                    static_cast<unsigned char>(character)));
        }

        // Allow formatted AX designations.
        if (input.length() == 5 &&
            input.substr(0, 2) == "AX")
        {
            input = input.substr(2);
        }

        // Validate the selected anomaly ID.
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
            Sound::PlayReject();

            statusMessage =
                "Maintenance failed. Verify the anomaly ID and facility resources.";
        }
    }
}