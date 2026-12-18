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
        // Tracks individual exhaustive deterministic evaluations.
        int deterministic_checks = 0;
    };

    // ===================== Test Execution ===================

    // Run all automated tests and return the results.
    TestResults runAllTests();

    // ================= Core Facility Tests ==================

    void testAnomalyMaintenance(TestResults& results);

    void testAnomalyStabilityDecay(TestResults& results);

    void testAnomalyRegistration(TestResults& results);

    void testResearchSystem(TestResults& results);

    void testStaffRoster(TestResults& results);

    void testDepartmentConstruction(TestResults& results);

    void testDepartmentStartResults(TestResults& results);

    void testDailyOperationsLifecycle(TestResults& results);

    void testDailyResourceTransactions(TestResults& results);

    void testDailyResourceAccountingBoundaries(TestResults& results);

    void testDailyResourceSourceAttribution(TestResults& results);

    void testDailyAnomalyAccounting(TestResults& results);

    void testDailyGovernmentFunding(TestResults& results);

    // ================= Narrative System Tests =================

    void testNarrativeCommunications(TestResults& results);

    // ================= Intelligence Mission Tests ==============

    void testIntelligenceMissions(TestResults& results);

    // ================= Technology System Tests =================

    void testTechnologySystem(TestResults& results);

    // ============== Staff Specialization Tests ==============

    void testResearcher(TestResults& results);

    void testTechnician(TestResults& results);

    void testContainmentSpecialist(TestResults& results);

    void testSecurityOfficer(TestResults& results);

    void testMedicalOfficer(TestResults& results);

    void testMissionSpecialist(TestResults& results);

    // =============== Staff Generation Tests =================

    void testStaffSkillGeneration(TestResults& results);

}