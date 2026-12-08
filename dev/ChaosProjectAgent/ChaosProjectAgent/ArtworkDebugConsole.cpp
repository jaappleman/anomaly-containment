// ============================================================
// ArtworkDebugConsole.cpp
// Purpose: Implements the developer artwork testing interface,
//          archive navigation, and artwork rendering.
// ============================================================

// ======================== Includes ==========================

#include "ArtworkDebugConsole.h"
#include "AnomalyDatabase.h"
#include "Helper.h"
#include "Subject.h"
#include "Sound.h"

#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <conio.h>

// ===================== Debug Interface ======================

// ================== Anomaly Debug Mode ========================

// Display artwork from the full master anomaly catalog.
void ArtworkDebugConsole::run()
{
    // Initialize the master anomaly catalog.
    AnomalyDatabase anomalyDatabase;
    anomalyDatabase.initializeCatalog();

    // Retrieve the complete anomaly catalog.
    const std::vector<Anomaly>& catalog =
        anomalyDatabase.getCatalog();

    // Define the number of anomalies displayed per page.
    constexpr int anomaliesPerPage = 10;

    // Track the current archive page.
    int currentPage = 0;

    // Calculate the total number of archive pages.
    int totalPages =
        (static_cast<int>(catalog.size()) + anomaliesPerPage - 1)
        / anomaliesPerPage;

    // Ensure at least one page exists.
    if (totalPages == 0)
    {
        totalPages = 1;
    }

    // Store the input validation message.
    std::string validationMessage;

    // Keep the debug console open until the player exits.
    while (true)
    {
        // Clear the entire console.
        Helper::ClearConsoleWindow();

        // Position the cursor at the beginning of the console.
        Helper::MoveCursor(0, 0);

        // Display the debug console heading.
        std::cout << Helper::ORANGE
            << "================ ANOMALY ARTWORK DEBUG CONSOLE ===="
            << Helper::RESET
            << "\n\n";

        // Display the archive authorization status.
        std::cout << Helper::ORANGE
            << "ACCESS GRANTED // MASTER CATALOG"
            << Helper::RESET
            << "\n\n";

        // Display the total number of catalog entries.
        std::cout << "Registered Archive Entries: "
            << catalog.size()
            << "\n";

        // Display the current archive page.
        std::cout << "Page: "
            << currentPage + 1
            << " / "
            << totalPages
            << "\n\n";

        // Calculate the first entry on the current page.
        int startIndex = currentPage * anomaliesPerPage;

        // Calculate the ending entry on the current page.
        int endIndex = startIndex + anomaliesPerPage;

        // Prevent the ending index from exceeding the catalog.
        if (endIndex > static_cast<int>(catalog.size()))
        {
            endIndex = static_cast<int>(catalog.size());
        }

        // Display the anomalies on the current page.
        for (int i = startIndex; i < endIndex; i++)
        {
            // Retrieve the current anomaly.
            const Anomaly& anomaly = catalog[i];

            // Display the formatted anomaly ID and name.
            std::cout << "["
                << Helper::FormatAnomalyID(anomaly.getAnomalyId())
                << "] "
                << anomaly.getAnomalyName()
                << "\n";
        }

        // Display the archive navigation options.
        std::cout << Helper::ORANGE << "\n"
            << "===================================================\n"
            << "[P] Previous Page\n"
            << "[N] Next Page\n"
            << "[Q] Return to Facility\n"
            << "===================================================\n\n" << Helper::ORANGE;

        // Display any input validation message.
        if (!validationMessage.empty())
        {
            std::cout << Helper::SCARLET
                << validationMessage
                << Helper::RESET
                << "\n\n";

            // Clear the previous validation message.
            validationMessage.clear();
        }

        // Display the anomaly selection prompt.
        std::cout << "Enter Anomaly ID: ";

        // Retrieve the player's input.
        std::string input;

        if (!std::getline(std::cin, input))
        {
            return;
        }

        // Return to the main facility menu.
        if (input == "Q" || input == "q")
        {
            // Play confirmation audio for returning to the facility.
            Sound::PlayAccept();

            return;
        }

        // Navigate to the previous archive page.
        if (input == "P" || input == "p")
        {
            // Verify that a previous page exists.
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

                validationMessage =
                    "Already displaying the first page.";
            }

            continue;
        }

        // Navigate to the next archive page.
        if (input == "N" || input == "n")
        {
            // Verify that another page exists.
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

                validationMessage =
                    "Already displaying the final page.";
            }

            continue;
        }

        // Convert the input to uppercase.
        for (char& character : input)
        {
            character = static_cast<char>(
                std::toupper(
                    static_cast<unsigned char>(character)));
        }

        // Remove the AX prefix if one was entered.
        if (input.substr(0, 2) == "AX")
        {
            input.erase(0, 2);
        }

        // Store the selected numeric anomaly ID.
        int selectedId = 0;

        // Validate the numeric anomaly ID.
        // Preserve the rejection of trailing whitespace.
        if (input.empty() ||
            std::isspace(static_cast<unsigned char>(input.back())) ||
            !Helper::TryParseInteger(input, selectedId))
        {
            // Play failure audio for invalid anomaly ID input.
            Sound::PlayReject();

            validationMessage = "Invalid anomaly ID.";

            continue;
        }

        // Retrieve the selected anomaly from the master catalog.
        const Anomaly* selectedAnomaly =
            anomalyDatabase.getAnomalyById(selectedId);

        // Verify that the selected anomaly exists.
        if (selectedAnomaly == nullptr)
        {
            // Play failure audio when the anomaly does not exist.
            Sound::PlayReject();

            validationMessage =
                "Anomaly not found in the master catalog.";

            continue;
        }

        // Play dedicated artwork opening audio.
        Sound::Play("Sounds/opendisplay.wav");

        // Generate the formatted anomaly identifier.
        const std::string formattedId =
            Helper::FormatAnomalyID(selectedId);

        // Clear the entire archive selection interface.
        Helper::ClearConsoleWindow();

        // Position the cursor at the beginning of the console.
        Helper::MoveCursor(0, 0);

        // Display the artwork viewer heading.
        std::cout << Helper::ORANGE
            << "====================================== DEV ANOMALY ARTWORK VIEWER ===="
            << Helper::RESET
            << "\n\n";

        // Display the selected anomaly's identity.
        std::cout << "[" << formattedId << "] "
            << selectedAnomaly->getAnomalyName()
            << "\n\n";

        // Display the original anomaly artwork directly.
        // Allow the console to handle natural scrolling.
        Subject::displaySubject(formattedId);

        // Restore the default console formatting.
        std::cout << Helper::RESET;

        // Display the return prompt beneath the artwork.
        std::cout << "\n\nPress "
            << Helper::SCARLET
            << Helper::BLINK
            << "ANY KEY"
            << Helper::RESET
            << " to return to the archive..."
            << std::flush;

        // Wait for any keypress without displaying it.
        int key = _getch();

        // Consume the second key code for extended keys.
        if (key == 0 || key == 224)
        {
            _getch();
        }

        // Return to the beginning of the debug console loop.
        // The console will be cleared and the archive reloaded.
    }
}