
// ======================== Includes ==========================

#include "Game.h"
#include "GameplayGuide.h"
#include "ArtworkDebugConsole.h"
#include "Helper.h"
#include "AnomalyDatabase.h"
#include "Anomaly.h"
#include "Sound.h"
#include "SaveSystem.h"
#include "Researcher.h"
#include "Technician.h"
#include "ContainmentSpecialist.h"
#include "SecurityOfficer.h"
#include "MedicalOfficer.h"
#include "MissionSpecialist.h"
#include <memory>
#include <utility>
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <Windows.h>
#include "RandomEvent.h"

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

    // Read and validate the main menu selection,
    // including restricted console activation commands.
    int getMainMenuChoice()
    {
        // Store the player's console input.
        std::string input;

        // Exit the game if the input stream becomes unavailable.
        if (!std::getline(std::cin, input))
        {
            return 13;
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

        // Store the player's numeric menu selection.
        int choice = -1;

        // Validate and convert the player's input.
        if (!Helper::TryParseInteger(input, choice))
        {
            return -1;
        }

        // Reject numeric attempts to activate restricted commands.
        if (choice == SECRET_CONSOLE_CODE ||
            choice == ASPHODEL_UNLOCK_CODE ||
            choice == ARTWORK_DEBUG_CODE)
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
    anomalyDiscovery(anomalyDatabase, facility),
    fieldOperations(facility, anomalyDiscovery)
{
    isRunning = true;

    // Initialize the persistent master anomaly catalog.
    anomalyDatabase.initializeCatalog();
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
void Game::displayShutDownBanner()
{
    // Clear the right-hand panel.
    Helper::ClearRightPanel();

    // Capture the campaign banner output.
    const std::string bannerOutput =
        Helper::CaptureOutput(Helper::shutdownBanner);

    // Render the banner while removing trailing whitespace.
    Helper::RenderPositionedText(
        bannerOutput,
        60,
        30,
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

// Process the selected main menu action.
void Game::processMenuAction(
    int choice,
    COORD& menuInputPosition)
{
    // Play confirmation audio for standard menu selections.
// Field Operations and shutdown handle their own audio.
    if (choice >= 1 && choice <= 13 &&
        choice != 11 && choice != 13)
    {
        Sound::PlayAccept();
    }

    switch (choice)
    {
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
        anomalyInterface.displayAnomalyRegistry();
        break;

    case 3:
        anomalyInterface.displayAnomalyViewer();
        restoreMainMenu(menuInputPosition);
        break;

    case 4:
        staffInterface.displayStaffRoster();
        break;

    case 5:
        staffInterface.hireStaff();
        break;

    case 6:
        staffInterface.dismissStaff();
        break;

    case 7:
        anomalyInterface.performAnomalyMaintenance();
        break;

    case 8:
        // Advance the facility by one in-game day.
        advanceDay();
        break;

    case 9:
        // Manage facility upgrade projects.
        facilityInterface.manageFacilityUpgrades();
        break;

    case 10:
        // Manage facility department construction.
        facilityInterface.manageFacilityDepartments();
        break;

    case 11:
        // Open the Field Operations interface.
        fieldOperations.manageFieldOperations();
        break;

    case 12:
        // Open the C.H.A.O.S. Operations Guide.
        const GameplayGuide gameplayGuide;
        gameplayGuide.display();

        // Restore the facility interface after closing the guide.
        restoreMainMenu(menuInputPosition);

        break;
    

    case 13:
        // Terminate the main game loop.
        isRunning = false;

        // Clear the right-hand panel.
        Helper::ClearRightPanel();
        displayShutDownBanner();
        // Display the facility shutdown message.
        Helper::MoveCursor(60, 0);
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
    // ================= Temporary Save/Load Test =================

    const std::string testPath = "Saves/facility_test.sav";

    // Create an independent facility for persistence testing.
    Facility testFacility;

    // Assign distinctive resource values.
    testFacility.restoreResources(
        8,      // Current day
        125,    // Power
        2400,   // Credits
        75,     // Facility stability
        80      // Research points
    );

    // Initialize the master anomaly catalog.
    AnomalyDatabase testDatabase;
    testDatabase.initializeCatalog();

    // Create a distinctive anomaly registry for testing.
    std::vector<Anomaly> testAnomalies;

    testAnomalies.emplace_back(
        1,
        "The Whispering Archive",
        "Test anomaly.",
        85
    );

    testAnomalies.emplace_back(
        2,
        "The Forgotten Signal",
        "Test anomaly.",
        60
    );

    // Retrieve an additional anomaly from the master catalog.
    const Anomaly* definition =
        testDatabase.getAnomalyById(16);

    if (definition != nullptr)
    {
        testAnomalies.emplace_back(
            definition->getAnomalyId(),
            definition->getAnomalyName(),
            definition->getAnomalyDescription(),
            72
        );
    }

    // Replace the test facility's default registry.
    testFacility.restoreAnomalies(testAnomalies);

    // ================= Personnel Persistence Test ==============

    // Construct all six staff specializations.
    std::vector<std::unique_ptr<Staff>> testStaff;

    testStaff.push_back(
        std::make_unique<Researcher>("Morgan", 200, 12, true)
    );

    testStaff.push_back(
        std::make_unique<Technician>("Alex", 150, 8, true)
    );

    testStaff.push_back(
        std::make_unique<ContainmentSpecialist>("Jordan", 200, 15, true)
    );

    testStaff.push_back(
        std::make_unique<SecurityOfficer>("Casey", 200, 10, true)
    );

    testStaff.push_back(
        std::make_unique<MedicalOfficer>("Riley", 250, 18, true)
    );

    testStaff.push_back(
        std::make_unique<MissionSpecialist>("Taylor", 300, 20, true)
    );

    // Assign distinctive IDs and condition values.
    testStaff[0]->restoreStaffState(1, 85);
    testStaff[1]->restoreStaffState(3, 70);
    testStaff[2]->restoreStaffState(5, 60);
    testStaff[3]->restoreStaffState(7, 45);
    testStaff[4]->restoreStaffState(9, 90);
    testStaff[5]->restoreStaffState(12, 95);

    // Transfer personnel into the test facility.
    testFacility.restoreStaffRoster(std::move(testStaff));

    // ================= Test Upgrade State =======================

// Define completed upgrade levels.
    const std::vector<int> testUpgradeLevels =
    {
        2, 1, 0, 0
    };

    // Define active upgrade projects.
    const std::vector<SavedUpgradeProject> testUpgradeProjects =
    {
        { 0, 3, 1,{ 1, 3 } }
    };

    // Restore the test upgrade state.
    if (!testFacility.restoreFacilityUpgrades(
        testUpgradeLevels,
        testUpgradeProjects))
    {
        std::cout << "TEST UPGRADE SETUP FAILED\n";
    }

    // ================= Test Department State ====================

// Define completed department construction states.
    const std::vector<bool> testDepartments =
    {
        true,   // Operations Center
        true,   // Research Laboratory
        false,  // Engineering Workshop
        false,  // Personnel Quarters
        false,  // Medical Wing
        false,  // Secure Storage
        false,  // Containment Monitoring
        false,  // Intelligence Division
        false,  // Advanced Development Division
        false   // Facility Expansion
    };

    // Define active department construction projects.
    const std::vector<SavedDepartmentProject> testDepartmentProjects =
    {
        { 2, 1,{ 5, 7 } },
        { 7, 4,{ 9, 12 } }
    };

    // Restore the test department state.
    if (!testFacility.restoreFacilityDepartments(
        testDepartments,
        testDepartmentProjects))
    {
        std::cout << "TEST DEPARTMENT SETUP FAILED\n";
    }

    // Save the test facility.
    if (SaveSystem::saveFacility(testFacility, testPath))
    {
        std::cout << "\nSAVE SUCCESSFUL\n";

        // Change every resource before loading.
        testFacility.restoreResources(1, 10, 50, 20, 0);
        // Clear the anomaly registry before loading.
        testFacility.restoreAnomalies(
            std::vector<Anomaly>{}
        );
        // Clear completed departments and active construction.
        testFacility.restoreFacilityDepartments(
            std::vector<bool>(10, false),
            std::vector<SavedDepartmentProject>{}
        );
        // Remove all personnel before loading.
        testFacility.restoreStaffRoster(
            std::vector<std::unique_ptr<Staff>>{}
        );
        // Clear upgrade levels and active construction.
        testFacility.restoreFacilityUpgrades(
            std::vector<int>{ 0, 0, 0, 0 },
            std::vector<SavedUpgradeProject>{}
        );

        // Restore the previously saved resources.
        if (SaveSystem::loadFacility(testFacility, testPath))
        {
            std::cout << "\nLOAD SUCCESSFUL\n\n";

            std::cout << "Day: "
                << testFacility.getCurrentDay() << '\n';

            std::cout << "Power: "
                << testFacility.getPower() << '\n';

            std::cout << "Credits: "
                << testFacility.getCredits() << '\n';

            std::cout << "Stability: "
                << testFacility.getFacilityStability() << '\n';

            std::cout << "Research: "
                << testFacility.getResearchPoints() << '\n';

            // Display the restored anomaly registry.
            std::cout << "\nRESTORED ANOMALY REGISTRY\n";

            std::cout << "Registered Anomalies: "
                << testFacility.getAnomalies().size()
                << '\n';

            for (const Anomaly& anomaly :
                testFacility.getAnomalies())
            {
                std::cout << "ID: "
                    << anomaly.getAnomalyId()
                    << " | Name: "
                    << anomaly.getAnomalyName()
                    << " | Stability: "
                    << anomaly.getStability()
                    << '\n';
            }

            // Display the reconstructed personnel roster.
            std::cout << "\nRESTORED PERSONNEL REGISTRY\n";

            std::cout << "Registered Staff: "
                << testFacility.getStaffCount()
                << '\n';

            for (const Staff* staff : testFacility.getStaffRoster())
            {
                std::cout << "ID: " << staff->getStaffId()
                    << " | Name: " << staff->getStaffName()
                    << " | Type: " << staff->getStaffType()
                    << " | Cost: " << staff->getHiringCost()
                    << " | Skill: " << staff->getSkillLevel()
                    << " | Condition: " << staff->getStaffCondition()
                    << '\n';

                // Verify the reconstructed MissionSpecialist object.
                const MissionSpecialist* specialist =
                    dynamic_cast<const MissionSpecialist*>(staff);

                if (specialist != nullptr)
                {
                    std::cout << "Mission Proficiency: "
                        << specialist->getMissionProficiency()
                        << "/100\n";
                }
            }

            // ================= Restored Upgrade Levels ==================

            std::cout << "\nRESTORED UPGRADE LEVELS\n";

            for (int i = 0; i < 4; ++i)
            {
                std::cout << "Upgrade Type: " << i
                    << " | Level: "
                    << testFacility.getUpgradeLevel(i)
                    << "/3\n";
            }

            // ================= Restored Active Upgrades =================

            std::cout << "\nRESTORED ACTIVE UPGRADES\n";

            const auto restoredProjects =
                testFacility.getActiveProjects();

            std::cout << "Active Projects: "
                << restoredProjects.size() << '\n';

            for (const FacilityProject* project : restoredProjects)
            {
                const FacilityUpgrade* upgrade =
                    dynamic_cast<const FacilityUpgrade*>(project);

                if (upgrade == nullptr)
                {
                    continue;
                }

                std::cout << upgrade->getProjectName()
                    << " | Target Level: "
                    << upgrade->getUpgradeLevel()
                    << " | Days Remaining: "
                    << upgrade->getDaysRemaining()
                    << "/"
                    << upgrade->getTotalDuration()
                    << '\n';

                std::cout << "Assigned Staff: ";

                for (int staffID : upgrade->getAssignedStaffIds())
                {
                    std::cout << staffID << " ";
                }

                std::cout << '\n';
            }

            // ================= Restored Staff Availability ==============

            std::cout << "\nRESTORED STAFF AVAILABILITY\n";

            for (const Staff* staff : testFacility.getStaffRoster())
            {
                std::cout << "ID: " << staff->getStaffId()
                    << " | " << staff->getStaffName()
                    << " | "
                    << (testFacility.isStaffAvailable(staff->getStaffId())
                        ? "Available"
                        : "Assigned")
                    << '\n';
            }

            // ================= Restored Departments =====================

            std::cout << "\nRESTORED DEPARTMENT STATES\n";

            for (int i = 0; i < 10; ++i)
            {
                std::cout << "Department ID: " << i
                    << " | "
                    << (testFacility.isDepartmentBuilt(i)
                        ? "Completed"
                        : "Not Built")
                    << '\n';
            }

            // ================= Restored Active Departments ==============

            std::cout << "\nRESTORED ACTIVE DEPARTMENTS\n";

            const auto restoredDepartments =
                testFacility.getActiveDepartmentProjects();

            std::cout << "Active Department Projects: "
                << restoredDepartments.size() << '\n';

            for (const FacilityDepartmentProject* project :
                restoredDepartments)
            {
                std::cout << project->getProjectName()
                    << " | Days Remaining: "
                    << project->getDaysRemaining()
                    << "/"
                    << project->getTotalDuration()
                    << '\n';

                std::cout << "Assigned Staff: ";

                for (int staffID : project->getAssignedStaffIds())
                {
                    std::cout << staffID << " ";
                }

                std::cout << '\n';
            }

            // ================= Post-Load Upgrade Progression ============

            std::cout << "\nPOST-LOAD UPGRADE PROGRESSION\n";

            // Advance construction by one day.
            testFacility.processFacilityUpgrades();

            // Verify the completed upgrade level.
            std::cout << "\nPower Infrastructure Level: "
                << testFacility.getUpgradeLevel(0)
                << "/3\n";

            // Verify remaining active construction.
            const auto remainingProjects =
                testFacility.getActiveProjects();

            std::cout << "Remaining Active Projects: "
                << remainingProjects.size() << '\n';

            for (const FacilityProject* project : remainingProjects)
            {
                std::cout << project->getProjectName()
                    << " | Days Remaining: "
                    << project->getDaysRemaining()
                    << '\n';
            }

            // Verify personnel release and retained assignments.
            std::cout << "\nPOST-COMPLETION STAFF AVAILABILITY\n";

            for (const Staff* staff : testFacility.getStaffRoster())
            {
                std::cout << "ID: " << staff->getStaffId()
                    << " | " << staff->getStaffName()
                    << " | "
                    << (testFacility.isStaffAvailable(staff->getStaffId())
                        ? "Available"
                        : "Assigned")
                    << '\n';
            }

            // ================= Post-Load Department Progression =========

            std::cout << "\nPOST-LOAD DEPARTMENT PROGRESSION\n";

            // Advance restored department construction by one day.
            testFacility.processDepartmentConstruction();

            // Verify Engineering Workshop completion.
            std::cout << "\nEngineering Workshop: "
                << (testFacility.isDepartmentBuilt(2)
                    ? "Completed"
                    : "Not Built")
                << '\n';

            // Retrieve remaining department construction projects.
            const auto remainingDepartments =
                testFacility.getActiveDepartmentProjects();

            std::cout << "Remaining Department Projects: "
                << remainingDepartments.size() << '\n';

            for (const FacilityDepartmentProject* project :
                remainingDepartments)
            {
                std::cout << project->getProjectName()
                    << " | Days Remaining: "
                    << project->getDaysRemaining()
                    << '\n';
            }

            // Verify personnel availability after department completion.
            std::cout << "\nPOST-DEPARTMENT STAFF AVAILABILITY\n";

            for (const Staff* staff : testFacility.getStaffRoster())
            {
                std::cout << "ID: " << staff->getStaffId()
                    << " | " << staff->getStaffName()
                    << " | "
                    << (testFacility.isStaffAvailable(staff->getStaffId())
                        ? "Available"
                        : "Assigned")
                    << '\n';
            }
        }
        else
        {
            std::cout << "\nLOAD FAILED\n";
        }
    }
    else
    {
        std::cout << "\nSAVE FAILED\n";
    }

    std::cout << "\nPress ENTER to continue...";
    std::cin.get();

    // ================= End Temporary Save/Load Test =============

    // Play the background music assigned to the current facility day.
    Sound::PlayDailyMusic(facility.getCurrentDay());

    // Display the main menu once.
    displayMainMenu();

    // Save the menu input position.
    COORD menuInputPosition = Helper::GetCursorPosition();

    // Move the saved position to the beginning of the prompt.
    menuInputPosition.X = 0;

    // ================= Temporary Guide Integration ==============

    // Display the C.H.A.O.S. Operations Guide.
    const GameplayGuide gameplayGuide;
    gameplayGuide.display();

    // Restore the main menu input prompt.
    restoreMainMenuPrompt(menuInputPosition);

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
    std::cout << "12. C.H.A.O.S. Operations Guide\n";
    std::cout << "13. Exit\n";
    std::cout << Helper::SCARLET << "==================================================\n" << Helper::RESET;
    std::cout << "Select an option: ";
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

    // Process scheduled anomaly communications.
    secretConsole.processDailyCommunications(
        facility.getCurrentDay());

    // Process active mission progression.
    fieldOperations.processMissionProgress();

    // Record the number of anomalies before mission reward processing.
    const std::size_t previousAnomalyCount =
        facility.getAnomalies().size();

    // Capture output generated by completed mission processing.
    const std::string missionReport =
        Helper::CaptureOutput([this]()
            {
                fieldOperations.processCompletedMissions();
            });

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
            12);

    // Display completed mission results beneath the daily summary.
    Helper::MoveCursor(60, summaryRow++);

    std::cout << Helper::CYAN
        << "MISSION ACTIVITY"
        << Helper::RESET;

    std::istringstream missionInput(missionReport);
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

    // Play the background music assigned to the new facility day.
    Sound::PlayDailyMusic(facility.getCurrentDay());
}