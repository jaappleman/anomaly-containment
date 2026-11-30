// Core systems
#include "StartupSequence.h"
#include "Testing.h"

// Utilities and visual assets
#include "Helper.h"

// Standard libraries
#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>

// ============================================================
//                    STARTUP SEQUENCE
// ============================================================

namespace StartupSequence
{
    void run()
    {
        // ============================================================
        //                  SYSTEM FILE REGISTRY
        // ============================================================

        const std::vector<std::string> systemFiles =
        {
            "main.cpp",
            "Anomaly.cpp",
            "AnomalyDatabase.cpp",
            "AnomalyResearch.cpp",
            "ArchiveInitializer.cpp",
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

        std::cout << "\n";

        std::this_thread::sleep_for(
            std::chrono::milliseconds(800));

        Helper::AnomalyMenuIcon();

        std::this_thread::sleep_for(
            std::chrono::milliseconds(1800));
        
        Helper::ClearConsoleWindow();

        std::cout << Helper::ICE_BLUE;
        std::cout << "============================================================\n";
        std::cout << "              C.H.A.O.S. INTERNAL NETWORK                  \n";
        std::cout << "============================================================\n";
        std::cout << Helper::RESET;

        std::cout << Helper::BRIGHT_WHITE
            << Helper::BOLD
            << "ANOMALY//CONTAINMENT"
            << Helper::RESET
            << "\n";

        std::cout << Helper::LIGHT_GRAY
            << "SECURE FACILITY MANAGEMENT TERMINAL"
            << Helper::RESET
            << "\n\n";

        // Foundation network initialization
        std::cout << Helper::STEEL_BLUE
            << "Initializing C.H.A.O.S. network...\n"
            << "Establishing secure connection...\n"
            << Helper::RESET;

        std::cout << Helper::EMERALD
            << "Connection established.\n\n"
            << Helper::RESET;


        // Personnel verification
        std::cout << Helper::CYAN
            << "Verifying personnel credentials...\n"
            << Helper::RESET;

        std::cout << Helper::GREEN
            << "Personnel identity confirmed.\n"
            << "Clearance level accepted.\n\n"
            << Helper::RESET;

        // Facility infrastructure initialization
        std::cout << Helper::STEEL_BLUE
            << "Initializing Facility infrastructure...\n"
            << "Establishing internal communications...\n"
            << "Connecting security network...\n"
            << Helper::RESET;

        // Database and archive loading
        std::cout << Helper::CYAN
            << "Accessing personnel database...\n"
            << "Loading anomaly registry...\n"
            << "Loading containment protocols...\n"
            << "Loading incident archives...\n\n"
            << Helper::RESET;

        std::cout << "\nLoading system files...\n\n";

        for (const std::string& file : systemFiles)
        {
            std::cout << Helper::STEEL_BLUE
                << "Loading " << file << "...\n"
                << Helper::RESET;

            std::this_thread::sleep_for(
                std::chrono::milliseconds(100));

            std::cout << Helper::EMERALD
                << file << " loaded.\n"
                << Helper::RESET;

            std::this_thread::sleep_for(
                std::chrono::milliseconds(50));
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(1000));

        // System file loading completion
        std::cout << "\n"
            << Helper::EMERALD
            << Helper::BOLD
            << "All system files loaded.\n"
            << Helper::RESET
            << "\n";

        // Initialization completion
        std::cout << Helper::EMERALD
            << "Facility systems initialized.\n"
            << Helper::RESET;

        std::cout << Helper::LIGHT_GRAY
            << "Awaiting diagnostic verification...\n\n"
            << Helper::RESET;

        // Mandatory system diagnostics
        std::cout << Helper::CYAN
            << "Running mandatory system diagnostics...\n"
            << "Verifying containment integrity...\n"
            << "Verifying personnel database...\n"
            << "Verifying anomaly registry...\n"
            << "Verifying security infrastructure...\n\n"
            << Helper::RESET;

        // Unresolved system discrepancy
        std::cout << Helper::AMBER
            << Helper::BOLD
            << "WARNING: 1 UNRESOLVED SYSTEM DISCREPANCY.\n"
            << Helper::RESET;

        std::this_thread::sleep_for(
            std::chrono::milliseconds(1800));

        std::cout << Helper::DARK_GOLD
            << "Discrepancy logged.\n"
            << Helper::RESET;

        std::this_thread::sleep_for(
            std::chrono::milliseconds(1200));

        std::cout << Helper::LIGHT_GRAY
            << "Status: NON-CRITICAL.\n"
            << "Further investigation is not required.\n\n"
            << Helper::RESET;

        Testing::TestResults results = Testing::runAllTests();

        std::cout << "\n"
            << Helper::CYAN
            << "All system tests complete.\n"
            << Helper::RESET
            << "\n";

        // Personnel access authorization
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

        std::this_thread::sleep_for(
            std::chrono::milliseconds(1200));

        std::cout << "Authorization confirmed.\n\n";

        // Personnel reminder
        std::cout << Helper::AMBER
            << Helper::BOLD
            << "REMINDER:\n"
            << Helper::RESET;

        std::cout << Helper::LIGHT_GRAY
            << "You are authorized to access this terminal.\n"
            << Helper::RESET;

        std::this_thread::sleep_for(
            std::chrono::milliseconds(1200));

        std::cout << Helper::BRIGHT_WHITE
            << Helper::BOLD
            << "This does not necessarily mean you are alone.\n"
            << Helper::RESET
            << "\n";

        int total_executions =
            results.tests_passed +
            results.tests_failed +
            results.scenario_simulations;

        std::cout << Helper::STEEL_BLUE
            << "Preparing system diagnostic report...\n"
            << Helper::RESET;

        std::this_thread::sleep_for(
            std::chrono::milliseconds(1200));
        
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
            << "Total Executions: " << total_executions << '\n'
            << Helper::RESET;

        std::cout << Helper::BOLD
            << (results.tests_failed == 0
                ? Helper::EMERALD
                : Helper::SCARLET)
            << "Overall Result: "
            << (results.tests_failed == 0
                ? "ALL TESTS PASSED"
                : "FAILURES DETECTED")
            << Helper::RESET
            << '\n';

        std::cout << Helper::CYAN
            << "==================================\n"
            << Helper::RESET
            << "\n";

        Helper::ChaosIcon();

        std::cout << "\n"
            << Helper::STEEL_BLUE
            << "Initializing user environment...\n"
            << Helper::RESET;

        std::this_thread::sleep_for(
            std::chrono::milliseconds(1800));

        std::cout << Helper::LIGHT_GRAY
            << "Loading ["
            << Helper::BLINK
            << Helper::BRICK_RED
            << " anomaly//containment "
            << Helper::RESET
            << Helper::LIGHT_GRAY
            << "] now...\n\n"
            << Helper::RESET;

        Helper::Wipe();
    }
}