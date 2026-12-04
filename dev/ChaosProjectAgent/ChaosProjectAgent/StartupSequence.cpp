
// ============================================================
// StartupSequence.cpp
// Purpose: Manages the application startup sequence, system
//          initialization, automated diagnostics, and launch
//          presentation.
// ============================================================

// ======================== Includes ==========================

// Corresponding header
#include "StartupSequence.h"

// Project dependencies
#include "Testing.h"
#include "Helper.h"

// Standard libraries
#include <iostream>
#include <string_view>

// Windows console utilities
#include <conio.h>
#include <Windows.h>

// ============================================================
//                    STARTUP SEQUENCE
// ============================================================


namespace StartupSequence
{

    // Wait for a specified duration, allowing the player to skip.
    // Returns true if a keypress interrupts the delay.
    [[nodiscard]] static bool waitWithSkip(int milliseconds)
    {
        // Check for keyboard input every 25 milliseconds.
        constexpr int interval = 25;

        for (int elapsed = 0; elapsed < milliseconds; elapsed += interval)
        {
            // Consume the keypress and signal a skip request.
            if (_kbhit())
            {
                _getch();
                return true;
            }

            Sleep(interval);
        }

        return false;
    }


    // ==================== Startup Animation =====================

    // Display the initial startup artwork and allow the player
    // to bypass the remaining loading sequence.
    [[nodiscard]] static bool displayStartupAnimation()
    {
        std::cout << "\n";

        // Wait before displaying the startup artwork.
        bool skipLoading = waitWithSkip(800);

        if (!skipLoading)
        {
            Helper::AnomalyMenuIcon();

            // Allow the player to view the startup artwork.
            skipLoading = waitWithSkip(1800);
        }

        // Prepare the console for network initialization.
        Helper::ClearConsoleWindow();

        return skipLoading;
    }


    // ================= Network Initialization ===================

    // Display the C.H.A.O.S. network initialization sequence.
    static void displayNetworkInitialization()
    {
        // Display the internal network banner.
        std::cout << Helper::ICE_BLUE
            << "============================================================\n"
            << "              C.H.A.O.S. INTERNAL NETWORK                  \n"
            << "============================================================\n"
            << Helper::RESET;

        // Display the application title.
        std::cout << Helper::BRIGHT_WHITE
            << Helper::BOLD
            << "ANOMALY//CONTAINMENT"
            << Helper::RESET
            << "\n";

        std::cout << Helper::LIGHT_GRAY
            << "SECURE FACILITY MANAGEMENT TERMINAL"
            << Helper::RESET
            << "\n\n";

        // Initialize the C.H.A.O.S. network.
        std::cout << Helper::STEEL_BLUE
            << "Initializing C.H.A.O.S. network...\n"
            << "Establishing secure connection...\n"
            << Helper::RESET;

        std::cout << Helper::EMERALD
            << "Connection established.\n\n"
            << Helper::RESET;

        // Verify personnel credentials.
        std::cout << Helper::CYAN
            << "Verifying personnel credentials...\n"
            << Helper::RESET;

        std::cout << Helper::GREEN
            << "Personnel identity confirmed.\n"
            << "Clearance level accepted.\n\n"
            << Helper::RESET;

        // Initialize facility infrastructure.
        std::cout << Helper::STEEL_BLUE
            << "Initializing Facility infrastructure...\n"
            << "Establishing internal communications...\n"
            << "Connecting security network...\n"
            << Helper::RESET;

        // Load databases and archives.
        std::cout << Helper::CYAN
            << "Accessing personnel database...\n"
            << "Loading anomaly registry...\n"
            << "Loading containment protocols...\n"
            << "Loading incident archives...\n\n"
            << Helper::RESET;
    }


    // =================== System File Loading ====================

    // Display the simulated system file loading sequence.
    // Returns true if the player bypasses the loading sequence.
    [[nodiscard]] static bool displaySystemFileLoading(bool skipLoading)
    {
        // Fixed registry of system filenames displayed during startup.
        static constexpr std::string_view systemFiles[] =
        {
            "main.cpp",
            "Anomaly.cpp",
            "AnomalyDatabase.cpp",
            "AnomalyResearch.cpp",
            "ContainmentSpecialist.cpp",
            "Facility.cpp",
            "FacilityAnomalyResearch.cpp",
            "FacilityDepartmentManagement.cpp",
            "FacilityDepartmentProject.cpp",
            "FacilityOperations.cpp",
            "FacilityProject.cpp",
            "FacilityStaff.cpp",
            "FacilityUpgrade.cpp",
            "FacilityUpgradeManagement.cpp",
            "Game.cpp",
            "MedicalOfficer.cpp",
            "Mission.cpp",
            "MissionDatabase.cpp",
            "MissionSpecialist.cpp",
            "Researcher.cpp",
            "SecurityOfficer.cpp",
            "Staff.cpp",
            "StartupSequence.cpp",
            "Technician.cpp",
            "Testing.cpp"
        };

        std::cout << "\nLoading system files...\n\n";

        // Preserve any previous skip request.
        if (skipLoading)
        {
            return true;
        }

        // Display the loading animation for each registered file.
        for (const std::string_view file : systemFiles)
        {
            std::cout << Helper::STEEL_BLUE
                << "Loading " << file << "...\n"
                << Helper::RESET;

            if (waitWithSkip(100))
            {
                return true;
            }

            std::cout << Helper::EMERALD
                << file << " loaded.\n"
                << Helper::RESET;

            if (waitWithSkip(50))
            {
                return true;
            }
        }

        // Allow the player to review the completed loading sequence.
        if (waitWithSkip(1000))
        {
            return true;
        }

        // Confirm successful completion.
        std::cout << "\n"
            << Helper::EMERALD
            << Helper::BOLD
            << "All system files loaded.\n"
            << Helper::RESET
            << "\n";

        return false;
    }

    // ================= Personnel Authorization ==================

        // Display personnel access authorization and security reminders.
        // Returns true if the player bypasses the loading sequence.
    [[nodiscard]] static bool displayPersonnelAuthorization(bool skipLoading)
    {
        // Preserve any previous skip request.
        if (skipLoading)
        {
            return true;
        }

        // Confirm completion of automated system testing.
        std::cout << "\n"
            << Helper::CYAN
            << "All system tests complete.\n"
            << Helper::RESET
            << "\n";

        // Display personnel access authorization.
        std::cout << Helper::EMERALD
            << "============================================================\n"
            << "                 PERSONNEL ACCESS GRANTED                   \n"
            << "============================================================\n"
            << Helper::RESET
            << "\n";

        std::cout << Helper::BRIGHT_WHITE
            << Helper::BOLD
            << "Welcome back, Personnel.\n"
            << Helper::RESET
            << "\n";

        if (waitWithSkip(1200))
        {
            return true;
        }

        std::cout << "Authorization confirmed.\n\n";

        // Display the personnel security reminder.
        std::cout << Helper::AMBER
            << Helper::BOLD
            << "REMINDER:\n"
            << Helper::RESET;

        std::cout << Helper::LIGHT_GRAY
            << "You are authorized to access this terminal.\n"
            << Helper::RESET;

        if (waitWithSkip(1200))
        {
            return true;
        }

        // Display the final narrative warning.
        std::cout << Helper::BRIGHT_WHITE
            << Helper::BOLD
            << "This does not necessarily mean you are alone.\n"
            << Helper::RESET
            << "\n";

        return false;
    }

    // ==================== System Diagnostics ====================

    // Display the simulated facility diagnostic sequence.
    // Returns true if the player bypasses the loading sequence.
    [[nodiscard]] static bool displaySystemDiagnostics(bool skipLoading)
    {
        // Preserve any previous skip request.
        if (skipLoading)
        {
            return true;
        }

        // Confirm facility initialization.
        std::cout << Helper::EMERALD
            << "Facility systems initialized.\n"
            << Helper::RESET;

        std::cout << Helper::LIGHT_GRAY
            << "Awaiting diagnostic verification...\n\n"
            << Helper::RESET;

        // Display mandatory system diagnostics.
        std::cout << Helper::CYAN
            << "Running mandatory system diagnostics...\n"
            << "Verifying containment integrity...\n"
            << "Verifying personnel database...\n"
            << "Verifying anomaly registry...\n"
            << "Verifying security infrastructure...\n\n"
            << Helper::RESET;

        // Display the unresolved system discrepancy.
        std::cout << Helper::AMBER
            << Helper::BOLD
            << "WARNING: 1 UNRESOLVED SYSTEM DISCREPANCY.\n"
            << Helper::RESET;

        if (waitWithSkip(1800))
        {
            return true;
        }

        // Confirm that the discrepancy has been recorded.
        std::cout << Helper::DARK_GOLD
            << "Discrepancy logged.\n"
            << Helper::RESET;

        if (waitWithSkip(1200))
        {
            return true;
        }

        // Display the official discrepancy classification.
        std::cout << Helper::LIGHT_GRAY
            << "Status: NON-CRITICAL.\n"
            << "Further investigation is not required.\n\n"
            << Helper::RESET;

        return false;
    }



    // =================== Automated Test Summary =================

    // Display the mandatory automated system diagnostic report.
    // Returns the updated startup skip state.
    [[nodiscard]] static bool displayTestSummary(
        const Testing::TestResults& results,
        bool skipLoading)
    {
        // Prepare the diagnostic report unless loading was bypassed.
        if (!skipLoading)
        {
            std::cout << Helper::STEEL_BLUE
                << "Preparing system diagnostic report...\n"
                << Helper::RESET;

            skipLoading = waitWithSkip(1200);
        }

        // Calculate the total number of test executions.
        const int totalExecutions =
            results.tests_passed +
            results.tests_failed +
            results.scenario_simulations;

        // Determine whether all automated tests passed.
        const bool allTestsPassed = results.tests_failed == 0;

        // Display the diagnostic report heading.
        std::cout << Helper::CYAN
            << "========== TEST SUMMARY ==========\n"
            << Helper::RESET;

        std::cout << Helper::EMERALD
            << "Tests Passed: " << results.tests_passed << '\n'
            << Helper::RESET;

        std::cout << Helper::SCARLET
            << "Tests Failed: " << results.tests_failed << '\n'
            << Helper::RESET;

        std::cout << Helper::CYAN
            << "Scenario Simulations: "
            << results.scenario_simulations << '\n'
            << Helper::RESET;

        std::cout << Helper::BRIGHT_WHITE
            << "Total Executions: " << totalExecutions << '\n'
            << Helper::RESET;

        // Display the overall diagnostic result.
        std::cout << Helper::BOLD
            << (allTestsPassed
                ? Helper::EMERALD
                : Helper::SCARLET)
            << "Overall Result: "
            << (allTestsPassed
                ? "ALL TESTS PASSED"
                : "FAILURES DETECTED")
            << Helper::RESET
            << '\n';

        // Display the diagnostic report footer.
        std::cout << Helper::CYAN
            << "==================================\n"
            << Helper::RESET
            << "\n";

        return skipLoading;
    }

    // ================= Final Startup Presentation ===============

    // Display the final startup presentation and prepare the
    // console for the main game interface.
    static void displayFinalStartup(bool skipLoading)
    {
        // Display the C.H.A.O.S. artwork.
        Helper::ChaosIcon();

        // Initialize the user environment.
        if (!skipLoading)
        {
            std::cout << "\n"
                << Helper::STEEL_BLUE
                << "Initializing user environment...\n"
                << Helper::RESET;

            skipLoading = waitWithSkip(1800);
        }

        // Display the appropriate startup completion message.
        if (skipLoading)
        {
            std::cout << "\n"
                << Helper::CYAN
                << "LOADING SEQUENCE BYPASSED.\n"
                << "SYSTEM READY.\n";
        }
        else
        {
            std::cout << Helper::LIGHT_GRAY
                << "Loading ["
                << Helper::BLINK
                << Helper::BRICK_RED
                << " anomaly//containment "
                << Helper::RESET
                << Helper::LIGHT_GRAY
                << "] now...\n\n";
        }

        // Display the console configuration reminder.
        std::cout << Helper::EMERALD
            << "Maximize console window before continuing for best performance.\n"
            << Helper::RESET;

        // Transition to the main game interface.
        Helper::Wipe();
    }

    // ===================== Startup Execution ====================

    // Coordinate the complete application startup sequence.
    void run()
    {
        // Display the initial startup presentation.
        bool skipLoading = displayStartupAnimation();
        displayNetworkInitialization();

        // Display system loading and diagnostics.
        skipLoading = displaySystemFileLoading(skipLoading);
        skipLoading = displaySystemDiagnostics(skipLoading);

        // Execute mandatory automated system tests.
        const Testing::TestResults results = Testing::runAllTests();

        // Display personnel authorization and diagnostic results.
        skipLoading = displayPersonnelAuthorization(skipLoading);
        skipLoading = displayTestSummary(results, skipLoading);

        // Complete the startup presentation.
        displayFinalStartup(skipLoading);
    }
}