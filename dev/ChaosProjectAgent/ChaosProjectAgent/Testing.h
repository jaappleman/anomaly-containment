#pragma once

// ============================================================
// Testing.h
// Purpose: Declares automated system tests and the structure
//          used to track test results and scenario simulations.
// ============================================================

namespace Testing
{
    // ===================== Test Results =====================

    // Stores the results of the automated system tests.
    struct TestResults
    {
        int tests_passed = 0;
        int tests_failed = 0;
        int scenario_simulations = 0;
    };

    // ===================== Test Execution ===================

    // Run all automated tests and return the results.
    TestResults runAllTests();

    // ================= Core Facility Tests ==================

    void testAnomalyMaintenance(TestResults& results);

    void testAnomalyStabilityDecay(TestResults& results);

    void testAnomalyRegistration(TestResults& results);

    void testAnomalyCatalog(TestResults& results);

    void testAnomalyDiscovery(TestResults& results);

    void testResearchSystem(TestResults& results);

    void testStaffRoster(TestResults& results);

    void testDepartmentConstruction(TestResults& results);

    void testDepartmentStartResults(TestResults& results);

    // ============== Staff Specialization Tests ==============

    void testResearcher(TestResults& results);

    void testTechnician(TestResults& results);

    void testContainmentSpecialist(TestResults& results);

    void testSecurityOfficer(TestResults& results);

    void testMedicalOfficer(TestResults& results);

    void testMissionSpecialist(TestResults& results);

    // ==================== Mission Tests =====================

    void testMissionOutcomes(TestResults& results);

    // Verify mission discovery reward configuration.
    void testMissionDiscoveryConfiguration(TestResults& results);

    void testMissionCatalogDiscoveryConfiguration(
        TestResults& results
    );

    // =============== Staff Generation Tests =================

    void testStaffSkillGeneration(TestResults& results);

}