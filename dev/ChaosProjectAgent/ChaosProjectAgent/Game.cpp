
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

    while (isRunning)
    {
        displayMainMenu();

        int choice = getMenuChoice();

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

        // Pause after displaying the results.
        if (isRunning)
        {
            Helper::PauseConsoleWindow();
            Helper::ClearConsoleWindow();
        }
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
    
    std::cout << "\n==========================" << Helper::ELECTRIC_BLUE << " ANOMALY MAINTENANCE " << Helper::RESET << "====\n";

    // Display the anomalies so the player can choose one.
    facility.displayAnomalies();

    std::cout << "\nEnter the ID of the anomaly to maintain: ";
    int anomalyId = getMenuChoice();

    if (anomalyId == -1)
    {
        std::cout << "\nInvalid anomaly ID input.\n";
        return;
    }

    // Set the amount of stability restored by maintenance.
    const int repairAmount = 25;

    // Attempt maintenance through the Facility system.
    if (facility.performAnomalyMaintenance(anomalyId, repairAmount))
    {
        std::cout << "\nMaintenance completed successfully!\n";
    }
    else
    {
        std::cout << "\nMaintenance failed. Verify the anomaly ID and facility resources.\n";
    }

    // Display the updated facility information.
    std::cout << "\nUpdated Facility Status:\n";
    facility.displayStatus();

    std::cout << "\nUpdated Anomaly Registry:\n";
    facility.displayAnomalies();
}

// Display the full artwork for a selected anomaly.
void Game::displayAnomalyArt(const std::string& anomalyID)
{
    
    std::cout << "\n================================" << Helper::ELECTRIC_BLUE << " ANOMALY INFO " << Helper::RESET << "====\n\n";

    Subject::displaySubject(anomalyID);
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
    
    std::cout << "\n===========================" << Helper::ELECTRIC_BLUE << " FACILITY UPGRADES " << Helper::RESET << "====\n";

    // Display upgrade options and their requirements.
    for (int i = 0; i < 4; i++)
    {
        std::cout << i + 1 << ". " << upgradeNames[i]
            << " | Cost: " << facility.getUpgradeCost(i)
            << " Credits \n\t| Staff: "
            << facility.getUpgradeRequiredStaff(i)
            << " | Duration: "
            << facility.getUpgradeDuration(i)
            << " Days\n";
    }

    std::cout << "5. Return to Main Menu\n";
    std::cout << "==================================================\n";
    
    

    facility.displayFacilityUpgrades();

    std::cout << "\nSelect an upgrade: ";
    int choice = getMenuChoice();

    if (choice == 5)
    {
        return;
    }

    if (choice < 1 || choice > 4)
    {
        std::cout << "\nInvalid upgrade selection.\n";
        return;
    }

    int upgradeType = choice - 1;

    if (facility.startFacilityUpgrade(upgradeType))
    {
        std::cout << "\nFacility upgrade project started successfully!\n";
    }
    else
    {
        std::cout << "\nUnable to start upgrade. Check credits, staff availability, "
            "upgrade level, or active projects.\n";
    }

    facility.displayStatus();
    facility.displayStaffRoster();
    facility.displayFacilityUpgrades();
}

// ================= Facility Department Management ============

void Game::manageFacilityDepartments()
{
    int choice = 0;

    while (choice != 11)
    {
        std::cout << "\n=========================" << Helper::ELECTRIC_BLUE << " FACILITY DEPARTMENTS " << Helper::RESET << "====\n";
        std::cout << "Credits Available: "
            << facility.getCredits() << "\n\n";

        facility.displayFacilityDepartments();

        std::cout << "\n[1-10] Construct a Department\n";
        std::cout << "[11] Return to Main Menu\n";

        std::cout << "\nEnter your choice: ";
        std::cin >> choice;

        if (choice >= 1 && choice <= 10)
        {
            int department_type = choice - 1;

            if (facility.startDepartmentConstruction(department_type))
            {
                std::cout << "\nDepartment construction started successfully!\n";

                facility.displayStaffRoster();
            }
            else
            {
                std::cout << "\nUnable to start department construction.\n";
                std::cout << "Check your credits, available staff, and department status.\n";
            }
        }
        else if (choice == 11)
        {
            std::cout << "\nReturning to the main menu...\n";
        }
        else
        {
            std::cout << "\nInvalid selection. Please try again.\n";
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
    std::cout << "\n================================" << Helper::ELECTRIC_BLUE 
        << " ADVANCING DAY " << Helper::RESET << Helper::EMERALD 
        << ">" << Helper::LEMON << ">" << Helper::TANGERINE << ">\n" << Helper::RESET;

    facility.advanceDay();
    processMissionProgress();
    processCompletedMissions();

    std::cout << "\nDay advanced successfully!\n";
    processCompletedAnomalyResearch();
    // Display the results of daily processing.
    facility.displayStatus();

    std::cout << "\nUpdated Anomaly Registry:\n";
    facility.displayAnomalies();
}

// =================== Staff Management =======================


// Allow the player to recruit a new staff member.
void Game::hireStaff()
{
    std::cout << "\n============================" << Helper::ELECTRIC_BLUE << " STAFF RECRUITMENT " << Helper::RESET << "====\n";
    std::cout << "1. Researcher (200 Credits)\n";
    std::cout << "2. Technician (150 Credits)\n";
    std::cout << "3. Containment Specialist (200 Credits)\n";
    std::cout << "4. Security Officer (200 Credits)\n";
    std::cout << "5. Medical Officer (250 Credits)\n";
    std::cout << "6. Mission Specialist (300 Credits)\n";
    std::cout << "===================================================\n";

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
        std::cout << "\nInvalid specialization selection.\n";
        return;
    }

    std::string staffName;

    std::cout << "\nEnter the staff member's name: ";

    if (!std::getline(std::cin, staffName) || staffName.empty())
    {
        std::cout << "\nInvalid staff name.\n";
        return;
    }

    // Automatically generate staff skill based on facility development.
    int skillLevel = StaffSkillGenerator::generateSkill(
        facility,
        choice
    );

    // Display the recruit's generated skill.
    std::cout << "\nGenerated Staff Skill: "
        << skillLevel << "/20\n";

    int missionProficiency = 0;

    if (choice == 6)
    {
        std::cout << "Enter mission proficiency (0-100): ";
        missionProficiency = getMenuChoice();

        if (missionProficiency < 0 || missionProficiency > 100)
        {
            std::cout << "\nInvalid mission proficiency.\n";
            return;
        }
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
        std::cout << "\nStaff member hired successfully!\n";
    }
    else
    {
        std::cout << "\nHiring failed. Check available credits.\n";
    }

    facility.displayStatus();
    facility.displayStaffRoster();
}


// Allow the player to dismiss an available staff member.
void Game::dismissStaff()
{
    
    std::cout << "\n==============================" << Helper::ELECTRIC_BLUE << " STAFF DISMISSAL " << Helper::RESET << "====\n";

    facility.displayStaffRoster();

    std::cout << "\nEnter the ID of the staff member to dismiss: ";
    int staffId = getMenuChoice();

    if (staffId < 1)
    {
        std::cout << "\nInvalid staff ID.\n";
        return;
    }

    if (facility.dismissStaff(staffId))
    {
        std::cout << "\nStaff member dismissed successfully!\n";
    }
    else
    {
        std::cout << "\nDismissal failed. Verify the staff ID and assignment status.\n";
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