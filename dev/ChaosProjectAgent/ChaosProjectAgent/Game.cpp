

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
            if (!asphodelUnlocked)
            {
                // Initialize the master anomaly catalog.
                AnomalyDatabase database;
                database.initializeCatalog();

                // Retrieve AX008 from the master catalog.
                const Anomaly* asphodel =
                    database.getAnomalyById(8);

                if (asphodel != nullptr)
                {
                    // Register Asphodel with the facility.
                    if (registerDiscoveredAnomaly(*asphodel))
                    {
                        asphodelUnlocked = true;

                        std::cout << "\n";
                        std::cout << "========================================\n";
                        std::cout << "      RESTRICTED ARCHIVE UNLOCKED       \n";
                        std::cout << "========================================\n";
                        std::cout << Helper::PURPLE << "AX008 // ASPHODEL\n" << Helper::RESET;
                        std::cout << "Access authorization accepted.\n";
                        std::cout << "New console entry detected.\n";
                    }
                }
                else
                {
                    std::cout << "\nERROR: AX008 NOT FOUND IN MASTER CATALOG.\n";
                }
            }
            else
            {
                std::cout << "\nRestricted archive already unlocked.\n";
            }

            break;
        }
        case SECRET_CONSOLE_CODE:
            runSecretConsole();
            break;
        case 1:
            displayFacilityStatus();
            break;

        case 2:
            displayAnomalyRegistry();
            break;

        case 3:
            displayAnomalyViewer();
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
            std::cout << "\nCampaign functionality is coming soon.\n";
            break;

        case 13:
            isRunning = false;
            std::cout << "\nShutting down facility systems...\n";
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

// Run the restricted secret console.
void Game::runSecretConsole()
{
    bool secretConsoleRunning = true;

    while (secretConsoleRunning)
    {
        Helper::ClearConsoleWindow();

        std::cout << "\n";
        std::cout << "\n=========================== anomaly//containment ==\n";
        std::cout << "===================================================\n";
        std::cout << "            FOUNDATION INTERNAL TERMINAL              \n";
        std::cout << "                 RESTRICTED ACCESS                  \n";
        std::cout << "===================================================\n";

        std::cout << "\n";
        std::cout << "  1. System Diagnostics\n";
        std::cout << "  2. Archived Message\n";

        // Display the restricted archive only after unlocking AX008.
        if (asphodelUnlocked)
        {
            std::cout << "  3. Restricted Archive: AX008\n";
        }

        std::cout << "  4. Return to Facility\n";

        std::cout << "\n";
        std::cout << "---------------------------------------------------\n";
        std::cout << "WARNING: UNLISTED INTERFACE DETECTED\n";
        std::cout << "---------------------------------------------------\n";

        std::cout << "\nSelect an option: ";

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
            std::cout << "\nSYSTEM DIAGNOSTICS\n";
            std::cout << "----------------------------------\n";
            std::cout << "Facility connection: ACTIVE\n";
            std::cout << "Archive connection: ACTIVE\n";
            std::cout << "Security protocols: ACTIVE\n";
            std::cout << "Unresolved discrepancy: 1\n";
            std::cout << "Terminal status: OPERATIONAL\n";
            Helper::PauseConsoleWindow();
            break;

        case 2:
            std::cout << "\nARCHIVED MESSAGE\n";
            std::cout << "----------------------------------\n";
            std::cout << "The facility remembers what the\n";
            std::cout << "personnel files have forgotten.\n\n";
            std::cout << "If you are reading this terminal,\n";
            std::cout << "then it has already recognized you.\n\n";
            std::cout << "Do not attempt to identify the source\n";
            std::cout << "of the additional system activity.\n";
            Helper::PauseConsoleWindow();
            break;

        case 3:
            if (asphodelUnlocked)
            {
                std::cout << "\nRESTRICTED ARCHIVE // AX008\n";
                std::cout << "----------------------------------\n";

                AnomalyDatabase database;
                database.initializeCatalog();

                const Anomaly* asphodel =
                    database.getAnomalyById(8);

                if (asphodel != nullptr)
                {
                    std::cout << asphodel->getAnomalyName() << "\n\n";
                    std::cout << asphodel->getAnomalyDescription() << "\n";

                    displayAnomalyArt("AX008");
                }
                else
                {
                    std::cout << "ERROR: AX008 RECORD NOT FOUND.\n";
                }

                Helper::PauseConsoleWindow();
            }
            else
            {
                std::cout << "\nACCESS DENIED.\n";
                Helper::PauseConsoleWindow();
            }

            break;

        case 4:
            secretConsoleRunning = false;
            std::cout << "\nReturning to facility interface...\n";
            break;

        default:
            std::cout << "\nInvalid selection.\n";
            Helper::PauseConsoleWindow();
            break;
        }
    }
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
    
    std::cout << "\n==========================" << Helper::ELECTRIC_BLUE << " ANOMALY INFORMATION " << Helper::RESET << "====\n\n";

    // Display the compact anomaly artwork.
    Subject::displayIcon(anomalyID);

    // Display the anomaly information.
    anomaly->displayInfo();

    std::cout << "\nDescription:\n";
    std::cout << anomaly->getAnomalyDescription() << "\n";

    std::cout << "\n==================================================\n";
    
}


// Display the collected anomaly viewer.
void Game::displayAnomalyViewer()
{
    const std::vector<Anomaly>& anomalies = facility.getAnomalies();

    if (anomalies.empty())
    {
        std::cout << "\nNo collected anomalies available.\n";
        return;
    }

    // Keep the viewer open until the player exits or selects an anomaly.
    while (true)
    {
        std::cout << "\n=========================="
            << Helper::ELECTRIC_BLUE
            << " COLLECTED ANOMALIES "
            << Helper::RESET
            << "====\n\n";

        // Display collected anomalies with selection numbers.
        for (size_t i = 0; i < anomalies.size(); i++)
        {
            const Anomaly& anomaly = anomalies[i];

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

            std::cout << numericID << " - "
                << anomalyID << " - "
                << anomaly.getAnomalyName() << "\n";
        }

        std::cout << "\n===================================================\n";

        std::string selectedID;

        std::cout << "\nEnter Anomaly ID to view (or 0 to return): ";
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
                std::toupper(static_cast<unsigned char>(character)));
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

        for (size_t i = 0; i < anomalies.size(); i++)
        {
            const Anomaly& anomaly = anomalies[i];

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

            // Accept the numbered selection, full AX ID, or numeric ID.
            std::string numberedSelection = std::to_string(numericID);
            std::string numericSelection = currentID.substr(2);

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
            std::cout << "\nAnomaly not found in collected registry.\n";
            continue;
        }

        std::cout << "\n==============================="
            << Helper::ELECTRIC_BLUE
            << " ANOMALY ARTWORK "
            << Helper::RESET
            << "====\n";

        std::cout << "Selected: " << selectedID << "\n\n";

        // Display the selected anomaly's full ASCII artwork.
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
    // Define the artwork display panel dimensions.
    const short panelStart = 60;
    const short panelTop = 2;
    const short panelWidth = 119;
    const short panelHeight = 200;

    // Retrieve the current console dimensions.
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO screenInfo;

    if (GetConsoleScreenBufferInfo(console, &screenInfo))
    {
        // Display the current console dimensions for diagnostics.
        std::cout << "\nBuffer Height: " << screenInfo.dwSize.Y;
        std::cout << "\nWindow Height: "
            << screenInfo.srWindow.Bottom
            - screenInfo.srWindow.Top + 1;

        // Preserve the current console width.
        COORD bufferSize = screenInfo.dwSize;

        // Expand the console buffer to accommodate the artwork.
        if (bufferSize.Y < 250)
        {
            bufferSize.Y = 250;
        }

        SetConsoleScreenBufferSize(console, bufferSize);
    }

    // Display the artwork heading.
    Helper::MoveCursor(60, 0);

    std::cout << "================================"
        << Helper::ELECTRIC_BLUE
        << " ANOMALY INFO "
        << Helper::RESET
        << "====";


    // Capture the selected anomaly artwork.
    std::ostringstream artworkOutput;

    std::streambuf* originalOutput = std::cout.rdbuf(
        artworkOutput.rdbuf());

    Subject::displaySubject(anomalyID);

    std::cout.rdbuf(originalOutput);

    // Prepare the captured artwork for display.
    std::istringstream artworkInput(artworkOutput.str());

    std::string artworkLine;
    short displayRow = 2;

    while (std::getline(artworkInput, artworkLine))
    {
        // Stop displaying artwork when the panel reaches its height limit.
        if (displayRow >= panelTop + panelHeight)
        {
            break;
        }

        // Prevent artwork from wrapping into the left panel.
        if (artworkLine.length() > panelWidth)
        {
            artworkLine.resize(panelWidth);
        }

        // Display the artwork within the defined panel.
        Helper::MoveCursor(panelStart, displayRow++);
        std::cout << artworkLine;
    }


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

    std::cout << "==========================="
        << Helper::ELECTRIC_BLUE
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

    std::cout << "==================================================";
    
    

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

        std::cout << "========================="
            << Helper::ELECTRIC_BLUE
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

        std::cout << "==================================================";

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

    std::cout << "================================"
        << Helper::ELECTRIC_BLUE
        << " ADVANCING DAY "
        << Helper::RESET
        << Helper::EMERALD << ">"
        << Helper::LEMON << ">"
        << Helper::TANGERINE << ">"
        << Helper::RESET;

    // Capture the output generated by daily facility processing.
    std::ostringstream dailyReport;

    // Temporarily redirect console output into the daily report.
    std::streambuf* originalCout = std::cout.rdbuf(dailyReport.rdbuf());

    // Process the new in-game day.
    facility.advanceDay();
    processMissionProgress();
    processCompletedMissions();

    // Restore normal console output.
    std::cout.rdbuf(originalCout);

    // Display the successful day advancement message.
    Helper::MoveCursor(60, 2);

    std::cout << Helper::EMERALD
        << "Day advanced successfully!"
        << Helper::RESET;

    // Capture output generated by completed anomaly research.
    std::ostringstream researchReport;

    // Temporarily redirect console output into the research report.
    originalCout = std::cout.rdbuf(researchReport.rdbuf());

    processCompletedAnomalyResearch();

    // Restore normal console output.
    std::cout.rdbuf(originalCout);
    // Clear the daily processing output before displaying updated information.
    Helper::ClearRightPanel();

    // Display updated facility statistics.
    facility.displayStatus();

    // Prepare the captured daily report for display.
    std::istringstream reportInput(dailyReport.str());

    std::string reportLine;
    short reportRow = 12;

    // Display each daily report line in the right-hand panel.
    while (std::getline(reportInput, reportLine))
    {
        Helper::MoveCursor(60, reportRow++);
        std::cout << reportLine;
    }

    // Prepare the captured research report for display.
    std::istringstream researchInput(researchReport.str());

    std::string researchLine;

    // Continue displaying beneath the daily operations report.
    while (std::getline(researchInput, researchLine))
    {
        Helper::MoveCursor(60, reportRow++);
        std::cout << researchLine;
    }

    // Display the updated anomaly registry beneath facility status.
    facility.displayAnomalies(14);
}

// =================== Staff Management =======================


// Allow the player to recruit a new staff member.
void Game::hireStaff()

{
    // Track the current row in the right-hand panel.
    short displayRow = 0;

    // Display the recruitment heading.
    Helper::MoveCursor(60, displayRow++);

    std::cout << "============================"
        << Helper::ELECTRIC_BLUE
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
    std::cout << "===================================================";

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

    std::cout << "=============================="
        << Helper::ELECTRIC_BLUE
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
        std::cout << "\nThe Operations Center must be completed "
            << "to access Field Operations.\n";
        return;
    }

    int choice;

    do
    {
        
        std::cout << "\n=================" << Helper::ELECTRIC_BLUE << " FIELD OPERATIONS " << Helper::RESET << "====\n";
        std::cout << "[1] Mission Board\n";
        std::cout << "[2] Active Missions\n";
        std::cout << "[3] Return to Main Menu\n";
        std::cout << Helper::ELECTRIC_BLUE << "===================================================\n" << Helper::RESET;
       
        
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        switch (choice)
        {
        case 1:
            displayMissionBoard();
            break;

        case 2:
            displayActiveMissions();
            break;

        case 3:
            std::cout << "\nReturning to Main Menu...\n";
            break;

        default:
            std::cout << "\nInvalid choice. Please try again.\n";
        }

    } while (choice != 3);

    
}

// ============================================================
// Mission Board
// ============================================================

void Game::displayMissionBoard()
{
    
    std::cout << "\n================================" << Helper::ELECTRIC_BLUE << " MISSION BOARD " << Helper::RESET << "====\n";

    for (const Mission& mission : missionDatabase.getMissions())
    {
        if (mission.getIsActive() || mission.getIsCompleted())
            continue;

        std::cout << "\nMission ID: " << mission.getMissionID();
        std::cout << "\nName: " << mission.getMissionName();
        std::cout << "\nLocation: " << mission.getMissionLocation();
        std::cout << "\nStaff Required: " << mission.getRequiredStaff();
        std::cout << "\nDifficulty: " << mission.getDifficulty() << "/5";
        std::cout << "\nDuration: " << mission.getDuration() << " days";
        std::cout << "\nCredit Reward: " << mission.getCreditReward();
        std::cout << "\nResearch Reward: " << mission.getResearchReward();
        std::cout << "\nDescription: " << mission.getMissionDescription();
        std::cout << "\n---------------------------------------------------\n";
        
    }

    int choice;

    std::cout << "\n[1] Select a Mission";
    std::cout << "\n[2] Return";
    std::cout << "\nEnter your choice: ";
    std::cin >> choice;

    if (choice == 1)
    {
        selectMission();
    }
}

// ============================================================
// Active Missions Display
// ============================================================

void Game::displayActiveMissions() const
{
    std::cout << "\n==============================" << Helper::ELECTRIC_BLUE << " ACTIVE MISSIONS " << Helper::RESET << "====\n";

    bool activeMissionsFound = false;

    for (const Mission& mission : missionDatabase.getMissions())
    {
        if (!mission.getIsActive())
        {
            continue;
        }

        activeMissionsFound = true;

        std::cout << "\nMission ID: " << mission.getMissionID();
        std::cout << "\nMission: " << mission.getMissionName();
        std::cout << "\nLocation: " << mission.getMissionLocation();
        std::cout << "\nDays Remaining: " << mission.getDaysRemaining();
        std::cout << "\nAssigned Staff: "
            << facility.getMissionAssignedStaffCount(mission.getMissionID());
        std::cout << "\n---------------------------------------------------\n";
        
    }

    if (!activeMissionsFound)
    {
        std::cout << "\nThere are currently no active missions.\n";
    }
}

// ============================================================
// Mission Selection
// ============================================================

void Game::selectMission()
{
    int missionID;

    std::cout << "\nEnter the ID of the mission you wish to inspect: ";
    std::cin >> missionID;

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

    std::cout << "\nMission selected: "
        << mission->getMissionName() << "\n";
    std::cout << "Location: " << mission->getMissionLocation() << "\n";
    std::cout << "Duration: " << mission->getDuration() << " days\n";
    std::cout << "Staff Required: " << mission->getRequiredStaff() << "\n";
    std::cout << "Difficulty: " << mission->getDifficulty() << "/5\n";
    std::cout << "Credit Reward: " << mission->getCreditReward() << "\n";
    std::cout << "Research Reward: " << mission->getResearchReward() << "\n";

    int choice;

    
    std::cout << "\n============================" << Helper::ELECTRIC_BLUE << "MISSION DEPLOYMENT " << Helper::RESET << "====\n";
    std::cout << "[1] Launch Mission\n";
    std::cout << "[2] Cancel\n";
    std::cout << Helper::ELECTRIC_BLUE << "===================================================\n" << Helper::RESET;
    
    std::cout << "Enter your choice: ";
    std::cin >> choice;

    switch (choice)
    {
    case 1:
        std::cout << "\nMission deployment selected.\n";

        assignMissionStaff(mission);

        if (!facility.hasMissionAssignment(mission->getMissionID()))
        {
            std::cout << "\nMission deployment cancelled.\n";
            break;
        }

        if (!hasRequiredMissionStaff(mission))
        {
            std::cout << "\nMission deployment cancelled.\n";
            std::cout << "Insufficient staff assigned.\n";
            break;
        }

        if (mission->startMission())
        {
            std::cout << "\nMission successfully deployed!\n";
            std::cout << "Mission: " << mission->getMissionName() << "\n";
            std::cout << "Duration: " << mission->getDuration() << " days\n";
        }
        else
        {
            std::cout << "\nMission deployment failed.\n";
        }
        break;

    case 2:
        std::cout << "\nMission selection cancelled.\n";
        break;

    default:
        std::cout << "\nInvalid choice. Returning to Mission Board.\n";
        break;
    }
}

// ============================================================
// Available Mission Staff
// ============================================================

void Game::displayAvailableMissionStaff() const
{
    
    std::cout << "\n======================" << Helper::ELECTRIC_BLUE << " AVAILABLE MISSION STAFF " << Helper::RESET << "====\n";

    bool availableStaffFound = false;

    for (const Staff* staff : facility.getStaffRoster())
    {
        if (!facility.isStaffAvailable(staff->getStaffId()))
        {
            continue;
        }

        availableStaffFound = true;

        std::cout << "\nStaff ID: " << staff->getStaffId();
        std::cout << "\nName: " << staff->getStaffName();
        std::cout << "\nSkill Level: " << staff->getSkillLevel();
        std::cout << "\nCondition: " << staff->getStaffCondition();
        std::cout << "\n---------------------------------------------------\n";
    }

    if (!availableStaffFound)
    {
        std::cout << "\nNo staff members are currently available.\n";
    }
}

// ============================================================
// Mission Staff Assignment
// ============================================================

void Game::assignMissionStaff(Mission* mission)
{
    if (mission == nullptr)
    {
        std::cout << "\nInvalid mission.\n";
        return;
    }

    if (!facility.hasMissionAssignment(mission->getMissionID()))
    {
        if (!facility.registerMissionAssignment(mission->getMissionID()))
        {
            std::cout << "\nUnable to register mission assignment.\n";
            return;
        }
    }
    
    std::cout << "\n=====================" << Helper::ELECTRIC_BLUE << " MISSION STAFF ASSIGNMENT " << Helper::RESET << "====\n";
    std::cout << "Mission: " << mission->getMissionName() << "\n";
    std::cout << "Staff Required: " << mission->getRequiredStaff() << "\n";

    while (facility.getMissionAssignedStaffCount(mission->getMissionID())
        < mission->getRequiredStaff())
    {
        std::cout << "\nCurrently Assigned: "
            << facility.getMissionAssignedStaffCount(mission->getMissionID())
            << "\n";

        displayAvailableMissionStaff();

        int staffID;

        std::cout << "\nEnter a Staff ID to assign (0 to finish, -1 to abandon): ";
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

            std::cout << "\nStaff assignment finished.\n";
            return;
        }

        if (!facility.assignStaffToMission(mission->getMissionID(), staffID))
        {
            std::cout << "\nUnable to assign staff member. Check the ID and availability.\n";
            continue;
        }

        std::cout << "\nStaff member successfully assigned.\n";
    }

    std::cout << "\nAll required mission staff have been assigned.\n";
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

void Game::processMissionProgress()
{
    for (Mission& mission : missionDatabase.getMissions())
    {
        if (!mission.getIsActive())
        {
            continue;
        }

        mission.advanceMission();

        std::cout << "\nMission Progress: "
            << mission.getMissionName()
            << " | Days Remaining: "
            << mission.getDaysRemaining() << "\n";

        if (mission.getIsCompleted())
        {
            std::cout << "\nMission completed: "
                << mission.getMissionName() << "\n";
        }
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

        std::cout << "Mission Outcome: "
            << mission.getOutcomeName() << "\n";

        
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

        
        std::cout << "\n==============================" << Helper::EMERALD << " MISSION REWARDS " << Helper::RESET << "====\n";
        std::cout << "Mission: " << mission.getMissionName() << "\n";
        std::cout << "Credits Received: "
            << creditsEarned << "\n";
        std::cout << "Research Received: "
            << researchEarned << "\n";
        std::cout << "Assigned staff have returned to the facility.\n";
        std::cout << Helper::EMERALD << "===================================================\n" << Helper::RESET;
        
    }
}