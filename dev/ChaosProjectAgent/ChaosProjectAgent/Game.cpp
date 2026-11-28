
#include "Game.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include "Researcher.h"
#include "Technician.h"
#include "ContainmentSpecialist.h"
#include "SecurityOfficer.h"
#include "MedicalOfficer.h"
#include "Helper.h"
#include "Subject.h"
#include "SubjectIcon.h"
#include "ArchiveInitializer.h"
#include "AnomalyDossierDisplay.h"

// ============================================================
// Game.cpp
// Purpose: Implements the main game loop, menu navigation,
//          player interactions, staff management, anomaly
//          maintenance, and facility upgrades.
// ============================================================

// ================= Internal Helper Functions ================

namespace
{
    // Read and validate an integer menu choice.
    int getMenuChoice()
    {
        std::string input;

        if (!std::getline(std::cin, input))
        {
            return 11;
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
    Archive::initializeArchive(archiveDatabase);
}

// ================== Anomaly Discovery ========================

// Register a newly discovered anomaly and collect its dossier.
bool Game::registerDiscoveredAnomaly(const Anomaly& anomaly)
{
    // Get the numeric anomaly ID.
    int anomalyID = anomaly.getAnomalyId();

    // Ensure the ID can be represented as a three-digit designation.
    if (anomalyID < 1 || anomalyID > 999)
    {
        return false;
    }

    // Generate the corresponding dossier ID.
    std::string idNumber = std::to_string(anomalyID);

    std::string dossierID =
        "AX" + std::string(3 - idNumber.length(), '0') + idNumber;

    // Verify the dossier exists in the archive.
    if (archiveDatabase.findDossierById(dossierID) == nullptr)
    {
        return false;
    }

    // Prevent duplicate live anomaly registration.
    if (facility.findAnomalyById(anomalyID) != nullptr)
    {
        return false;
    }

    // Prevent duplicate dossier collection.
    const auto& collectedDossiers = facility.getCollectedDossierIDs();

    if (std::find(
        collectedDossiers.begin(),
        collectedDossiers.end(),
        dossierID) != collectedDossiers.end())
    {
        return false;
    }

    // Register the live anomaly.
    if (!facility.addAnomaly(anomaly))
    {
        return false;
    }

    // Immediately collect its corresponding dossier.
    if (!facility.addCollectedDossier(dossierID))
    {
        return false;
    }

    return true;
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
        case 1:
            displayFacilityStatus();
            break;

        case 2:
            displayAnomalyRegistry();
            break;

        case 3:
            displayDossierMenu();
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
            std::cout << "\nCampaign functionality is coming soon.\n";
            break;

        case 11:
            isRunning = false;
            std::cout << "\nShutting down facility systems...\n";
            break;

        default:
            std::cout << "\nInvalid selection. Please try again.\n";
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
    std::cout << "\n========= anomaly//containment ====================\n";
    std::cout << "1. View Facility Status\n";
    std::cout << "2. View Anomaly Registry\n";
    std::cout << "3. View Anomaly Dossiers\n";
    std::cout << "4. View Staff Roster\n";
    std::cout << "5. Hire Staff\n";
    std::cout << "6. Dismiss Staff\n";
    std::cout << "7. Perform Anomaly Maintenance\n";
    std::cout << "8. Advance Day\n";
    std::cout << "9. Facility Upgrades\n";
    std::cout << "10. Start Campaign (Coming Soon)\n";
    std::cout << "11. Exit\n";
    std::cout << "===================================================\n";
    std::cout << "Select an option: ";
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

// Display the facility staff roster.
void Game::displayStaffRoster()
{
    facility.displayStaffRoster();
}

// ================= Anomaly Maintenance =======================

// Allow the player to perform anomaly maintenance.
void Game::performAnomalyMaintenance()
{
    std::cout << "\n========== ANOMALY MAINTENANCE =====================\n";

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

// ==================== Dossier Menu ==========================

// Display the anomaly dossier menu.
void Game::displayDossierMenu()
{
    int choice;

    do
    {
        std::cout << "\n========== ANOMALY DOSSIERS ==========\n\n";
        std::cout << "1. Browse Collected Dossiers\n";
        std::cout << "2. Return to Main Menu\n";
        std::cout << "\nSelect an option: ";

        choice = getMenuChoice();

        switch (choice)
        {
        case 1:
            displayCollectedDossiers();
            break;

        case 2:
            return;

        default:
            std::cout << "\nInvalid selection. Please try again.\n";
            break;
        }

    } while (choice != 2);
}



// Display and navigate the collected anomaly dossiers.
void Game::displayCollectedDossiers()
{
    const auto& dossierIDs = facility.getCollectedDossierIDs();

    if (dossierIDs.empty())
    {
        std::cout << "\nNo anomaly dossiers have been collected.\n";
        return;
    }

    int choice;

    do
    {
        std::cout << "\n========== COLLECTED DOSSIERS ==========\n\n";

        for (size_t i = 0; i < dossierIDs.size(); ++i)
        {
            const Archive::AnomalyDossier* dossier =
                archiveDatabase.findDossierById(dossierIDs[i]);

            std::cout << i + 1 << ". ";

            if (dossier != nullptr)
            {
                std::cout << dossier->id << " - "
                    << dossier->designation << '\n';
            }
            else
            {
                std::cout << dossierIDs[i]
                    << " - Dossier record unavailable\n";
            }
        }

        std::cout << "\n0. Return to Dossier Menu\n";
        std::cout << "\nSelect a dossier: ";

        choice = getMenuChoice();

        if (choice == 0)
        {
            return;
        }

        if (choice < 1 || choice > static_cast<int>(dossierIDs.size()))
        {
            std::cout << "\nInvalid selection. Please try again.\n";
            continue;
        }

        displayIndividualDossier(dossierIDs[choice - 1]);

    } while (true);
}


// Display the menu for an individual anomaly dossier.
void Game::displayIndividualDossier(const std::string& anomalyID)
{
    int choice;

    do
    {
        const Archive::AnomalyDossier* dossier =
            archiveDatabase.findDossierById(anomalyID);

        std::cout << "\n========== ANOMALY DOSSIER ==========\n\n";

        if (dossier == nullptr)
        {
            std::cout << "Dossier record unavailable.\n";
            return;
        }

        std::cout << dossier->id << " - "
            << dossier->designation << "\n\n";

        std::cout << "1. View Full Dossier\n";
        std::cout << "2. View Anomaly Artwork\n";
        std::cout << "3. Return to Collected Dossiers\n";
        std::cout << "4. Return to Main Menu\n";

        std::cout << "\nSelect an option: ";

        choice = getMenuChoice();

        switch (choice)
        {
        case 1:
            Archive::displayDossier(*dossier);
            break;

        case 2:
            displayDossierArtwork(anomalyID);
            break;

        case 3:
            return;

        case 4:
            return;

        default:
            std::cout << "\nInvalid selection. Please try again.\n";
            break;
        }

    } while (true);
}

// Display the full artwork for a selected anomaly.
void Game::displayDossierArtwork(const std::string& anomalyID)
{
    std::cout << "\n========== ANOMALY ARTWORK ==========\n\n";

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

    std::cout << "\n========== FACILITY UPGRADES =====================\n";

    // Display upgrade options and their requirements.
    for (int i = 0; i < 4; i++)
    {
        std::cout << i + 1 << ". " << upgradeNames[i]
            << " | Cost: " << facility.getUpgradeCost(i)
            << " Credits | Staff: "
            << facility.getUpgradeRequiredStaff(i)
            << " | Duration: "
            << facility.getUpgradeDuration(i)
            << " Days\n";
    }

    std::cout << "5. Return to Main Menu\n";
    std::cout << "===============================================\n";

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

        // Only process dossier research for now.
        if (research->getResearchType() != ResearchType::Dossier)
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

        // Generate the corresponding dossier ID.
        std::string idNumber = std::to_string(anomalyID);

        std::string dossierID =
            "AX" + std::string(3 - idNumber.length(), '0') + idNumber;

        // Retrieve a copy of the dossier.
        Archive::AnomalyDossier dossier;

        if (!archiveDatabase.getDossierCopy(dossierID, dossier))
        {
            continue;
        }

        // Get the dossier category to unlock.
        const std::string& unlockedField = research->getUnlockedField();

        // Check whether the field has already been unlocked.
        if (std::find(
            dossier.revealedFields.begin(),
            dossier.revealedFields.end(),
            unlockedField) != dossier.revealedFields.end())
        {
            // Remove the project because its reward is already applied.
            facility.completeAnomalyResearch(researchID);

            continue;
        }

        // Reveal the researched dossier field.
        dossier.revealedFields.push_back(unlockedField);

        // Save the updated dossier to the archive.
        if (!archiveDatabase.updateDossier(dossier))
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
    std::cout << "\n========== ADVANCING DAY =====================\n";

    facility.advanceDay();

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
    std::cout << "\n========== STAFF RECRUITMENT =====================\n";
    std::cout << "1. Researcher (200 Credits)\n";
    std::cout << "2. Technician (150 Credits)\n";
    std::cout << "3. Containment Specialist (200 Credits)\n";
    std::cout << "4. Security Officer (200 Credits)\n";
    std::cout << "5. Medical Officer (250 Credits)\n";
    std::cout << "==================================================\n";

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

    default:
        std::cout << "\nInvalid specialization selection.\n";
        return;
    }

    std::cout << "\nEnter a staff ID: ";
    int staffId = getMenuChoice();

    if (staffId < 1)
    {
        std::cout << "\nInvalid staff ID.\n";
        return;
    }

    std::string staffName;

    std::cout << "Enter the staff member's name: ";

    if (!std::getline(std::cin, staffName) || staffName.empty())
    {
        std::cout << "\nInvalid staff name.\n";
        return;
    }

    std::cout << "Enter skill level (1-20): ";
    int skillLevel = getMenuChoice();

    if (skillLevel < 1 || skillLevel > 20)
    {
        std::cout << "\nInvalid skill level.\n";
        return;
    }

    std::unique_ptr<Staff> newStaff;

    // Create the appropriate staff specialization.
    switch (choice)
    {
    case 1:
        newStaff = std::make_unique<Researcher>(
            staffId, staffName, hiringCost, skillLevel);
        break;

    case 2:
        newStaff = std::make_unique<Technician>(
            staffId, staffName, hiringCost, skillLevel);
        break;

    case 3:
        newStaff = std::make_unique<ContainmentSpecialist>(
            staffId, staffName, hiringCost, skillLevel);
        break;

    case 4:
        newStaff = std::make_unique<SecurityOfficer>(
            staffId, staffName, hiringCost, skillLevel);
        break;

    case 5:
        newStaff = std::make_unique<MedicalOfficer>(
            staffId, staffName, hiringCost, skillLevel);
        break;
    }

    // Transfer ownership to the Facility if hiring succeeds.
    if (facility.hireStaff(std::move(newStaff)))
    {
        std::cout << "\nStaff member hired successfully!\n";
    }
    else
    {
        std::cout << "\nHiring failed. Check available credits and staff ID.\n";
    }

    facility.displayStatus();
    facility.displayStaffRoster();
}

// Allow the player to dismiss an available staff member.
void Game::dismissStaff()
{
    std::cout << "\n========== STAFF DISMISSAL =====================\n";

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
