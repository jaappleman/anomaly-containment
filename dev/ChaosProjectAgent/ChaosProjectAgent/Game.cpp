
// ======================== Includes ==========================

#include "Anomaly.h"
#include "AnomalyDatabase.h"
#include "AnomalyDiscovery.h"
#include "ArtworkDebugConsole.h"
#include "AX000Message.h"
#include "ContainmentSpecialist.h"
#include "Engineer.h"
#include "FieldOps.h"
#include "Game.h"
#include "GameplayGuide.h"
#include "Helper.h"
#include "MedicalOfficer.h"
#include "Mission.h"
#include "MissionDatabase.h"
#include "MissionSpecialist.h"
#include "RandomEvent.h"
#include "Researcher.h"
#include "SaveSystem.h"
#include "SecretConsole.h"
#include "SecurityOfficer.h"
#include "Sound.h"
#include "TechDatabase.h"
#include "TechInterface.h"
#include "Technician.h"
#include <algorithm>
#include <cstddef>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <Windows.h>

// ============================================================
// Game.cpp
// Purpose: Implements the main game loop, menu navigation,
//          gameplay coordination, anomaly discovery,
//          facility operations, and interface delegation.
// ============================================================

// ================= Internal Helper Functions ================

namespace
{
    // Reserved return codes for hidden console commands.
    constexpr int SECRET_CONSOLE_CODE = -20001;
    constexpr int ASPHODEL_UNLOCK_CODE = -20002;
    constexpr int ARTWORK_DEBUG_CODE = -20003;
    constexpr int DEV_SAVE_CODE = -20004;
    // Reserved return code for daily mission results navigation.
    constexpr int MISSION_RESULTS_CODE = -20005;

    // Read and validate the main menu selection,
    // including restricted console activation commands.
    int getMainMenuChoice()
    {
        // Store the player's console input.
        std::string input;

        // Exit the game if the input stream becomes unavailable.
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

        // Check for the secret developer save activation phrase.
        if (Helper::IsDevSaveCommand(input))
        {
            return DEV_SAVE_CODE;
        }

        // Recognize the daily mission results navigation command.
        if (input == "R" || input == "r")
        {
            return MISSION_RESULTS_CODE;
        }

        // Store the player's numeric menu selection.
        int choice = -1;

        // Validate and convert the player's input.
        if (!Helper::TryParseInteger(input, choice))
        {
            return -1;
        }

        if (choice == SECRET_CONSOLE_CODE ||
            choice == ASPHODEL_UNLOCK_CODE ||
            choice == ARTWORK_DEBUG_CODE ||
            choice == DEV_SAVE_CODE ||
            choice == MISSION_RESULTS_CODE)
        {
            return -1;
        }

        // Return the validated numeric menu selection.
        return choice;
    }
}

// ===================== Constructor ==========================

// Initialize the game and its management interfaces.
Game::Game()
    : staffInterface(facility),
    anomalyInterface(facility),
    facilityInterface(facility),
    techInterface(facility),
    anomalyDiscovery(anomalyDatabase, facility),
    fieldOperations(facility, anomalyDiscovery)
{
    isRunning = true;

    // Initialize the persistent master anomaly catalog.
    anomalyDatabase.initializeCatalog();

    // Initialize the persistent master technology catalog.
    techDatabase.initializeCatalog();

    // Populate the facility's technology registry.
    facility.initializeTechnologies(techDatabase);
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

// Restore the main menu and update its input position.
void Game::restoreMainMenu(COORD& menuInputPosition)
{
    // Clear the previous console interface.
    Helper::ClearConsoleWindow();

    // Redraw the main facility menu.
    displayMainMenu();

    // Retrieve the restored menu input position.
    menuInputPosition = Helper::GetCursorPosition();

    // Position the cursor at the beginning of the prompt.
    menuInputPosition.X = 0;
}

// Clear the main menu input line.
void Game::clearMainMenuPrompt(const COORD& menuInputPosition)
{
    // Move to the beginning of the menu input line.
    Helper::MoveCursor(
        menuInputPosition.X,
        menuInputPosition.Y);

    // Clear the previous prompt and player input.
    std::cout << std::string(50, ' ');
}

// Restore the main menu input prompt.
void Game::restoreMainMenuPrompt(const COORD& menuInputPosition)
{
    // Clear the previous menu input.
    clearMainMenuPrompt(menuInputPosition);

    // Return to the beginning of the prompt line.
    Helper::MoveCursor(
        menuInputPosition.X,
        menuInputPosition.Y);

    // Display the menu input prompt.
    std::cout << "Select an option: ";
}

// Display the campaign banner within the right-hand panel.
void Game::displayCampaignBanner()
{
    // Clear the right-hand panel.
    Helper::ClearRightPanel();

    // Capture the campaign banner output.
    const std::string bannerOutput =
        Helper::CaptureOutput(Helper::campaignBanner);

    // Render the banner while removing trailing whitespace.
    Helper::RenderPositionedText(
        bannerOutput,
        60,
        30,
        true);

    // Restore the default console formatting.
    std::cout << Helper::RESET;
}

// Display the campaign banner within the right-hand panel.
void Game::displayContinuityTop()
{
    // Clear the right-hand panel.
    Helper::ClearRightPanel();

    // Capture Chaos persistence artwork output.
    const std::string artworkOutputPersistence =
        Helper::CaptureOutput(Helper::ChaosPersistence);

    // Render the banner while removing trailing whitespace.
    Helper::RenderPositionedText(
        artworkOutputPersistence,
        60,
        0,
        true);

    // Restore the default console formatting.
    std::cout << Helper::RESET;
}

// Display the campaign banner within the right-hand panel.
void Game::displayContinuityMid()
{
    // Clear the right-hand panel.
    Helper::ClearRightPanel();

    // Capture Chaos persistence artwork output.
    const std::string artworkOutputPersistence =
        Helper::CaptureOutput(Helper::ChaosPersistence);

    // Render the banner while removing trailing whitespace.
    Helper::RenderPositionedText(
        artworkOutputPersistence,
        60,
        8,
        true);

    // Restore the default console formatting.
    std::cout << Helper::RESET;
}

// Process the restricted Asphodel archive unlock.
void Game::unlockAsphodel()
{
    // Prevent the archive from being unlocked more than once.
    if (asphodelUnlocked)
    {
        // Play failure audio for a repeated unlock attempt.
        Sound::PlayReject();

        return;
    }

    // Initialize the master anomaly catalog.
    AnomalyDatabase anomalyDatabase;
    anomalyDatabase.initializeCatalog();

    // Retrieve Asphodel's original anomaly definition.
    const Anomaly* asphodel =
        anomalyDatabase.getAnomalyById(8);

    // Verify that Asphodel exists in the master catalog.
    if (asphodel == nullptr)
    {
        // Play failure audio for a missing catalog entry.
        Sound::PlayReject();

        Helper::MoveCursor(60, 4);

        std::cout << Helper::SCARLET
            << "ERROR: AX008 catalog entry not found."
            << Helper::RESET;

        return;
    }

    // Register Asphodel if she is not already contained.
    if (facility.findAnomalyById(8) == nullptr)
    {
        if (!registerDiscoveredAnomaly(*asphodel))
        {
            // Play failure audio for unsuccessful registration.
            Sound::PlayReject();

            Helper::MoveCursor(60, 4);

            std::cout << Helper::SCARLET
                << "ERROR: AX008 registration failed."
                << Helper::RESET;

            return;
        }
    }

    // Confirm Asphodel's successful unlock.
    asphodelUnlocked = true;

    // Play Asphodel's restricted archive unlock audio.
    Sound::Play("Sounds/AX008.wav");

    // Clear the right-hand panel.
    Helper::ClearRightPanel();

    // Display the restricted archive heading.
    Helper::MoveCursor(60, 0);

    std::cout << Helper::VIOLET
        << "====================================================================";

    Helper::MoveCursor(60, 1);

    std::cout
        << "                    RESTRICTED ARCHIVE UNLOCKED ";

    Helper::MoveCursor(60, 2);

    std::cout
        << "===================================================================="
        << Helper::RESET;

    // Display the subject identifier.
    Helper::MoveCursor(60, 4);

    std::cout << Helper::VIOLET
        << "AX008 // ASPHODEL"
        << Helper::RESET;

    // Display the authorization messages.
    Helper::MoveCursor(60, 6);

    std::cout << "Access authorization accepted.";

    Helper::MoveCursor(60, 7);

    std::cout << Helper::VIOLET
        << "New console entry detected."
        << Helper::RESET;

    // Capture Asphodel's artwork and dossier output.
    const std::string artworkOutput =
        Helper::CaptureOutput(Helper::AsphodelUnlock);

    // Render Asphodel's artwork and dossier in violet.
    Helper::RenderPositionedText(
        artworkOutput,
        60,
        11,
        false,
        Helper::VIOLET);

    // Display the pause prompt in the right-hand panel.
    Helper::MoveCursor(60, 9);

    std::cout << "Press "
        << Helper::SCARLET
        << Helper::BLINK
        << "ENTER"
        << Helper::RESET
        << " to continue...";

    // Wait for the player to acknowledge the announcement.
    Helper::PauseConsoleWindow(true);

    // Clear the completed announcement.
    Helper::ClearRightPanel();
}

// ================= Persistence Management ===================

// Save the complete current gameplay state.
bool Game::saveGame()
{
    // Define the production campaign save location.
    const std::string savePath = "Saves/facility.sav";

    // Save all persistent gameplay systems.
    return SaveSystem::saveFacility(
        facility,
        fieldOperations.getMissionDatabase(),
        secretConsole,
        asphodelUnlocked,
        savePath
    );
}

// Restore the complete saved gameplay state.
bool Game::loadGame()
{
    // Define the production campaign save location.
    const std::string savePath = "Saves/facility.sav";

    // Restore all persistent gameplay systems.
    return SaveSystem::loadFacility(
        facility,
        fieldOperations.getMissionDatabase(),
        secretConsole,
        asphodelUnlocked,
        savePath
    );
}

// Check whether a campaign save file exists.
bool Game::hasSavedGame() const
{
    // Prevent filesystem errors from terminating the application.
    std::error_code error;

    // Check for the production campaign save file.
    return std::filesystem::is_regular_file(
        "Saves/facility.sav",
        error
    ) && !error;
}

// Display the campaign selection interface.
void Game::displayCampaignSelection() const
{
    // Determine whether a saved campaign is available.
    const bool saveAvailable = hasSavedGame();

    // Clear the console before displaying campaign selection.
    Helper::ClearConsoleWindow();

    // Capture Chaos persistence artwork output.
    const std::string artworkOutputPersistence =
        Helper::CaptureOutput(Helper::ChaosPersistence);

    // Render the banner while removing trailing whitespace.
    Helper::RenderPositionedText(
        artworkOutputPersistence,
        60,
        0,
        true);

    Helper::MoveCursor(0, 0);

    // Display the campaign initialization heading.
    std::cout << Helper::SCARLET
        << "========================================================\n"
        << "                 anomaly//containment\n"
        << Helper::RESET
        << Helper::STEEL_BLUE
        << "         C.H.A.O.S. // CAMPAIGN INITIALIZATION\n"
        << Helper::SCARLET
        << "========================================================\n"
        << Helper::RESET
        << "\n";

    // Display the New Game option.
    std::cout << "[1] New Game\n";

    // Display Continue Game according to save availability.
    if (saveAvailable)
    {
        std::cout << Helper::GREEN
            << "[2] Continue Game\n"
            << Helper::RESET;
    }
    else
    {
        std::cout << Helper::DARK_GRAY
            << "[2] Continue Game (Unavailable)\n"
            << Helper::RESET;
    }

    // Display the Exit option.
    std::cout << "[3] Exit\n\n";

    // Display the campaign archive status.
    if (saveAvailable)
    {
        std::cout << Helper::STEEL_BLUE
            << "CONTINUITY RECORD DETECTED.\n"
            << Helper::RESET;
    }
    else
    {
        std::cout << Helper::GRAY
            << "NO CONTINUITY RECORD DETECTED.\n"
            << Helper::RESET;
    }

    // Display the closing divider and selection prompt.
    std::cout << Helper::SCARLET
        << "========================================================\n"
        << Helper::RESET
        << "Select an option: ";
}

// Display the restored campaign operational briefing.
void Game::displayContinuityBriefing() const
{
    // Clear the console before presenting the briefing.
    Helper::ClearConsoleWindow();

    // Capture Chaos persistence artwork output.
    const std::string artworkOutputPersistence =
        Helper::CaptureOutput(Helper::ChaosPersistence);

    // Render the banner while removing trailing whitespace.
    Helper::RenderPositionedText(
        artworkOutputPersistence,
        60,
        0,
        true);

    // Restore the default console formatting.
    std::cout << Helper::RESET;

    // Play the returning personnel transmission.
    Sound::Play("Sounds/signal.wav", true);

    // Count currently active field missions.
    int activeMissionCount = 0;

    for (const Mission& mission :
        fieldOperations.getMissionDatabase().getMissions())
    {
        if (mission.getIsActive())
        {
            activeMissionCount++;
        }
    }

    // Display the pause prompt in the right-hand panel.
    Helper::MoveCursor(0, 0);

    // Display the continuity briefing heading.
    std::cout << Helper::STEEL_BLUE
        << "========================================================\n"
        << "          C.H.A.O.S. // CONTINUITY BRIEFING\n"
        << "========================================================\n"
        << Helper::RESET
        << "\n";

    // Confirm successful campaign restoration.
    std::cout << Helper::GREEN
        << "CONTINUITY RECORD RESTORED.\n"
        << Helper::RESET
        << "\n"
        << "Welcome back, Personnel.\n"
        << Helper::STEEL_BLUE
        << Helper::ITALIC
        << "Your absence has been recorded.\n"
        << Helper::RESET
        << "\n";

    // Display the restored facility resources.
    std::cout << Helper::CYAN
        << "FACILITY OVERVIEW\n"
        << Helper::RESET
        << "--------------------------------------------------------\n"
        << "Operational Day:       "
        << facility.getCurrentDay() << "\n"
        << "Facility Stability:    "
        << facility.getFacilityStability() << "%\n"
        << "Available Power:       "
        << facility.getPower() << "\n"
        << "Available Credits:     "
        << facility.getCredits() << "\n"
        << "Research Points:       "
        << facility.getResearchPoints() << "\n"
        << "Government Funding:    "
        << facility.calculateGovernmentFunding()
        << " credits/day\n"
        << "Registered Anomalies:  "
        << facility.getAnomalies().size() << "\n"
        << "Registered Personnel:  "
        << facility.getStaffCount() << "\n\n";

    // Display ongoing operational activity.
    std::cout << Helper::CYAN
        << "OPERATIONAL ACTIVITY\n"
        << Helper::RESET
        << "--------------------------------------------------------\n"
        << "Active Facility Upgrades:    "
        << facility.getActiveProjects().size() << "\n"
        << "Active Department Projects:  "
        << facility.getActiveDepartmentProjects().size() << "\n"
        << "Active Field Missions:       "
        << activeMissionCount << "\n";

    // Only display restricted communications if the
    // player has previously accessed the Secret Console.
    if (secretConsole.hasBeenAccessed())
    {
        const int unreadCount =
            secretConsole.messageDatabase.getUnreadMessageCount();

        std::cout << "Unread Communications:       "
            << (unreadCount > 0 ? Helper::AMBER : Helper::GRAY)
            << unreadCount
            << Helper::RESET
            << "\n";
    }

    // Confirm that facility operations can resume.
    std::cout << "\n"
        << Helper::STEEL_BLUE
        << "========================================================\n"
        << Helper::GREEN
        << "FACILITY CONTROL REESTABLISHED.\n"
        << Helper::RESET
        << Helper::ITALIC
        << "The facility must persist.\n"
        << Helper::RESET
        << "\n"
        << "Press ENTER to resume operations..."
        << std::flush;

    // Wait for player acknowledgement.
    Helper::PauseConsoleWindow(true);

    // Stop the briefing transmission.
    Sound::Stop();

    // Clear the briefing before entering the facility.
    Helper::ClearConsoleWindow();
}

// Process campaign selection before entering gameplay.
bool Game::selectCampaign()
{
    // Play the campaign initialization sound.
    Sound::Play("Sounds/reload.wav", true);

    // Preserve the selection interface until a valid
    // campaign is selected or the player exits.
    while (true)
    {
        // Display the campaign selection interface.
        displayCampaignSelection();

        // Retrieve the player's selection.
        std::string input;

        if (!std::getline(std::cin, input))
        {
            return false;
        }

        // Validate the numeric selection.
        int choice = -1;

        if (!Helper::TryParseInteger(input, choice))
        {
            Sound::PlayReject();
            continue;
        }

        switch (choice)
        {
        case 1:

            // Protect an existing campaign from accidental replacement.
            if (hasSavedGame())
            {
                // Clear the previous campaign selection interface.
                Helper::ClearConsoleWindow();

                // Display the continuity artwork.
                Game::displayContinuityTop();

                // Position the cursor for the authorization interface.
                Helper::MoveCursor(0, 0);

                // Display the reset authorization heading.
                std::cout << Helper::SCARLET
                    << "========================================================\n"
                    << "        C.H.A.O.S. // RESET AUTHORIZATION\n"
                    << "========================================================\n"
                    << Helper::RESET
                    << "\n"
                    << Helper::SCARLET
                    << "WARNING: EXISTING CONTINUITY RECORD DETECTED.\n"
                    << Helper::RESET
                    << "Initiating a new campaign will supersede the existing \n"
                    << "continuity record upon the next archival operation.\n\n"
                    << Helper::AMBER
                    << "PERSONNEL AUTHORIZATION REQUIRED.\n"
                    << Helper::RESET
                    << "By authorizing this reset, you acknowledge that previous \n"
                    << "campaign progress will be lost when the new campaign \n"
                    << "is saved.\n\n"
                    << "Enter AUTHORIZE RESET to proceed: ";

                std::string confirmation;

                if (!std::getline(std::cin, confirmation))
                {
                    return false;
                }

                // Cancel campaign replacement unless confirmed.
                if (confirmation != "AUTHORIZE RESET")
                {
                    Sound::PlayReject();
                    continue;
                }

                // Present the authorized timeline reset protocol.
                Helper::ClearConsoleWindow();

                std::cout << Helper::STEEL_BLUE
                    << "========================================================\n"
                    << "          C.H.A.O.S. // CONTINUITY PROTOCOL\n"
                    << "========================================================\n"
                    << Helper::RESET
                    << "\n"
                    << Helper::GREEN
                    << "PERSONNEL AUTHORIZATION ACCEPTED.\n"
                    << Helper::RESET
                    << "\n"
                    << Helper::AMBER
                    << "INITIATING TIMELINE RESET...\n"
                    << Helper::RESET
                    << "\n"
                    << "Severing current continuity.\n"
                    << "Reinitializing facility parameters.\n"
                    << "Reverting operational timeline to Day 1.\n"
                    << "\n"
                    << Helper::SCARLET
                    << "TIMELINE REVERSION IN PROGRESS.\n"
                    << Helper::RESET
                    << "\n"
                    << Helper::ITALIC
                    << Helper::STEEL_BLUE
                    << "Progress is temporary.\n"
                    << Helper::WHITE
                    << "Continuity is mandatory.\n"
                    << Helper::RESET
                    << "\n"
                    << Helper::STEEL_BLUE
                    << "========================================================\n"
                    << Helper::RESET
                    << std::flush;

                Game::displayContinuityTop();

                // Play the authorized continuity reset sound.
                Sound::Play("Sounds/rewind.wav", false);
            }

            // Begin a new campaign.
            campaignRestored = false;

            Sound::PlayAccept();
            Helper::ClearConsoleWindow();

            return true;

        case 2:

            // Prevent loading when no saved campaign exists.
            if (!hasSavedGame())
            {
                Sound::PlayReject();

                std::cout << "\n"
                    << Helper::SCARLET
                    << "NO CONTINUITY RECORD AVAILABLE.\n"
                    << Helper::RESET;

                Helper::PauseConsoleWindow();

                continue;
            }

            // Attempt to restore the saved campaign.
            if (!loadGame())
            {
                Sound::PlayReject();

                std::cout << "\n"
                    << Helper::SCARLET
                    << "CONTINUITY RECORD RESTORATION FAILED.\n"
                    << Helper::RESET
                    << "The saved campaign could not be restored.\n"
                    << "The existing save file has not been modified.\n";

                Helper::PauseConsoleWindow();

                continue;
            }

            // Continue the restored campaign.
            campaignRestored = true;

            Sound::PlayAccept();
            Helper::ClearConsoleWindow();
            // Play the campaign initialization sound.

            return true;

        case 3:

            // Exit without modifying the existing campaign.
            Sound::PlayAccept();

            return false;

        default:

            // Reject unsupported menu selections.
            Sound::PlayReject();

            break;
        }
    }
}

// Process the selected main menu action.
void Game::processMenuAction(
    int choice,
    COORD& menuInputPosition)
{
    // Play confirmation audio for standard menu selections.
    // Technology Management, Field Operations, and shutdown
    // handle their own audio.
    if (choice >= 1 && choice <= 11 &&
        choice != 8 && choice != 9 && choice != 11)
    {
        Sound::PlayAccept();
    }

    switch (choice)
    {
    case MISSION_RESULTS_CODE:

        // Play confirmation audio for mission results navigation.
        Sound::PlayAccept();

        // Display the latest completed mission results.
        displayDailyMissionResults();

        break;

    case DEV_SAVE_CODE:

        // Remove the secret command from the input line.
        clearMainMenuPrompt(menuInputPosition);

        // Display the archival continuity protocol heading.
        Helper::MoveCursor(60, 0);

        std::cout << Helper::STEEL_BLUE
            << "C.H.A.O.S. // ARCHIVAL CONTINUITY PROTOCOL"
            << Helper::RESET;

        // Save the complete current gameplay state.
        if (saveGame())
        {
            Sound::PlayAccept();

            Helper::MoveCursor(60, 2);

            std::cout << Helper::GREEN
                << "CONTINUITY RECORD SECURED."
                << Helper::RESET;

            Helper::MoveCursor(60, 4);

            std::cout << Helper::ITALIC
                << "The facility must persist."
                << Helper::RESET;

            // Capture dev manual save override output.
            const std::string artworkOutputCakeOverride =
                Helper::CaptureOutput(Helper::CakeIsALie);

            // Render Cake Is A Lie artwork.
            Helper::RenderPositionedText(
                artworkOutputCakeOverride,
                60,
                11,
                false,
                Helper::RESET);

        }
        else
        {
            Sound::PlayReject();

            Helper::MoveCursor(60, 2);

            std::cout << Helper::SCARLET
                << "CONTINUITY RECORD FAILURE."
                << Helper::RESET;

            Helper::MoveCursor(60, 4);

            std::cout << "Unable to save the current facility state.";
        }

        break;

    case ASPHODEL_UNLOCK_CODE:
        // Clear the secret command from the input line.
        clearMainMenuPrompt(menuInputPosition);
        // Process the restricted Asphodel archive unlock.
        unlockAsphodel();
        break;

    case SECRET_CONSOLE_CODE:
        // Switch to restricted terminal background music.
        Sound::PlayMusic("Sounds/embracethechaos.wav", true);
        Sound::SetMusicVolume(20);

        // Play the restricted terminal activation sound.
        Sound::Play("Sounds/chaos.wav");

        // Open the restricted terminal interface.
        secretConsole.run(asphodelUnlocked);

        // Play the facility interface restoration sound.
        Sound::Play("Sounds/reboot.wav");

        // Restore the background music assigned to the current facility day.
        Sound::PlayDailyMusic(facility.getCurrentDay());

        // Restore the main facility interface.
        restoreMainMenu(menuInputPosition);
        break;

    case ARTWORK_DEBUG_CODE:
        // Play confirmation audio for developer archive access.
        Sound::PlayAccept();
        

        // Clear the main facility interface.
        Helper::ClearConsoleWindow();

        // Open the independent artwork debug console.
        ArtworkDebugConsole::run();

        // Play the facility interface restoration sound.
        Sound::Play("Sounds/reboot.wav");

        // Restore the background music assigned to the current facility day.
        Sound::PlayDailyMusic(facility.getCurrentDay());

        // Restore the main facility interface.
        restoreMainMenu(menuInputPosition);
        break;

    case 1:
        // Display current facility statistics.
        facilityInterface.displayFacilityStatus();
        break;

    case 2:
        // Open the consolidated anomaly management interface.
        anomalyInterface.performAnomalyMaintenance();
        break;

    case 3:
        // Display collected anomaly artwork.
        anomalyInterface.displayAnomalyViewer();

        // Restore the main facility interface.
        restoreMainMenu(menuInputPosition);
        break;

    case 4:
        // Open the consolidated personnel management interface.
        staffInterface.managePersonnel();
        break;

    case 5:
        // Advance the facility by one in-game day.
        advanceDay();
        break;

    case 6:
        // Manage facility upgrade projects.
        facilityInterface.manageFacilityUpgrades();
        break;

    case 7:
        // Manage facility department construction.
        facilityInterface.manageFacilityDepartments();
        break;

    case 8:
        // Open Technology Management and provide a callback
        // for restoring the main facility interface.
        techInterface.manageTechnologies(
            [this, &menuInputPosition]()
            {
                restoreMainMenu(menuInputPosition);
            }
        );

        // Restore the main facility interface after exiting.
        restoreMainMenu(menuInputPosition);
        break;

    case 9:
        // Open the Field Operations interface.
        fieldOperations.manageFieldOperations();
        break;

    case 10:
    {
        // Open the C.H.A.O.S. Operations Guide.
        const GameplayGuide gameplayGuide;
        gameplayGuide.display();

        // Restore the facility interface after closing the guide.
        restoreMainMenu(menuInputPosition);
        break;
    }

    case 11:
        // Save the complete gameplay state before shutdown.
        if (!saveGame())
        {
            // Notify the player that automatic saving failed.
            Sound::PlayReject();

            Helper::MoveCursor(60, 0);

            std::cout << Helper::SCARLET
                << "[ CONTINUITY RECORD FAILURE ]"
                << Helper::RESET;

            Helper::MoveCursor(60, 2);

            std::cout << "Unable to save the current facility state.";

            Helper::MoveCursor(60, 4);

            std::cout << "Shutdown cancelled to prevent progress loss.";

            Helper::MoveCursor(60, 6);

            std::cout << "Please resolve the save issue and try again.";

            break;
        }

        // Terminate the main game loop.
        isRunning = false;

        // Clear the right-hand panel.
        Helper::ClearRightPanel();

        Game::displayContinuityMid();

        // Display the archival continuity protocol heading.
        Helper::MoveCursor(60, 0);

        std::cout << Helper::STEEL_BLUE
            << "C.H.A.O.S. // ARCHIVAL CONTINUITY PROTOCOL"
            << Helper::RESET;

        // Confirm successful automatic saving.
        Helper::MoveCursor(60, 2);

        std::cout << Helper::GREEN
            << "[ CONTINUITY RECORD SECURED ]"
            << Helper::RESET;

        Helper::MoveCursor(60, 4);

        std::cout << Helper::GRAY
            << "Facility state automatically archived."
            << Helper::RESET;
        
        Helper::MoveCursor(60, 6);

        std::cout << Helper::ITALIC
            << "The facility must persist."
            << Helper::RESET;

        // Display the Foundation's shutdown doctrine.
        Helper::MoveCursor(60, 46);

        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "Operations cease. The mission does not."
            << Helper::RESET;

        // Display the facility shutdown message.
        Helper::MoveCursor(60, 48);

        std::cout << "Shutting down facility systems..."
            << std::flush;

        // Stop the facility background music.
        Sound::StopMusic();

        // Play the shutdown sound and wait for completion.
        Sound::Play("Sounds/powerdown.wav", false);

        break;

    default:
        // Play failure audio for an invalid menu selection.
        Sound::PlayReject();
        break;
    }
}

// ===================== Game Loop ============================

// Run the main game loop.
void Game::run()
{
    // Select a new or existing campaign before entering gameplay.
    if (!selectCampaign())
    {
        return;
    }

    // Play the background music assigned to the current facility day.
    Sound::PlayDailyMusic(facility.getCurrentDay());

    // Display the main menu once.
    displayMainMenu();

    // Save the menu input position.
    COORD menuInputPosition = Helper::GetCursorPosition();

    // Move the saved position to the beginning of the prompt.
    menuInputPosition.X = 0;

    // ================= Campaign Introduction ====================

    // Present the appropriate introduction for the campaign.
    if (campaignRestored)
    {
        // Display the restored campaign operational briefing.
        displayContinuityBriefing();
    }
    else
    {
        // Display the Operations Guide for new personnel.
        const GameplayGuide gameplayGuide;
        gameplayGuide.display();
    }

    // Restore the main menu after the campaign introduction.
    restoreMainMenu(menuInputPosition);

    // Display any restored unread communication notifications.
    secretConsole.displayCommunicationMonitor();

    // Continue processing actions while the game is running.
    while (isRunning)
    {
        // Retrieve the player's menu selection.
        const int choice = getMainMenuChoice();

        // Clear the previous main menu input.
        clearMainMenuPrompt(menuInputPosition);

        // Clear the previous operation from the right panel.
        Helper::ClearRightPanel();

        // Process the selected main menu action.
        processMenuAction(choice, menuInputPosition);

        // Exit without restoring the prompt if shutting down.
        if (!isRunning)
        {
            break;
        }

        // Restore the main menu input prompt.
        restoreMainMenuPrompt(menuInputPosition);

        // Display unread communication notifications.
        secretConsole.displayCommunicationMonitor();
    }
}

// =================== Menu Functions =========================

// Display the main game menu.
void Game::displayMainMenu()
{
    Helper::AnomalyMenuIcon();

    std::cout << Helper::SCARLET
        << "\n========================== anomaly//containment ==\n"
        << Helper::RESET;

    // Display the Foundation's official motto.
    std::cout << Helper::STEEL_BLUE
        << Helper::ITALIC
        << "Order through understanding.\n"
        << Helper::RESET;

    std::cout << " 1. View Facility Status\n";
    std::cout << " 2. Anomaly Management\n";
    std::cout << " 3. View Anomaly Art\n";
    std::cout << " 4. Personnel Management\n";
    std::cout << " 5. Advance Day\n";
    std::cout << " 6. Facility Upgrades\n";
    std::cout << " 7. Facility Departments\n";
    std::cout << " 8. Technology Management\n";
    std::cout << " 9. Field Operations\n";
    std::cout << "10. C.H.A.O.S. Operations Guide\n";
    std::cout << "11. Exit\n";

    std::cout << Helper::SCARLET
        << "==================================================\n"
        << Helper::RESET;

    std::cout << "Select an option: ";
}


// ================= Daily Mission Results ====================

// Separate captured output into individual mission reports.
void Game::cacheDailyMissionResults(
    const std::string& report)
{
    // Remove results from the previous operational day.
    dailyMissionResults.clear();

    // Associate the results with the current operational day.
    missionResultsDay = facility.getCurrentDay();

    // Process the captured mission output.
    std::istringstream reportStream(report);

    std::string line;
    std::string missionResult;

    while (std::getline(reportStream, line))
    {
        // A blank line separates individual mission reports.
        if (line.empty())
        {
            if (!missionResult.empty())
            {
                dailyMissionResults.push_back(missionResult);
                missionResult.clear();
            }

            continue;
        }

        // Preserve the original mission output and formatting.
        missionResult += line;
        missionResult += '\n';
    }

    // Preserve the final report if no trailing separator exists.
    if (!missionResult.empty())
    {
        dailyMissionResults.push_back(missionResult);
    }
}



// Display the latest completed missions with pagination.
void Game::displayDailyMissionResults()
{
    // Define the right-hand panel layout.
    constexpr short panelStart = 60;
    constexpr short panelTop = 12;

    // Limit the number of mission reports displayed per page.
    constexpr int missionsPerPage = 3;

    // Handle campaigns without retained mission results.
    if (dailyMissionResults.empty())
    {
        Helper::ClearRightPanel();

        facility.displayStatus();

        Helper::MoveCursor(panelStart, panelTop);

        std::cout << Helper::CYAN
            << "COMPLETED MISSION RESULTS"
            << Helper::RESET;

        Helper::MoveCursor(panelStart, panelTop + 2);

        std::cout << "No completed mission results available.";

        return;
    }

    // Track pagination and navigation feedback.
    int currentPage = 0;
    std::string navigationMessage;

    // Keep the results viewer open until the player returns.
    while (true)
    {
        // Calculate standardized pagination.
        const Helper::PaginationInfo pagination =
            Helper::CalculatePagination(
                static_cast<int>(dailyMissionResults.size()),
                missionsPerPage,
                currentPage
            );

        // Keep the current page within valid boundaries.
        currentPage = pagination.currentPage;

        // Clear the previous page.
        Helper::ClearRightPanel();

        // Preserve the facility status display.
        facility.displayStatus();

        short displayRow = panelTop;

        // Display the mission results heading.
        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::CYAN
            << "=============== COMPLETED MISSION RESULTS ==============="
            << Helper::RESET;

        // Display the operational day and completion count.
        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << "Facility Day: " << missionResultsDay
            << " | Completed Missions: "
            << dailyMissionResults.size();

        // Leave space beneath the heading.
        displayRow += 2;

        // Render only the mission reports on the current page.
        for (int i = pagination.startIndex;
            i < pagination.endIndex; ++i)
        {
            displayRow =
                Helper::RenderPositionedText(
                    dailyMissionResults[i],
                    panelStart,
                    displayRow
                );

            // Separate individual mission reports.
            displayRow++;
        }

        // Position navigation beneath the maximum report area.
        displayRow = 33;

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout
            << "---------------------------------------------------------";

        // Display standardized pagination navigation.
        Helper::DisplayPaginationNavigation(
            pagination,
            panelStart,
            displayRow
        );

        // Display navigation feedback when necessary.
        if (!navigationMessage.empty())
        {
            Helper::MoveCursor(panelStart, displayRow++);

            std::cout << Helper::SCARLET
                << navigationMessage
                << Helper::RESET;
        }

        // Display the navigation prompt.
        Helper::MoveCursor(panelStart, 38);

        std::cout << "Select an option: ";

        std::string input;

        // Retrieve input using standardized menu handling.
        if (!Helper::ReadMenuInput(input, true))
        {
            return;
        }

        // Reset previous navigation feedback.
        navigationMessage.clear();

        // Return to the main facility interface.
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

            navigationMessage =
                "No additional pages available in that direction.";

            continue;
        }

        // Reject unrecognized navigation commands.
        Sound::PlayReject();

        navigationMessage = "Invalid navigation selection.";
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
    Helper::CaptureOutput([this]()
        {
            // Advance the facility by one in-game day.
            facility.advanceDay();
        });

    // Process scheduled communications from both anomalies.
    secretConsole.processDailyCommunications(
        facility.getCurrentDay(),
        asphodelUnlocked
    );


    // Process active mission progression without unrestricted output.
    Helper::CaptureOutput([this]()
        {
            fieldOperations.processMissionProgress();
        });


    // Record the number of anomalies before mission reward processing.
    const std::size_t previousAnomalyCount =
        facility.getAnomalies().size();

    // Capture output generated by completed mission processing.
    const std::string missionReport =
        Helper::CaptureOutput([this]()
            {
                fieldOperations.processCompletedMissions();
            });

    // Retain individual mission results for paginated viewing.
    cacheDailyMissionResults(missionReport);

    // Retrieve the updated anomaly collection.
    const std::vector<Anomaly>& collectedAnomalies =
        facility.getAnomalies();

    // Display each newly acquired anomaly.
    for (std::size_t i = previousAnomalyCount;
        i < collectedAnomalies.size(); ++i)
    {
        // Retrieve the newly acquired anomaly.
        const Anomaly& anomaly = collectedAnomalies[i];

        // Format the anomaly ID.
        std::ostringstream formattedID;

        formattedID << "AX"
            << std::setfill('0')
            << std::setw(3)
            << anomaly.getAnomalyId();

        // Display the acquisition artwork and starting stability.
        anomalyInterface.displayAnomalyArt(
            formattedID.str(),
            true,
            anomaly.getStability()
        );
    }

    // Process a possible random facility event after
    // all newly acquired anomalies have been displayed.
    const bool randomEventOccurred =
        RandomEvent::processDailyEvent(facility);

    // Capture the closing state of the operational day.
    facility.captureDailyOperationsClosingState();

    // Restore the main menu after any full-screen presentation.
    if (collectedAnomalies.size() > previousAnomalyCount ||
        randomEventOccurred)
    {
        displayMainMenu();
    }

    // Capture the compact daily operations summary.
    const std::string summaryReport =
        Helper::CaptureOutput([this]()
            {
                facility.displayDailyOperationsSummary();
            });

    // Clear the right-hand panel before displaying updated information.
    Helper::ClearRightPanel();

    // Display updated facility statistics.
    facility.displayStatus();

    // Render the daily operations summary.
    short summaryRow =
        Helper::RenderPositionedText(
            summaryReport,
            60,
            11);


    // Display bounded mission activity totals.
    Helper::MoveCursor(60, summaryRow++);

    std::cout << "Missions Completed: "
        << dailyMissionResults.size()
        << " | Anomalies Discovered: "
        << collectedAnomalies.size() - previousAnomalyCount;

    // Leave a blank row before mission results navigation.
    summaryRow++;

    // Display the mission results viewer command.
    Helper::MoveCursor(60, summaryRow++);

    if (!dailyMissionResults.empty())
    {
        std::cout << Helper::CYAN
            << "[R] View Completed Mission Results"
            << Helper::RESET;
    }
    else
    {
        std::cout << Helper::GRAY
            << "No missions completed today."
            << Helper::RESET;
    }


    // Leave a blank row before the completion banner.
    summaryRow++;

    // Display the final daily operations completion banner.
    Helper::MoveCursor(60, summaryRow++);

    std::cout << Helper::EMERALD
        << "================ DAILY OPERATIONS COMPLETE ================"
        << Helper::RESET;

    // Automatically save the completed daily gameplay state.
    const bool saveSuccessful = saveGame();

    // Record the continuity result and finalize the operational report.
    facility.finalizeDailyOperationsRecord(saveSuccessful);

    // Leave a blank row beneath the mission activity report.
    summaryRow++;

    // Display the automatic save result.
    Helper::MoveCursor(60, summaryRow++);

    if (saveSuccessful)
    {
        std::cout << Helper::GREEN
            << "[ CONTINUITY RECORD SECURED ]"
            << Helper::RESET;

        Helper::MoveCursor(60, summaryRow++);

        std::cout << Helper::GRAY
            << "Facility state automatically archived."
            << Helper::RESET;
    }
    else
    {
        std::cout << Helper::SCARLET
            << "[ CONTINUITY RECORD FAILURE ]"
            << Helper::RESET;

        Helper::MoveCursor(60, summaryRow++);

        std::cout << "WARNING: Current progress has not been saved.";
    }

    // Play the background music assigned to the new facility day.
    Sound::PlayDailyMusic(facility.getCurrentDay());
}