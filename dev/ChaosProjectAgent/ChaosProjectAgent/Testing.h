#pragma once

#include <string>

namespace Testing
{
    // Stores the results of the automated system tests.
    struct TestResults
    {
        int tests_passed = 0;
        int tests_failed = 0;
        int scenario_simulations = 0;
    };

    // Run all automated tests and return the results.
    TestResults runAllTests();

    // Core facility system tests.
    void testAnomalyMaintenance(int& tests_passed, int& tests_failed);
    void testAnomalyRegistration(int& tests_passed, int& tests_failed);
    void testResearchSystem(int& tests_passed, int& tests_failed);
    void testStaffRoster(int& tests_passed, int& tests_failed);
    void testDiscoveredAnomalyRegistration(
        int& tests_passed, int& tests_failed);
    void testAnomalyResearchRewards(
        int& tests_passed, int& tests_failed);
    
    // Archive dossier display tests.
    void testResearchDossierDisplay(
        int& tests_passed, int& tests_failed);

    // Staff specialization tests.
    void testResearcher(int& tests_passed, int& tests_failed);
    void testTechnician(int& tests_passed, int& tests_failed);
    void testContainmentSpecialist(int& tests_passed, int& tests_failed);
    void testSecurityOfficer(int& tests_passed, int& tests_failed);
    void testMedicalOfficer(int& tests_passed, int& tests_failed);
    void testMissionSpecialist(int& tests_passed, int& tests_failed);
    void testMissionOutcomes(int& tests_passed, int& tests_failed);

    // Helper function tests
    void testHelperFunctions(int& tests_passed, int& tests_failed, TestResults& results);
}