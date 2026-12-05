

#include "Game.h"
#include "Researcher.h"
#include "Technician.h"
#include "ContainmentSpecialist.h"
#include "SecurityOfficer.h"
#include "MedicalOfficer.h"
#include "MissionSpecialist.h"
#include "Helper.h"
#include "Subject.h"
#include "SubjectIcon.h"
#include "AnomalyDatabase.h"
#include "StaffSkillGenerator.h"
#include <sstream>
#include <algorithm>
#include <cctype>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <iomanip>
#include <conio.h>


// ============================================================
// Game.cpp
// Purpose: Implements the main game loop, menu navigation,
//          player interactions, staff management, anomaly
//          maintenance, and facility upgrades.
// ============================================================

// ================= Internal Helper Functions ================

namespace
{
    // Reserved return codes for hidden console commands.
    constexpr int SECRET_CONSOLE_CODE = -20001;
    constexpr int ASPHODEL_UNLOCK_CODE = -20002;
    constexpr int ARTWORK_DEBUG_CODE = -20003;

    // Read and validate an integer menu choice.
    int getMenuChoice()
    {
        std::string input;

        if (!std::getline(std::cin, input))
        {
            return 11;
        }

        // Check for the secret console activation phrase.
        if (Helper::IsSecretCommand(input))
        {
            return SECRET_CONSOLE_CODE;
        }

        // Check for the secret Asphodel unlock phrase.
        if (Helper::IsAsphodelCommand(input))
        {
            return ASPHODEL_UNLOCK_CODE;
        }

        // Check for the secret artwork debug activation phrase.
        if (Helper::IsArtworkDebugCommand(input))
        {
            return ARTWORK_DEBUG_CODE;
        }

        try
        {
            size_t position = 0;
            int choice = std::stoi(input, &position);

            while (position < input.length() &&
                std::isspace(static_cast<unsigned char>(input[position])))
            {
                position++;
            }

            if (position != input.length())
            {
                return -1;
            }

            return choice;
        }
        catch (...)
        {
            return -1;
        }
    }
}

// ===================== Constructor ==========================

// Initialize the game.
Game::Game()
{
    isRunning = true;
}

// ================== Anomaly Discovery ========================

// Register a newly discovered anomaly.
bool Game::registerDiscoveredAnomaly(const Anomaly& anomaly)
{
    // Get the numeric anomaly ID.
    int anomalyID = anomaly.getAnomalyId();

    // Validate the anomaly ID.
    if (anomalyID < 1 || anomalyID > 999)
    {
        return false;
    }

    // Prevent duplicate anomaly registration.
    if (facility.findAnomalyById(anomalyID) != nullptr)
    {
        return false;
    }

    // Register the newly discovered anomaly.
    return facility.addAnomaly(anomaly);
}

// ================== Anomaly Debug Mode ========================

// Display artwork from the full master anomaly catalog.
void Game::displayArtworkDebugConsole()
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

            // Generate the correctly formatted anomaly ID.
            std::ostringstream archiveId;

            archiveId << "AX"
                << std::right
                << std::setfill('0')
                << std::setw(3)
                << anomaly.getAnomalyId();

            // Display the anomaly ID and name.
            std::cout << "[" << archiveId.str() << "] "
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
            return;
        }

        // Navigate to the previous archive page.
        if (input == "P" || input == "p")
        {
            // Verify that a previous page exists.
            if (currentPage > 0)
            {
                currentPage--;
            }
            else
            {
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
            }
            else
            {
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
        try
        {
            std::size_t position = 0;

            selectedId = std::stoi(input, &position);

            // Verify that the entire input was numeric.
            if (position != input.length())
            {
                validationMessage = "Invalid anomaly ID.";

                continue;
            }
        }
        catch (...)
        {
            validationMessage = "Invalid anomaly ID.";

            continue;
        }

        // Retrieve the selected anomaly from the master catalog.
        const Anomaly* selectedAnomaly =
            anomalyDatabase.getAnomalyById(selectedId);

        // Verify that the selected anomaly exists.
        if (selectedAnomaly == nullptr)
        {
            validationMessage =
                "Anomaly not found in the master catalog.";

            continue;
        }

        // Generate the correctly formatted anomaly identifier.
        std::ostringstream formattedId;

        formattedId << "AX"
            << std::right
            << std::setfill('0')
            << std::setw(3)
            << selectedId;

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
        std::cout << "[" << formattedId.str() << "] "
            << selectedAnomaly->getAnomalyName()
            << "\n\n";

        // Display the original anomaly artwork directly.
        // Allow the console to handle natural scrolling.
        Subject::displaySubject(formattedId.str());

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

// ===================== Game Loop ============================

// Run the main game loop.
void Game::run()
{
    
    
    // Display the main menu once.
    displayMainMenu();

    // Save the menu input position.
    COORD menuInputPosition = Helper::GetCursorPosition();
    // Move the saved position to the beginning of the prompt.
    menuInputPosition.X = 0;

    while (isRunning)
    {
        int choice = getMenuChoice();

        // Clear the previous main menu prompt.
        Helper::MoveCursor(
            menuInputPosition.X,
            menuInputPosition.Y);

        std::cout << std::string(50, ' ');

        // Clear the previous operation from the right panel.
        Helper::ClearRightPanel();

        switch (choice)
        {
        case ASPHODEL_UNLOCK_CODE:
        {
            // Clear the secret command from the main menu input line.
            Helper::MoveCursor(
                menuInputPosition.X,
                menuInputPosition.Y);

            std::cout << std::string(50, ' ');
            // Only display the announcement on the first unlock.
            if (!asphodelUnlocked)
            {
                // Initialize the master anomaly catalog.
                AnomalyDatabase anomalyDatabase;
                anomalyDatabase.initializeCatalog();

                // Retrieve Asphodel's original anomaly definition.
                const Anomaly* asphodel =
                    anomalyDatabase.getAnomalyById(8);

                // Verify that Asphodel exists in the master catalog.
                if (asphodel == nullptr)
                {
                    Helper::MoveCursor(60, 4);

                    std::cout << Helper::SCARLET
                        << "ERROR: AX008 catalog entry not found."
                        << Helper::RESET;

                    break;
                }

                // Register Asphodel if she is not already contained.
                if (facility.findAnomalyById(8) == nullptr)
                {
                    if (!registerDiscoveredAnomaly(*asphodel))
                    {
                        Helper::MoveCursor(60, 4);

                        std::cout << Helper::SCARLET
                            << "ERROR: AX008 registration failed."
                            << Helper::RESET;

                        break;
                    }
                }

                // Confirm Asphodel's successful unlock.
                asphodelUnlocked = true;

                // Clear the right-hand panel.
                Helper::ClearRightPanel();

                Helper::MoveCursor(60, 0);
                std::cout << Helper::VIOLET << "====================================================================";
                Helper::MoveCursor(60, 1);
                std::cout << "                    RESTRICTED ARCHIVE UNLOCKED ";
                Helper::MoveCursor(60, 2);
                std::cout << "====================================================================" << Helper::RESET;

                // Subject identifier.
                Helper::MoveCursor(60, 4);
                std::cout << Helper::VIOLET
                    << "AX008 // ASPHODEL"
                    << Helper::RESET;

                // Authorization messages.
                Helper::MoveCursor(60, 6);
                std::cout << "Access authorization accepted.";

                Helper::MoveCursor(60, 7);
                std::cout << Helper::VIOLET << "New console entry detected." << Helper::RESET;

                // Capture Asphodel's artwork and dossier output.
                std::ostringstream artworkOutput;

                std::streambuf* originalOutput =
                    std::cout.rdbuf(artworkOutput.rdbuf());

                // Generate Asphodel's artwork and dossier.
                Helper::AsphodelUnlock();

                // Restore normal console output.
                std::cout.rdbuf(originalOutput);

                // Prepare the captured output for line-by-line rendering.
                std::istringstream artworkInput(artworkOutput.str());

                std::string artworkLine;

                // Define the artwork's starting position.
                const int panelStart = 60;
                int artworkRow = 11;

                // Render every line within the right-hand panel.
                while (std::getline(artworkInput, artworkLine))
                {
                    Helper::MoveCursor(panelStart, artworkRow);

                    std::cout << Helper::VIOLET << artworkLine << Helper::RESET;

                    artworkRow++;
                }


                // Display the pause prompt in the right-hand panel.
                Helper::MoveCursor(60, 9);
                std::cout << "Press " << Helper::SCARLET << Helper::BLINK << "ENTER" << Helper::RESET << " to continue...";
                std::string pauseInput;
                std::getline(std::cin, pauseInput);
                // Clear the right-hand panel after the announcement is acknowledged.
                Helper::ClearRightPanel();
            }

            break;
        }
        case SECRET_CONSOLE_CODE:
            runSecretConsole();

            // Clear the Secret Console before restoring the main menu.
            Helper::ClearConsoleWindow();

            // Redraw the main menu.
            displayMainMenu();

            // Save the new menu input position.
            menuInputPosition = Helper::GetCursorPosition();
            menuInputPosition.X = 0;

            break;

        case ARTWORK_DEBUG_CODE:

            // Clear the main facility interface.
            Helper::ClearConsoleWindow();

            // Open the independent artwork debug console.
            displayArtworkDebugConsole();

            // Clear the debug console upon exiting.
            Helper::ClearConsoleWindow();

            // Restore the main facility interface.
            displayMainMenu();

            // Save the restored menu input position.
            menuInputPosition = Helper::GetCursorPosition();
            menuInputPosition.X = 0;

            break;

        case 1:
            displayFacilityStatus();
            break;

        case 2:
            displayAnomalyRegistry();
            break;

        case 3:
            displayAnomalyViewer();

            // Clear the console before restoring the main menu.
            Helper::ClearConsoleWindow();

            // Redraw the main menu.
            displayMainMenu();

            // Save the restored menu input position.
            menuInputPosition = Helper::GetCursorPosition();
            menuInputPosition.X = 0;

            break;

        case 4:
            displayStaffRoster();
            break;

        case 5:
            hireStaff();
            break;

        case 6:
            dismissStaff();
            break;

        case 7:
            performAnomalyMaintenance();
            break;

        case 8:
            advanceDay();
            break;

        case 9:
            manageFacilityUpgrades();
            break;

        case 10:
            manageFacilityDepartments();
            break;

        case 11:
            manageFieldOperations();
            break;

        case 12:
        {
            // Clear the right-hand panel.
            Helper::ClearRightPanel();

            // Capture the campaign banner output.
            std::ostringstream bannerOutput;

            // Temporarily redirect console output.
            std::streambuf* originalOutput =
                std::cout.rdbuf(bannerOutput.rdbuf());

            // Generate the campaign banner.
            Helper::campaignBanner();

            // Restore normal console output.
            std::cout.rdbuf(originalOutput);

            // Prepare the captured banner for line-by-line rendering.
            std::istringstream bannerInput(bannerOutput.str());

            std::string bannerLine;

            // Define the banner's starting position.
            constexpr short panelStart = 60;
            short bannerRow = 30;

            // Render each line within the right-hand panel.
            while (std::getline(bannerInput, bannerLine))
            {
                // Remove unnecessary trailing whitespace.
                const std::size_t lastCharacter =
                    bannerLine.find_last_not_of(" \t\r");

                if (lastCharacter != std::string::npos)
                {
                    bannerLine.erase(lastCharacter + 1);
                }
                else
                {
                    bannerLine.clear();
                }

                // Position each line independently.
                Helper::MoveCursor(panelStart, bannerRow++);

                std::cout << bannerLine;
            }

            // Restore the default console formatting.
            std::cout << Helper::RESET;

            break;
        }

        case 13:
            isRunning = false;
            // Clear the right-hand panel.
            Helper::ClearRightPanel();
            Helper::MoveCursor(60, 0);
            std::cout << "Shutting down facility systems...";
            break;

        }

        // Exit the loop without restoring the menu prompt
        // if the facility is shutting down.
        if (!isRunning)
        {
            break;
        }

        // Return to the original menu input position.
        Helper::MoveCursor(
            menuInputPosition.X,
            menuInputPosition.Y);

        // Clear the previous input from the prompt line.
        std::cout << std::string(50, ' ');

        // Return to the beginning of the prompt line.
        Helper::MoveCursor(
            menuInputPosition.X,
            menuInputPosition.Y);

        // Display the menu prompt again.
        std::cout << "Select an option: ";

        // Display persistent unread communication notifications.
        displayCommunicationMonitor();
    }
}



// =================== Menu Functions =========================


// Display the main game menu.
void Game::displayMainMenu()
{
    Helper::AnomalyMenuIcon();
    std::cout << Helper::SCARLET << "\n========================== anomaly//containment ==\n" << Helper::RESET;
    std::cout << "1. View Facility Status\n";
    std::cout << "2. View Anomaly Status\n";
    std::cout << "3. View Anomaly Art\n";
    std::cout << "4. View Staff Roster\n";
    std::cout << "5. Hire Staff\n";
    std::cout << "6. Dismiss Staff\n";
    std::cout << "7. Perform Anomaly Maintenance\n";
    std::cout << "8. Advance Day\n";
    std::cout << "9. Facility Upgrades\n";
    std::cout << "10. Facility Departments\n";
    std::cout << "11. Field Operations\n";
    std::cout << "12. Start Campaign (Coming Soon)\n";
    std::cout << "13. Exit\n";
    std::cout << Helper::SCARLET << "==================================================\n" << Helper::RESET;
    std::cout << "Select an option: ";
}

// ================= Facility Displays ========================

void Game::runSecretConsole()
{
    // Record that the player has accessed the Secret Console.
    secretConsoleAccessed = true;

    // Deliver AX008's initial transmission when both
    // the anomaly and Secret Console have been unlocked.
    if (asphodelUnlocked && secretConsoleAccessed)
    {
        AX000Message* ax008Message =
            ax000MessageDatabase.getMessageByID(4);

        // Deliver AX008's message if it has not already been delivered.
        if (ax008Message != nullptr &&
            ax008Message->getSenderID() == "AX008" &&
            !ax008Message->getIsDelivered())
        {
            ax000MessageDatabase.deliverMessage(4);
        }
    }

    bool secretConsoleRunning = true;

    while (secretConsoleRunning)
    {

        Helper::ClearConsoleWindow();

        std::cout << Helper::CRIMSON << "\n";
        std::cout << "\n=========================== anomaly//containment ==\n";
        std::cout << "===================================================\n";
        std::cout << "            C.H.A.O.S. INTERNAL TERMINAL              \n";
        std::cout << "                 RESTRICTED ACCESS                  \n";
        std::cout << "===================================================\n";

        std::cout << "\n";
        std::cout << "\n";
        std::cout << "  1. System Diagnostics\n";
        std::cout << "  2. Incoming Communications\n";
        std::cout << "  3. Message Archive\n";
        std::cout << "  4. Return to Facility\n";
        std::cout << "\n";
        std::cout << "---------------------------------------------------\n";
        std::cout << "WARNING: UNLISTED INTERFACE DETECTED\n";
        std::cout << "---------------------------------------------------\n";

        std::cout << "\nSelect an option: " << Helper::RESET;

        std::string input;

        if (!std::getline(std::cin, input))
        {
            secretConsoleRunning = false;
            break;
        }

        int choice = -1;

        try
        {
            size_t position = 0;
            choice = std::stoi(input, &position);

            while (position < input.length() &&
                std::isspace(static_cast<unsigned char>(input[position])))
            {
                position++;
            }

            if (position != input.length())
            {
                choice = -1;
            }
        }
        catch (...)
        {
            choice = -1;
        }

        switch (choice)
        {
        case 1:
            std::cout << Helper::CRIMSON << "\nSYSTEM DIAGNOSTICS\n";
            std::cout << "----------------------------------\n";
            std::cout << "Facility connection: ACTIVE\n";
            std::cout << "Archive connection: ACTIVE\n";
            std::cout << "Security protocols: ACTIVE\n";
            std::cout << "Unresolved discrepancy: 1\n";
            std::cout << "Terminal status: OPERATIONAL\n" << Helper::RESET;
            Helper::PauseConsoleWindow();
            break;

        case 2:
            if (ax000MessageDatabase.hasUnreadMessages())
            {
                displayAX000Messages(true);
            }
            else
            {
                std::cout << Helper::CRIMSON << "\nERROR: NO NEW COMMUNICATIONS AVAILABLE.\n" << Helper::RESET;
                Helper::PauseConsoleWindow();
            }
            break;

        case 3:
            displayAX000Messages(false);
            break;

        case 4:
            secretConsoleRunning = false;
            std::cout << Helper::CRIMSON << "\nReturning to facility interface...\n" << Helper::RESET;
            break;

        default:
            std::cout << Helper::CRIMSON << "\nInvalid selection.\n" << Helper::RESET;
            Helper::PauseConsoleWindow();
            break;
        }
    }
}

// Display unread transmissions or previously read messages.
void Game::displayAX000Messages(bool showUnreadMessages)
{
    bool inboxRunning = true;

    while (inboxRunning)
    {
        if (showUnreadMessages)
        {
            std::cout << Helper::CRIMSON << "\nINCOMING TRANSMISSIONS\n" << Helper::RESET;
        }
        else
        {
            std::cout << Helper::CRIMSON << "\nAX000 MESSAGE ARCHIVE\n" << Helper::RESET;
        }

        std::cout << Helper::CRIMSON << "========================================\n" << Helper::RESET;

        // Retrieve all stored transmissions.
        const std::vector<AX000Message>& messages =
            ax000MessageDatabase.getMessages();

        bool matchingMessagesFound = false;

        // Display only messages belonging to this section.
        for (const AX000Message& message : messages)
        {
            if (!message.getIsDelivered())
            {
                continue;
            }

            // Incoming section displays unread messages.
            if (showUnreadMessages && message.getHasBeenRead())
            {
                continue;
            }

            // Archive displays previously read messages.
            if (!showUnreadMessages && !message.getHasBeenRead())
            {
                continue;
            }

            matchingMessagesFound = true;

            // Display the transmission using the sender's signature color.
            if (message.getSenderID() == "AX000")
            {
                std::cout << Helper::TANGERINE;
            }
            else if (message.getSenderID() == "AX008")
            {
                std::cout << Helper::VIOLET;
            }

            std::cout << "\n[" << message.getMessageID()
                << "] " << message.getSenderID()
                << " // TRANSMISSION "
                << message.getMessageID()
                << Helper::RESET << "\n";
        }

        if (!matchingMessagesFound)
        {
            if (showUnreadMessages)
            {
                std::cout << Helper::CRIMSON << "\nNo unread transmissions.\n" << Helper::RESET;
            }
            else
            {
                std::cout << Helper::CRIMSON << "\nNo messages have been archived.\n" << Helper::RESET;
            }

            Helper::PauseConsoleWindow();
            return;
        }

        std::cout << Helper::CRIMSON << "\n\n[0] Return\n" << Helper::RESET;
        std::cout << Helper::CRIMSON << "\nSelect a message: " << Helper::RESET;

        std::string input;
        std::getline(std::cin, input);

        int messageID = -1;

        try
        {
            size_t position = 0;
            messageID = std::stoi(input, &position);

            while (position < input.length() &&
                std::isspace(static_cast<unsigned char>(input[position])))
            {
                position++;
            }

            if (position != input.length())
            {
                messageID = -1;
            }
        }
        catch (...)
        {
            messageID = -1;
        }

        if (messageID == 0)
        {
            inboxRunning = false;
            continue;
        }

        // Retrieve the selected transmission.
        AX000Message* message =
            ax000MessageDatabase.getMessageByID(messageID);

        if (message == nullptr ||
            !message->getIsDelivered() ||
            (showUnreadMessages && message->getHasBeenRead()) ||
            (!showUnreadMessages && !message->getHasBeenRead()))
        {
            std::cout << Helper::CRIMSON << "\nInvalid or unavailable message.\n" << Helper::RESET;
            Helper::PauseConsoleWindow();
            continue;
        }

        // Display the complete transmission using the sender's identity.
        if (message->getSenderID() == "AX000")
        {
            std::cout << Helper::TANGERINE;
        }
        else if (message->getSenderID() == "AX008")
        {
            std::cout << Helper::VIOLET;
        }

        std::cout << Helper::CRIMSON << "\n" << message->getSenderID()
            << " // TRANSMISSION " << Helper::RESET
            << message->getMessageID() << "\n";

        std::cout << Helper::CRIMSON << "========================================\n" << Helper::RESET;
        std::cout << message->getMessageText() << "\n";
        std::cout << Helper::CRIMSON << "========================================\n" << Helper::RESET;

        // Only incoming transmissions become read when opened.
        if (showUnreadMessages)
        {
            message->markAsRead();

            std::cout << Helper::CRIMSON << "\nTransmission marked as read.\n" << Helper::RESET;
        }

        Helper::PauseConsoleWindow();
    }
}

// Display unread communication notifications beneath the main menu.
void Game::displayCommunicationMonitor() const
{
    // Check whether either sender has unread transmissions.
    bool ax000Unread = false;
    bool ax008Unread = false;

    for (const AX000Message& message :
        ax000MessageDatabase.getMessages())
    {
        if (!message.getIsDelivered() ||
            message.getHasBeenRead())
        {
            continue;
        }

        if (message.getSenderID() == "AX000")
        {
            ax000Unread = true;
        }
        else if (message.getSenderID() == "AX008")
        {
            ax008Unread = true;
        }
    }

    // Position the monitor directly beneath the menu prompt.
    COORD menuPosition = Helper::GetCursorPosition();

    Helper::MoveCursor(0, menuPosition.Y + 1);

    // Display AX000 notifications in orange.
    if (ax000Unread)
    {
        std::cout << Helper::TANGERINE
            << "[NEW MESSAGE] AX000"
            << Helper::RESET << "\n";
    }

    // Display AX008 notifications in violet.
    if (ax008Unread)
    {
        std::cout << Helper::VIOLET
            << "[NEW MESSAGE] AX008"
            << Helper::RESET << "\n";
    }
    // Restore the cursor to the main menu input position.
    // This ensures the next player input appears beside the prompt.
    Helper::MoveCursor(menuPosition.X, menuPosition.Y);
}

// ================= Facility Displays ========================

// Display current facility statistics.
void Game::displayFacilityStatus()
{
    facility.displayStatus();
}

// Display the anomaly registry.
void Game::displayAnomalyRegistry()
{
    facility.displayAnomalies();
}

// Display anomaly information with smaller artwork.
void Game::displayAnomalyInformation(const std::string& anomalyID)
{
    // Convert the AX designation into a numeric ID.
    int numericID = -1;

    try
    {
        numericID = std::stoi(anomalyID.substr(2));
    }
    catch (...)
    {
        std::cout << "\nInvalid anomaly ID.\n";
        return;
    }

    // Locate the anomaly in the facility registry.
    Anomaly* anomaly = facility.findAnomalyById(numericID);

    if (anomaly == nullptr)
    {
        std::cout << "\nAnomaly record not found.\n";
        return;
    }
    
    std::cout << "\n============================================" << Helper::STEEL_BLUE << " ANOMALY INFORMATION " << Helper::RESET << "====\n\n";

    // Display the compact anomaly artwork.
    Subject::displayIcon(anomalyID);

    // Display the anomaly information.
    anomaly->displayInfo();

    std::cout << "\nDescription:\n";
    std::cout << anomaly->getAnomalyDescription() << "\n";

    std::cout << "\n====================================================================\n";
    
}


// Display the collected anomaly viewer.
void Game::displayAnomalyViewer()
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
            int numericID = anomaly.getAnomalyId();

            std::string anomalyID = "AX";

            if (numericID < 10)
            {
                anomalyID += "00";
            }
            else if (numericID < 100)
            {
                anomalyID += "0";
            }

            anomalyID += std::to_string(numericID);

            // Position each anomaly within the right panel.
            Helper::MoveCursor(panelStart, displayRow++);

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
            int numericID = anomaly.getAnomalyId();

            std::string currentID = "AX";

            if (numericID < 10)
            {
                currentID += "00";
            }
            else if (numericID < 100)
            {
                currentID += "0";
            }

            currentID += std::to_string(numericID);

            // Accept the numbered selection, full AX ID,
            // or numeric ID.
            std::string numberedSelection =
                std::to_string(numericID);

            std::string numericSelection =
                currentID.substr(2);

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
            invalidSelection = true;
            continue;
        }

        // Launch the full-screen anomaly artwork viewer.
        displayAnomalyArt(selectedID);

        return;
    }
}


// Display the facility staff roster.
void Game::displayStaffRoster()
{
    facility.displayStaffRoster();
}

// ================= Anomaly Maintenance =======================

// Allow the player to perform anomaly maintenance.
void Game::performAnomalyMaintenance()
{
    
    // Display the anomalies so the player can choose one.
    facility.displayAnomalies();

    // Retrieve the current cursor position after displaying the registry.
    COORD anomalyPanelPosition = Helper::GetCursorPosition();

    // Position the maintenance prompt beneath the anomaly registry.
    Helper::MoveCursor(60, anomalyPanelPosition.Y + 1);

    std::cout << "Enter the ID of the anomaly to maintain: ";

    // Collect the selected anomaly ID.
    int anomalyId = getMenuChoice();

    if (anomalyId == -1)
    {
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
        // Display the successful maintenance result.
        COORD resultPosition = Helper::GetCursorPosition();
        Helper::MoveCursor(60, resultPosition.Y + 1);

        std::cout << Helper::EMERALD
            << "Maintenance completed successfully!"
            << Helper::RESET;
    }
    else
    {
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



// Display the full artwork for a selected anomaly.
void Game::displayAnomalyArt(const std::string& anomalyID)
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
    std::string pauseInput;
    std::getline(std::cin, pauseInput);

    // Clear the artwork before restoring the main menu.
    Helper::ClearConsoleWindow();
}

// ================= Facility Upgrades ========================

// Allow the player to view and initiate facility upgrades.
void Game::manageFacilityUpgrades()
{
    const std::string upgradeNames[] =
    {
        "Power Infrastructure",
        "Containment Systems",
        "Facility Expansion",
        "Research Laboratories"
    };
    
    // Check whether all currently available upgrades are complete.
    bool allUpgradesComplete = true;

    for (int i = 0; i < 4; i++)
    {
        if (facility.getUpgradeLevel(i) < 3)
        {
            allUpgradesComplete = false;
            break;
        }
    }

    // Position the facility upgrades heading in the right-hand panel.
    Helper::MoveCursor(60, 14);

    std::cout << "============================================="
        << Helper::STEEL_BLUE
        << " FACILITY UPGRADES "
        << Helper::RESET << "====\n";

    // Display upgrade options and their requirements in the right panel.
    short displayRow = 16;

    for (int i = 0; i < 4; i++)
    {
        Helper::MoveCursor(60, displayRow++);

        std::cout << i + 1 << ". " << upgradeNames[i]
            << " | Cost: " << facility.getUpgradeCost(i)
            << " Credits";

        Helper::MoveCursor(60, displayRow++);

        std::cout << "   | Staff: "
            << facility.getUpgradeRequiredStaff(i)
            << " | Duration: "
            << facility.getUpgradeDuration(i)
            << " Days";
    }

    // Notify the player when all currently available upgrades are complete.
    if (allUpgradesComplete)
    {
        Helper::MoveCursor(60, displayRow++);

        std::cout << Helper::EMERALD
            << "All currently available facility upgrades are complete."
            << Helper::RESET;

        Helper::MoveCursor(60, displayRow++);

        std::cout << "Additional upgrades may become available "
            << "following Facility Expansion.";
    }

    // Display the return option beneath the upgrade choices.
    Helper::MoveCursor(60, displayRow++);

    std::cout << "5. Return to Main Menu";

    // Display the menu divider.
    Helper::MoveCursor(60, displayRow++);
    Helper::MoveCursor(60, displayRow++);
    std::cout << "====================================================================";
    
    

    // Display current facility upgrade progress beneath the menu.
    facility.displayFacilityUpgrades();

    // Position the upgrade selection prompt beneath the upgrade information.
    Helper::MoveCursor(60, displayRow + 1);

    std::cout << "Select an upgrade: ";
    int choice = getMenuChoice();

    if (choice == 5)
    {
        // Clear the right panel before returning to the main menu.
        Helper::ClearRightPanel();

        // Restore the facility status display.
        facility.displayStatus();

        return;
    }

    if (choice < 1 || choice > 4)
    {
        // Display the invalid selection message in the right panel.
        Helper::MoveCursor(60, 28);

        std::cout << Helper::SCARLET
            << "Invalid upgrade selection."
            << Helper::RESET;

        return;
    }

    int upgradeType = choice - 1;

    // Store the result of the upgrade attempt.
    UpgradeStartResult upgradeResult =
        facility.startFacilityUpgrade(upgradeType);

    if (upgradeResult == UpgradeStartResult::Success)
    {
        // Display the successful upgrade result.
        Helper::MoveCursor(60, 28);

        std::cout << Helper::EMERALD
            << "Facility upgrade project started successfully!"
            << Helper::RESET;
    }
    else
    {
        // Position the specific failure message in the right panel.
        Helper::MoveCursor(60, 28);

        // Identify the reason the upgrade could not start.
        switch (upgradeResult)
        {
        case UpgradeStartResult::InvalidUpgrade:
            std::cout << Helper::SCARLET
                << "Invalid facility upgrade selection."
                << Helper::RESET;
            break;

        case UpgradeStartResult::MaximumLevelReached:
            std::cout << Helper::SCARLET
                << "This upgrade has already reached its maximum level."
                << Helper::RESET;
            break;

        case UpgradeStartResult::ProjectAlreadyActive:
            std::cout << Helper::SCARLET
                << "This upgrade is already under construction."
                << Helper::RESET;
            break;

        case UpgradeStartResult::InsufficientCredits:
            std::cout << Helper::SCARLET
                << "Insufficient credits to start this upgrade."
                << Helper::RESET;
            break;

        case UpgradeStartResult::InsufficientStaff:
            std::cout << Helper::SCARLET
                << "Not enough available staff to start this upgrade."
                << Helper::RESET;
            break;

        case UpgradeStartResult::AssignmentFailed:
            std::cout << Helper::SCARLET
                << "Unable to assign the required staff to this upgrade."
                << Helper::RESET;
            break;

        default:
            std::cout << Helper::SCARLET
                << "An unexpected upgrade error occurred."
                << Helper::RESET;
            break;
        }
    }

    // Refresh facility statistics after the upgrade attempt.
    facility.displayStatus();

    // Refresh current upgrade levels and active projects.
    facility.displayFacilityUpgrades();
}

// ================= Facility Department Management ============

void Game::manageFacilityDepartments()
{
    int choice = 0;

    while (choice != 11)
    {
        // Clear the previous department display.
        Helper::ClearRightPanel();

        // Display the current facility status above the department menu.
        facility.displayStatus();

        // Capture the facility department display output.
        std::ostringstream departmentOutput;

        std::streambuf* originalOutput = std::cout.rdbuf();

        std::cout.rdbuf(departmentOutput.rdbuf());

        facility.displayFacilityDepartments();

        // Restore the original console output stream.
        std::cout.rdbuf(originalOutput);

        // Position the department heading in the right-hand panel.
        Helper::MoveCursor(60, 12);

        std::cout << "==========================================="
            << Helper::STEEL_BLUE
            << " FACILITY DEPARTMENTS "
            << Helper::RESET << "====";

        // Read the captured department information line by line.
        std::istringstream departmentInput(departmentOutput.str());

        std::string departmentLine;
        short displayRow = 14;

        // Display each department line in the right-hand panel.
        while (std::getline(departmentInput, departmentLine))
        {
            Helper::MoveCursor(60, displayRow++);

            std::cout << departmentLine;
        }

        // Display the return option beneath the department information.
        Helper::MoveCursor(60, displayRow++);

        std::cout << "[11] Return to Main Menu";

        // Display the menu divider.
        Helper::MoveCursor(60, displayRow++);
        Helper::MoveCursor(60, displayRow++);
        std::cout << "====================================================================";

        // Position the selection prompt beneath the menu.
        Helper::MoveCursor(60, displayRow + 1);

        std::cout << "Enter your choice: ";

        // Read and validate the player's menu selection.
        choice = getMenuChoice();

        // Handle invalid menu input.
        if (choice == -1)
        {
            Helper::MoveCursor(60, displayRow + 2);

            std::cout << Helper::SCARLET
                << "Invalid input. Please enter a valid department number."
                << Helper::RESET;

            continue;
        }

        if (choice >= 1 && choice <= 10)
        {
            int department_type = choice - 1;

            if (facility.startDepartmentConstruction(department_type))
            {
                // Display the updated staff roster.
                facility.displayStaffRoster();

                // Display the successful construction message beneath the roster.
                Helper::MoveCursor(60, displayRow + 2);

                std::cout << Helper::EMERALD
                    << "Department construction started successfully!"
                    << Helper::RESET;

                // Allow the player to read the construction result.
                Helper::MoveCursor(60, displayRow + 4);

                std::cout << "Press Enter to continue...";

                std::string pauseInput;
                std::getline(std::cin, pauseInput);
            }
            else
            {
                // Display the construction failure message.
                Helper::MoveCursor(60, displayRow + 2);

                std::cout << Helper::SCARLET
                    << "Unable to start department construction."
                    << Helper::RESET;

                Helper::MoveCursor(60, displayRow + 3);

                std::cout << "Check credits, available staff, "
                    << "and department status.";

                // Allow the player to read the construction failure.
                Helper::MoveCursor(60, displayRow + 5);

                std::cout << "Press Enter to continue...";

                std::string pauseInput;
                std::getline(std::cin, pauseInput);
            }
        }
        else if (choice == 11)
        {
            // Clear the right panel before returning to the main menu.
            Helper::ClearRightPanel();

            // Restore the facility status display.
            facility.displayStatus();

            return;
        }
        else
        {
            // Display the invalid selection message in the right panel.
            Helper::MoveCursor(60, displayRow + 2);

            std::cout << Helper::SCARLET
                << "Invalid department selection."
                << Helper::RESET;

            // Allow the player to read the validation message.
            Helper::MoveCursor(60, displayRow + 4);

            std::cout << "Press Enter to continue...";

            std::string pauseInput;
            std::getline(std::cin, pauseInput);
        }
    }
}


// ================= Anomaly Research =========================

// Process completed anomaly research projects.
void Game::processCompletedAnomalyResearch()
{
    // Retrieve the registered research IDs.
    const auto& researchIDs = facility.getRegisteredResearchIDs();

    // Check each registered research project.
    for (const auto& researchID : researchIDs)
    {
        const AnomalyResearch* research =
            facility.findResearchById(researchID);

        // Skip projects that cannot be found.
        if (research == nullptr)
        {
            continue;
        }

        // Skip research projects that are still in progress.
        if (!research->getIsCompleted())
        {
            continue;
        }

        // Get the numeric anomaly ID.
        int anomalyID = research->getAnomalyId();

        // Ensure the ID can be represented as a three-digit designation.
        if (anomalyID < 1 || anomalyID > 999)
        {
            continue;
        }

        // Remove the completed research project.
        facility.completeAnomalyResearch(researchID);
    }
}

// ================= Daily Advancement ========================


// Advance the facility by one in-game day.
void Game::advanceDay()
{
    // Display the advancing-day heading in the right-hand panel.
    Helper::MoveCursor(60, 0);

    std::cout << "=================================================="
        << Helper::STEEL_BLUE
        << " ADVANCING DAY "
        << Helper::RESET
        << Helper::GREEN << ">"
        << Helper::YELLOW << ">"
        << Helper::ORANGE << ">"
        << Helper::SCARLET << ">"
        << Helper::RESET;

    // Capture output generated by daily facility processing.
    std::ostringstream dailyProcessingReport;
    std::streambuf* originalCout = std::cout.rdbuf(
        dailyProcessingReport.rdbuf());

    // Advance the facility by one in-game day.
    facility.advanceDay();

    // Restore normal console output.
    std::cout.rdbuf(originalCout);

    // Retrieve the current in-game day.
    int currentDay = facility.getCurrentDay();

    // Deliver the first AX000 transmission on Day 2 or later,
    // provided the Secret Console has been accessed.
    if (currentDay >= 2 && secretConsoleAccessed)
    {
        // Avoid attempting to deliver an already delivered message.
        AX000Message* firstMessage =
            ax000MessageDatabase.getMessageByID(1);

        if (firstMessage != nullptr &&
            !firstMessage->getIsDelivered())
        {
            ax000MessageDatabase.deliverMessage(1);
        }
    }

    // Retrieve the first transmission.
    AX000Message* firstMessage =
        ax000MessageDatabase.getMessageByID(1);

    // Deliver the second transmission on Day 5 or later,
    // but only after the first transmission has been read.
    if (currentDay >= 5 &&
        secretConsoleAccessed &&
        firstMessage != nullptr &&
        firstMessage->getIsDelivered() &&
        firstMessage->getHasBeenRead())
    {
        AX000Message* secondMessage =
            ax000MessageDatabase.getMessageByID(2);

        if (secondMessage != nullptr &&
            !secondMessage->getIsDelivered())
        {
            ax000MessageDatabase.deliverMessage(2);
        }
    }

    // Process active mission progression.
    processMissionProgress();

    // Capture output generated by completed mission processing.
    std::ostringstream missionReport;
    originalCout = std::cout.rdbuf(missionReport.rdbuf());

    processCompletedMissions();

    // Restore normal console output.
    std::cout.rdbuf(originalCout);

    // Capture output generated by completed anomaly research.
    std::ostringstream researchReport;
    originalCout = std::cout.rdbuf(researchReport.rdbuf());

    processCompletedAnomalyResearch();

    // Restore normal console output.
    std::cout.rdbuf(originalCout);

    // Capture the compact daily operations summary.
    std::ostringstream summaryReport;
    originalCout = std::cout.rdbuf(summaryReport.rdbuf());

    facility.displayDailyOperationsSummary();

    // Restore normal console output.
    std::cout.rdbuf(originalCout);

    // Clear the right-hand panel before displaying updated information.
    Helper::ClearRightPanel();

    // Display updated facility statistics.
    facility.displayStatus();

    // Display the summary one line at a time in the right-hand panel.
    std::istringstream summaryInput(summaryReport.str());
    std::string summaryLine;
    short summaryRow = 12;

    while (std::getline(summaryInput, summaryLine))
    {
        Helper::MoveCursor(60, summaryRow++);
        std::cout << summaryLine;
    }

    // Display research results beneath the daily summary.
    std::istringstream researchInput(researchReport.str());
    std::string researchLine;

    while (std::getline(researchInput, researchLine))
    {
        Helper::MoveCursor(60, summaryRow++);
        std::cout << researchLine;
    }

    // Display completed mission results beneath the daily summary.
    Helper::MoveCursor(60, summaryRow++);

    std::cout << Helper::CYAN
        << "MISSION ACTIVITY"
        << Helper::RESET;

    std::istringstream missionInput(missionReport.str());
    std::string missionLine;
    bool missionResultsFound = false;

    while (std::getline(missionInput, missionLine))
    {
        if (missionLine.empty())
        {
            continue;
        }

        missionResultsFound = true;

        Helper::MoveCursor(60, summaryRow++);
        std::cout << missionLine;
    }

    // Display a message when no missions were completed.
    if (!missionResultsFound)
    {
        Helper::MoveCursor(60, summaryRow++);
        std::cout << "No missions completed today.";
    }
}


// =================== Staff Management =======================


// Allow the player to recruit a new staff member.
void Game::hireStaff()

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

    int choice = getMenuChoice();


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
        // Display the invalid selection message in the right-hand panel.
        Helper::MoveCursor(60, displayRow + 1);

        std::cout << Helper::SCARLET
            << "Invalid specialization selection."
            << Helper::RESET;

        return;
    }

    // Store the staff member's name.
    std::string staffName;

    // Display the name prompt in the right-hand panel.
    Helper::MoveCursor(60, displayRow + 1);
    std::cout << "Enter the staff member's name: ";

    // Collect the staff member's name.
    if (!std::getline(std::cin, staffName) || staffName.empty())
    {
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

    int missionProficiency = 0;

    if (choice == 6)
    {
        // Display the proficiency prompt in the right-hand panel.
        Helper::MoveCursor(60, displayRow);
        std::cout << "Enter mission proficiency (0-100): ";

        // Collect the mission proficiency value.
        missionProficiency = getMenuChoice();

        // Validate the entered proficiency.
        if (missionProficiency < 0 || missionProficiency > 100)
        {
            // Clear the proficiency prompt from the right-hand panel.
            Helper::MoveCursor(60, displayRow + 1);
            std::cout << std::string(119, ' ');

            // Display the validation message on the cleared row.
            Helper::MoveCursor(60, displayRow + 1);

            std::cout << Helper::SCARLET
                << "Invalid mission proficiency."
                << Helper::RESET;

            return;
        }

        // Advance the display row.
        displayRow++;
    }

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
            staffName,
            hiringCost,
            skillLevel,
            missionProficiency
        );
        break;
    }

    // Transfer ownership to the Facility if hiring succeeds.
    if (facility.hireStaff(std::move(newStaff)))
    {
        Helper::MoveCursor(60, displayRow + 1);
        std::cout << Helper::EMERALD
            << "Staff member hired successfully!"
            << Helper::RESET;
    }
    else
    {
        Helper::MoveCursor(60, displayRow + 1);
        std::cout << Helper::SCARLET
            << "Hiring failed. Check available credits."
            << Helper::RESET;
    }

    // Clear the recruitment interface before displaying updated information.
    Helper::ClearRightPanel();

    // Display updated facility and staff information.
    facility.displayStatus();
    facility.displayStaffRoster();
}


// Allow the player to dismiss an available staff member.
void Game::dismissStaff()
{
    
    // Display the dismissal heading in the right-hand panel.
    Helper::MoveCursor(60, 0);

    std::cout << "==============================================="
        << Helper::STEEL_BLUE
        << " STAFF DISMISSAL "
        << Helper::RESET
        << "====";

    // Display the staff roster beneath the dismissal heading.
    facility.displayStaffRoster();

    // Request the staff ID above the roster.
    Helper::MoveCursor(60, 12);
    std::cout << "Enter the ID of the staff member to dismiss: ";

    // Collect the selected staff ID.
    int staffId = getMenuChoice();

    if (staffId < 1)
    {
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
        Helper::MoveCursor(60, 13);

        std::cout << Helper::EMERALD
            << "Staff member dismissed successfully!"
            << Helper::RESET;
    }
    else
    {
        Helper::MoveCursor(60, 13);

        std::cout << Helper::SCARLET
            << "Dismissal failed. Verify the staff ID and assignment status."
            << Helper::RESET;
    }

    facility.displayStatus();
    facility.displayStaffRoster();
}

// ============================================================
// Field Operations
// Purpose: Manages the Field Operations menu unlocked through
//          the Operations Center.
// ============================================================

void Game::manageFieldOperations()
{
    // Verify that the Operations Center has been completed.
    if (!facility.isDepartmentBuilt(0))
    {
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

    int choice = 0;

    while (choice != 3)
    {
        // Clear the previous Field Operations display.
        Helper::ClearRightPanel();

        // Display the Field Operations heading.
        Helper::MoveCursor(60, 0);

        std::cout << "==================================="
            << Helper::STEEL_BLUE
            << " FIELD OPERATIONS "
            << Helper::RESET << "====";

        // Display the available Field Operations options.
        Helper::MoveCursor(60, 2);
        std::cout << "[1] Mission Board";

        Helper::MoveCursor(60, 3);
        std::cout << "[2] Active Missions";

        Helper::MoveCursor(60, 4);
        std::cout << "[3] Return to Main Menu";

        // Display the menu divider.
        Helper::MoveCursor(60, 6);

        std::cout << "====================================================================";

        // Position the selection prompt.
        Helper::MoveCursor(60, 8);

        std::cout << "Enter your choice: ";

        // Read and validate the player's selection.
        choice = getMenuChoice();

        switch (choice)
        {
        case 1:
            displayMissionBoard();
            break;

        case 2:
            displayActiveMissions();

            // Wait for the player to review the active missions.
            {
                COORD currentPosition = Helper::GetCursorPosition();

                Helper::MoveCursor(60, currentPosition.Y + 2);

                std::cout << "Press Enter to return to Field Operations...";

                std::string pauseInput;
                std::getline(std::cin, pauseInput);
            }

            break;

        case 3:
            // Return to the main menu.
            Helper::ClearRightPanel();
            facility.displayStatus();
            return;

        default:
            // Display invalid input feedback.
            Helper::MoveCursor(60, 9);

            std::cout << Helper::SCARLET
                << "Invalid selection. Please try again."
                << Helper::RESET;

            Helper::MoveCursor(60, 11);

            std::cout << "Press Enter to continue...";

            std::string pauseInput;
            std::getline(std::cin, pauseInput);
            break;
        }
    }
}

// ============================================================
// Mission Board
// ============================================================


void Game::displayMissionBoard()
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

        std::cout << "Page " << currentPage + 1
            << " of " << totalPages;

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
            const size_t maxDescriptionWidth = 110;

            // Read the description one word at a time.
            while (descriptionStream >> word)
            {
                // Determine whether a space is needed before the next word.
                size_t separator = descriptionLine.back() == ' ' ? 0 : 1;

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
        std::cout << "[1] << Previous Page";

        Helper::MoveCursor(60, displayRow++);
        std::cout << "[2] Next Page >>";

        Helper::MoveCursor(60, displayRow++);
        std::cout << "[3] Select a Mission";

        Helper::MoveCursor(60, displayRow++);
        std::cout << "[4] Return";

        Helper::MoveCursor(60, displayRow + 1);
        std::cout << "Enter your choice: ";

        // Read and validate the player's selection.
        int choice = getMenuChoice();

        switch (choice)
        {
        case 1:
            if (currentPage > 0)
                currentPage--;
            break;

        case 2:
            if (currentPage < totalPages - 1)
                currentPage++;
            break;

        case 3:
            selectMission();
            break;

        case 4:
            return;

        default:
            Helper::MoveCursor(60, displayRow + 3);
            std::cout << Helper::SCARLET
                << "Invalid selection."
                << Helper::RESET;

            std::cin.ignore(
                (std::numeric_limits<std::streamsize>::max)(), '\n');
            std::cin.get();
            break;
        }
    }
}



// ============================================================
// Active Missions Display
// ============================================================

void Game::displayActiveMissions() const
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
}

// ============================================================
// Mission Selection
// ============================================================

void Game::selectMission()
{
    int missionID;

    // Preserve the Mission Board while displaying the selection prompt.
    COORD currentPosition = Helper::GetCursorPosition();

    // Position the mission ID prompt beneath the existing menu prompt.
    Helper::MoveCursor(60, currentPosition.Y + 1);

    std::cout << "Enter the ID of the mission you wish to inspect: ";
    std::cin >> missionID;

    // Consume the remaining newline before continuing.
    std::cin.ignore(
        (std::numeric_limits<std::streamsize>::max)(), '\n');

    Mission* mission = missionDatabase.getMissionByID(missionID);

    if (mission == nullptr)
    {
        std::cout << "\nInvalid mission ID.\n";
        return;
    }

    if (mission->getIsActive() || mission->getIsCompleted())
    {
        std::cout << "\nThis mission is no longer available.\n";
        return;
    }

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
    int choice;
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

    std::cout << "[2] Cancel";

    // Display the menu divider.
    Helper::MoveCursor(60, deploymentRow++);

    std::cout << Helper::STEEL_BLUE
        << "===================================================================="
        << Helper::RESET;

    // Position the selection prompt.
    Helper::MoveCursor(60, deploymentRow + 1);

    std::cout << "Enter your choice: ";

    // Read the player's selection.
    std::cin >> choice;
    // Consume the remaining newline after reading the choice.
    std::cin.ignore(
        (std::numeric_limits<std::streamsize>::max)(), '\n');

    switch (choice)
    {
    case 1:

        // Assign the required staff members to the mission.
        assignMissionStaff(mission);

        // Consume a leftover newline if staff assignment read input.
        if (std::cin.peek() == '\n')
            std::cin.ignore();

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
            short resultRow = Helper::GetCursorPosition().Y + 1;

            Helper::MoveCursor(60, resultRow++);
            std::cout << Helper::SCARLET
                << "Mission deployment failed."
                << Helper::RESET;
        }

        break;

    case 2:
    {
        short resultRow = Helper::GetCursorPosition().Y + 1;

        Helper::MoveCursor(60, resultRow++);
        std::cout << "Mission selection cancelled.";

        break;
    }

    default:
    {
        short resultRow = Helper::GetCursorPosition().Y + 1;

        Helper::MoveCursor(60, resultRow++);
        std::cout << Helper::SCARLET
            << "Invalid choice. Returning to Mission Board."
            << Helper::RESET;

        break;
    }
    }
}

// ============================================================
// Available Mission Staff
// ============================================================


void Game::displayAvailableMissionStaff() const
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

        Helper::MoveCursor(60, displayRow++);
        std::cout << "ID: " << staff->getStaffId()
            << " | Name: " << staff->getStaffName()
            << " | Skill: " << staff->getSkillLevel()
            << " | Condition: " << staff->getStaffCondition();
    }

    // Display a message if no staff are available.
    if (!availableStaffFound)
    {
        Helper::MoveCursor(60, displayRow++);
        std::cout << "No staff members are currently available.";
    }
}


// ============================================================
// Mission Staff Assignment
// ============================================================


void Game::assignMissionStaff(Mission* mission)
{
    // Track the current output row in the right-hand panel.
    short displayRow = 0;

    if (mission == nullptr)
    {
        Helper::MoveCursor(60, displayRow++);
        std::cout << Helper::SCARLET
            << "Invalid mission." << Helper::RESET;
        return;
    }

    // Register the mission assignment if one does not already exist.
    if (!facility.hasMissionAssignment(mission->getMissionID()))
    {
        if (!facility.registerMissionAssignment(mission->getMissionID()))
        {
            Helper::MoveCursor(60, displayRow++);
            std::cout << Helper::SCARLET
                << "Unable to register mission assignment."
                << Helper::RESET;
            return;
        }
    }

    // Clear the previous mission display.
    Helper::ClearRightPanel();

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

    // Assign staff until the mission has its required personnel.
    while (facility.getMissionAssignedStaffCount(mission->getMissionID())
        < mission->getRequiredStaff())
    {
        // Display the current number of assigned staff.
        Helper::MoveCursor(60, displayRow++);
        std::cout << "Currently Assigned: "
            << facility.getMissionAssignedStaffCount(mission->getMissionID());

        // Display the available staff roster beneath the assignment count.
        Helper::MoveCursor(60, displayRow);
        displayAvailableMissionStaff();

        // Continue beneath the available staff roster.
        displayRow = Helper::GetCursorPosition().Y + 1;

        int staffID;

        // Request the ID of a staff member to assign.
        Helper::MoveCursor(60, displayRow++);
        std::cout << "Enter a Staff ID to assign (0 to finish, -1 to abandon): ";

        std::cin >> staffID;

        if (staffID == -1)
        {
            abandonMissionAssignment(mission->getMissionID());
            return;
        }

        if (staffID == 0)
        {
            if (facility.getMissionAssignedStaffCount(mission->getMissionID()) == 0)
            {
                facility.unregisterMissionAssignment(mission->getMissionID());
            }

            Helper::MoveCursor(60, displayRow++);
            std::cout << "Staff assignment finished.";
            return;
        }

        if (!facility.assignStaffToMission(mission->getMissionID(), staffID))
        {
            Helper::MoveCursor(60, displayRow++);
            std::cout << Helper::SCARLET
                << "Unable to assign staff member. Check the ID and availability."
                << Helper::RESET;
            continue;
        }

        Helper::MoveCursor(60, displayRow++);
        std::cout << Helper::EMERALD
            << "Staff member successfully assigned."
            << Helper::RESET;
    }

    // Confirm that all required mission staff have been assigned.
    Helper::MoveCursor(60, displayRow++);
    std::cout << Helper::EMERALD
        << "All required mission staff have been assigned."
        << Helper::RESET;

}

// ============================================================
// Abandon Mission Assignment
// ============================================================

void Game::abandonMissionAssignment(int missionID)
{
    if (!facility.hasMissionAssignment(missionID))
    {
        std::cout << "\nNo mission assignment exists to abandon.\n";
        return;
    }

    if (!facility.unregisterMissionAssignment(missionID))
    {
        std::cout << "\nUnable to abandon mission assignment.\n";
        return;
    }

    std::cout << "\nMission assignment abandoned.\n";
    std::cout << "All assigned staff have been released.\n";
}

// ============================================================
// Mission Staffing Validation
// ============================================================

bool Game::hasRequiredMissionStaff(const Mission* mission) const
{
    if (mission == nullptr)
    {
        return false;
    }

    return facility.getMissionAssignedStaffCount(mission->getMissionID())
        >= mission->getRequiredStaff();
}

// ============================================================
// Mission Progression
// ============================================================


// ============================================================
// Mission Progression
// ============================================================

void Game::processMissionProgress()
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


// ============================================================
// Completed Mission Processing
// ============================================================


void Game::processCompletedMissions()
{
    for (Mission& mission : missionDatabase.getMissions())
    {
        if (!mission.getIsCompleted())
        {
            continue;
        }

        if (mission.getOutcome() == MissionOutcome::Pending)
        {
            int totalProficiency = 0;
            int specialistCount = 0;

            std::vector<int> assignedStaffIDs =
                facility.getMissionAssignedStaffIDs(mission.getMissionID());

            for (int staffID : assignedStaffIDs)
            {
                Staff* staff = facility.findStaffById(staffID);

                MissionSpecialist* specialist =
                    dynamic_cast<MissionSpecialist*>(staff);

                if (specialist != nullptr)
                {
                    totalProficiency += specialist->getMissionProficiency();
                    specialistCount++;
                }
            }

            int averageProficiency = 0;

            if (specialistCount > 0)
            {
                averageProficiency = totalProficiency / specialistCount;
            }

            mission.calculateOutcome(averageProficiency);
        }

        // Release assigned staff and remove the assignment record.
        if (!facility.unregisterMissionAssignment(mission.getMissionID()))
        {
            continue;
        }

        // Display the mission outcome.
        std::cout << "Mission Outcome: "
            << mission.getOutcomeName() << '\n';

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

        // Display the mission reward summary.
        std::cout << "\n"
            << "=============================="
            << Helper::EMERALD
            << " MISSION REWARDS "
            << Helper::RESET << "====\n";

        std::cout << "Mission: "
            << mission.getMissionName() << '\n';

        std::cout << "Credits Received: "
            << creditsEarned << '\n';

        std::cout << "Research Received: "
            << researchEarned << '\n';

        std::cout << "Assigned staff have returned to the facility.\n";

        std::cout << Helper::EMERALD
            << "===================================================================="
            << Helper::RESET << '\n';
    }
}
