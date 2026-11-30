
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include "AnomalyDatabase.h"
#include "AnomalyDossierDisplay.h"
#include "ArchiveTesting.h"
#include "ArchiveInitializer.h"
#include "Helper.h"

namespace Testing
{
    // ============================================================
    //                     TEST RESULT UTILITY
    // ============================================================

    // Records test results, updates counters, and displays the result.
    void recordArchiveTestResult(
        bool test_passed,
        const std::string& test_name,
        int& tests_passed,
        int& tests_failed)
    {
        if (test_passed)
        {
            tests_passed++;
        }
        else
        {
            tests_failed++;
        }

        std::cout << test_name << " Test: "
            << Helper::PEACH << (test_passed ? "PASS" : "FAIL") << '\n' << Helper::RESET;
    }

    // ============================================================
    //                  ARCHIVE TEST CONTEXT
    // ============================================================

    struct ArchiveTestContext
    {
        Archive::AnomalyDatabase database;
        int& tests_passed;
        int& tests_failed;
    };


    // ============================================================
    //                  DATABASE INSERTION TESTS
    // ============================================================

    void testDatabaseInsertion(ArchiveTestContext& context)
    {
        Archive::AnomalyDatabase& database = context.database;

        int& tests_passed = context.tests_passed;
        int& tests_failed = context.tests_failed;

        bool test_passed = false;

        // --------------------------------------------------
        // INITIAL DATABASE STATE
        // --------------------------------------------------

        test_passed = database.isEmpty()
            && database.getDossierCount() == 0;

        recordArchiveTestResult(
            test_passed,
            "Initial Database State",
            tests_passed,
            tests_failed
        );


        // --------------------------------------------------
        // SUCCESSFUL DOSSIER INSERTION
        // --------------------------------------------------

        Archive::AnomalyDossier dossier;

        dossier.id = "AX001";
        dossier.designation = "The Watcher";
        dossier.aliases.push_back("The Watcher");

        bool insertion_success = database.addDossier(dossier);

        test_passed = insertion_success
            && database.getDossierCount() == 1
            && database.dossierExists("AX001");

        recordArchiveTestResult(
            test_passed,
            "Successful Dossier Insertion",
            tests_passed,
            tests_failed
        );

        std::cout << "Insertion Successful: "
            << insertion_success << '\n';

        std::cout << "Database Count: "
            << database.getDossierCount() << '\n';


        // --------------------------------------------------
        // DUPLICATE DOSSIER ID
        // --------------------------------------------------

        Archive::AnomalyDossier duplicate_id;

        duplicate_id.id = "AX001";
        duplicate_id.designation = "The Silent Figure";

        bool duplicate_id_success =
            database.addDossier(duplicate_id);

        test_passed = !duplicate_id_success
            && database.getDossierCount() == 1;

        recordArchiveTestResult(
            test_passed,
            "Duplicate Dossier ID",
            tests_passed,
            tests_failed
        );


        // --------------------------------------------------
        // DUPLICATE DESIGNATION
        // --------------------------------------------------

        Archive::AnomalyDossier duplicate_designation;

        duplicate_designation.id = "AX002";
        duplicate_designation.designation = "The Watcher";

        bool duplicate_designation_success =
            database.addDossier(duplicate_designation);

        test_passed = !duplicate_designation_success
            && database.getDossierCount() == 1;

        recordArchiveTestResult(
            test_passed,
            "Duplicate Designation",
            tests_passed,
            tests_failed
        );


        // --------------------------------------------------
        // SHARED ALIASES
        // --------------------------------------------------

        Archive::AnomalyDossier shared_alias;

        shared_alias.id = "AX002";
        shared_alias.designation = "The Silent Figure";
        shared_alias.aliases.push_back("The Watcher");

        bool shared_alias_success =
            database.addDossier(shared_alias);

        test_passed = shared_alias_success
            && database.getDossierCount() == 2
            && database.aliasExists("The Watcher");

        recordArchiveTestResult(
            test_passed,
            "Shared Aliases",
            tests_passed,
            tests_failed
        );
    }


    // ============================================================
    //              DATABASE UPDATE AND RETRIEVAL TESTS
    // ============================================================

    void testDatabaseUpdatesAndRetrieval(ArchiveTestContext& context)
    {
        Archive::AnomalyDatabase& database = context.database;

        int& tests_passed = context.tests_passed;
        int& tests_failed = context.tests_failed;

        bool test_passed = false;

        // --------------------------------------------------
        // SUCCESSFUL DOSSIER UPDATE
        // --------------------------------------------------

        Archive::AnomalyDossier updated_dossier;

        database.getDossierCopy("AX001", updated_dossier);

        updated_dossier.physicalDescription =
            "A tall humanoid figure with indistinct features.";

        bool update_success =
            database.updateDossier(updated_dossier);

        const Archive::AnomalyDossier* retrieved_dossier =
            database.findDossierById("AX001");

        test_passed = update_success
            && retrieved_dossier != nullptr
            && retrieved_dossier->physicalDescription
            == "A tall humanoid figure with indistinct features.";

        recordArchiveTestResult(
            test_passed,
            "Successful Dossier Update",
            tests_passed,
            tests_failed
        );


        // --------------------------------------------------
        // INVALID DOSSIER UPDATE
        // --------------------------------------------------

        Archive::AnomalyDossier invalid_update;

        invalid_update.id = "AX999";
        invalid_update.designation = "Unknown Entity";

        bool invalid_update_success =
            database.updateDossier(invalid_update);

        test_passed = !invalid_update_success
            && database.getDossierCount() == 2;

        recordArchiveTestResult(
            test_passed,
            "Invalid Dossier Update",
            tests_passed,
            tests_failed
        );


        // --------------------------------------------------
        // DOSSIER RETRIEVAL
        // --------------------------------------------------

        const Archive::AnomalyDossier* found_dossier =
            database.findDossierById("AX002");

        test_passed = found_dossier != nullptr
            && found_dossier->designation == "The Silent Figure";

        recordArchiveTestResult(
            test_passed,
            "Dossier Retrieval",
            tests_passed,
            tests_failed
        );


        // --------------------------------------------------
        // DOSSIER COPY
        // --------------------------------------------------

        Archive::AnomalyDossier dossier_copy;

        bool copy_success =
            database.getDossierCopy("AX001", dossier_copy);

        test_passed = copy_success
            && dossier_copy.id == "AX001"
            && dossier_copy.designation == "The Watcher";

        recordArchiveTestResult(
            test_passed,
            "Dossier Copy",
            tests_passed,
            tests_failed
        );


        // --------------------------------------------------
        // SUCCESSFUL DOSSIER REMOVAL
        // --------------------------------------------------

        bool removal_success = database.removeDossier("AX002");

        test_passed = removal_success
            && !database.dossierExists("AX002")
            && database.getDossierCount() == 1;

        recordArchiveTestResult(
            test_passed,
            "Successful Dossier Removal",
            tests_passed,
            tests_failed
        );


        // --------------------------------------------------
        // INVALID DOSSIER REMOVAL
        // --------------------------------------------------

        bool invalid_removal_success =
            database.removeDossier("AX999");

        test_passed = !invalid_removal_success
            && database.getDossierCount() == 1;

        recordArchiveTestResult(
            test_passed,
            "Invalid Dossier Removal",
            tests_passed,
            tests_failed
        );
    }


    // ============================================================
    //             DATABASE SEARCH AND FILTER TESTS
    // ============================================================

    void testDatabaseSearchAndFilters(ArchiveTestContext& context)
    {
        Archive::AnomalyDatabase& database = context.database;

        int& tests_passed = context.tests_passed;
        int& tests_failed = context.tests_failed;

        bool test_passed = false;

        // --------------------------------------------------
        // SEARCH BY DESIGNATION
        // --------------------------------------------------

        std::vector<const Archive::AnomalyDossier*> designation_results =
            database.findDossiersByDesignation("The Watcher");

        test_passed = designation_results.size() == 1
            && designation_results[0]->id == "AX001";

        recordArchiveTestResult(
            test_passed,
            "Search By Designation",
            tests_passed,
            tests_failed
        );


        // --------------------------------------------------
        // SEARCH BY ALIAS
        // --------------------------------------------------

        std::vector<const Archive::AnomalyDossier*> alias_results =
            database.findDossiersByAlias("The Watcher");

        test_passed = alias_results.size() == 1
            && alias_results[0]->id == "AX001";

        recordArchiveTestResult(
            test_passed,
            "Search By Alias",
            tests_passed,
            tests_failed
        );


        // --------------------------------------------------
        // GENERAL DOSSIER SEARCH
        // --------------------------------------------------

        std::vector<const Archive::AnomalyDossier*> search_results =
            database.searchDossiers("Watcher");

        test_passed = search_results.size() == 1
            && search_results[0]->id == "AX001";

        recordArchiveTestResult(
            test_passed,
            "General Dossier Search",
            tests_passed,
            tests_failed
        );


        // --------------------------------------------------
        // THREAT LEVEL FILTER
        // --------------------------------------------------

        Archive::AnomalyDossier classification_dossier;

        classification_dossier.id = "AX003";
        classification_dossier.designation = "The Red Signal";
        classification_dossier.threatLevel = Archive::ThreatLevel::HIGH;

        bool classification_insertion =
            database.addDossier(classification_dossier);

        std::vector<const Archive::AnomalyDossier*> threat_results =
            database.findDossiersByThreatLevel(Archive::ThreatLevel::HIGH);

        test_passed = classification_insertion
            && threat_results.size() == 1
            && threat_results[0]->id == "AX003";

        recordArchiveTestResult(
            test_passed,
            "Threat Level Filter",
            tests_passed,
            tests_failed
        );


        // --------------------------------------------------
        // CONTAINMENT DIFFICULTY FILTER
        // --------------------------------------------------

        classification_dossier.containmentDifficulty =
            Archive::ContainmentDifficulty::EXTREME;

        bool difficulty_update =
            database.updateDossier(classification_dossier);

        std::vector<const Archive::AnomalyDossier*> difficulty_results =
            database.findDossiersByContainmentDifficulty(
                Archive::ContainmentDifficulty::EXTREME
            );

        test_passed = difficulty_update
            && difficulty_results.size() == 1
            && difficulty_results[0]->id == "AX003";

        recordArchiveTestResult(
            test_passed,
            "Containment Difficulty Filter",
            tests_passed,
            tests_failed
        );


        // --------------------------------------------------
        // STABILITY FILTER
        // --------------------------------------------------

        classification_dossier.stability =
            Archive::StabilityRating::VOLATILE;

        bool stability_update =
            database.updateDossier(classification_dossier);

        std::vector<const Archive::AnomalyDossier*> stability_results =
            database.findDossiersByStability(
                Archive::StabilityRating::VOLATILE
            );

        test_passed = stability_update
            && stability_results.size() == 1
            && stability_results[0]->id == "AX003";

        recordArchiveTestResult(
            test_passed,
            "Stability Filter",
            tests_passed,
            tests_failed
        );
    }

    
    // ============================================================
    //                  DATABASE SORTING TESTS
    // ============================================================

    void testDatabaseSorting(ArchiveTestContext& context)
    {
        Archive::AnomalyDatabase& database = context.database;

        int& tests_passed = context.tests_passed;
        int& tests_failed = context.tests_failed;

        bool test_passed = false;

        // --------------------------------------------------
        // DOSSIER SORTING
        // --------------------------------------------------

        Archive::AnomalyDossier sorting_dossier;

        sorting_dossier.id = "AX004";
        sorting_dossier.designation = "Abyssal Observer";

        bool sorting_insertion = database.addDossier(sorting_dossier);

        database.sortDossiersByDesignation();

        const std::vector<Archive::AnomalyDossier>& sorted_dossiers =
            database.getAllDossiers();

        bool designation_order_correct = true;

        for (std::size_t i = 1; i < sorted_dossiers.size(); ++i)
        {
            if (sorted_dossiers[i - 1].designation
                > sorted_dossiers[i].designation)
            {
                designation_order_correct = false;
                break;
            }
        }

        test_passed = sorting_insertion
            && designation_order_correct;

        recordArchiveTestResult(
            test_passed,
            "Sort By Designation",
            tests_passed,
            tests_failed
        );


        // --------------------------------------------------
        // SORT DOSSIERS BY ID
        // --------------------------------------------------

        database.sortDossiersById();

        const std::vector<Archive::AnomalyDossier>& id_sorted_dossiers =
            database.getAllDossiers();

        bool id_order_correct = true;

        for (std::size_t i = 1; i < id_sorted_dossiers.size(); ++i)
        {
            if (id_sorted_dossiers[i - 1].id
                > id_sorted_dossiers[i].id)
            {
                id_order_correct = false;
                break;
            }
        }

        recordArchiveTestResult(
            id_order_correct,
            "Dossier Sorting By ID",
            tests_passed,
            tests_failed
        );
    }


    // ============================================================
    //              DATABASE REVISION TRACKING TESTS
    // ============================================================

    void testDatabaseRevisionTracking(ArchiveTestContext& context)
    {
        int& tests_passed = context.tests_passed;
        int& tests_failed = context.tests_failed;

        bool test_passed = false;

        // --------------------------------------------------
        // DATABASE REVISION TRACKING
        // --------------------------------------------------

        Archive::AnomalyDatabase revision_database;

        int initial_revision =
            revision_database.getDatabaseRevision();

        Archive::AnomalyDossier revision_dossier;

        revision_dossier.id = "AX005";
        revision_dossier.designation = "Revision Test";

        bool revision_insertion =
            revision_database.addDossier(revision_dossier);

        test_passed = revision_insertion
            && revision_database.getDatabaseRevision()
            == initial_revision + 1;

        recordArchiveTestResult(
            test_passed,
            "Database Revision Tracking",
            tests_passed,
            tests_failed
        );


        // --------------------------------------------------
        // UNCHANGED SORT REVISION
        // --------------------------------------------------

        int revision_before_sort =
            revision_database.getDatabaseRevision();

        revision_database.sortDossiersByDesignation();

        test_passed = revision_database.getDatabaseRevision()
            == revision_before_sort;

        recordArchiveTestResult(
            test_passed,
            "Unchanged Sort Revision",
            tests_passed,
            tests_failed
        );
    }


    // ============================================================
    //                CLASSIFICATION COUNT TESTS
    // ============================================================

    void testClassificationCounts(ArchiveTestContext& context)
    {
        Archive::AnomalyDatabase& database = context.database;

        int& tests_passed = context.tests_passed;
        int& tests_failed = context.tests_failed;

        // THREAT LEVEL COUNT

        bool threat_count_correct =
            database.getDossierCountByThreatLevel(
                Archive::ThreatLevel::HIGH
            ) == 1;

        recordArchiveTestResult(
            threat_count_correct,
            "Threat Level Count",
            tests_passed,
            tests_failed
        );


        // CONTAINMENT DIFFICULTY COUNT

        bool difficulty_count_correct =
            database.getDossierCountByContainmentDifficulty(
                Archive::ContainmentDifficulty::EXTREME
            ) == 1;

        recordArchiveTestResult(
            difficulty_count_correct,
            "Containment Difficulty Count",
            tests_passed,
            tests_failed
        );


        // STABILITY RATING COUNT

        bool stability_count_correct =
            database.getDossierCountByStability(
                Archive::StabilityRating::VOLATILE
            ) == 1;

        recordArchiveTestResult(
            stability_count_correct,
            "Stability Rating Count",
            tests_passed,
            tests_failed
        );
    }


    // ============================================================
    //                DATABASE CLEAR AND RESET TESTS
    // ============================================================

    void testDatabaseClearAndReset(ArchiveTestContext& context)
    {
        int& tests_passed = context.tests_passed;
        int& tests_failed = context.tests_failed;

        // --------------------------------------------------
        // CLEAR DATABASE
        // --------------------------------------------------

        Archive::AnomalyDatabase clear_test_database;

        Archive::AnomalyDossier clear_test_dossier;
        clear_test_dossier.id = "AX010";
        clear_test_dossier.designation = "Clear Test";

        clear_test_database.addDossier(clear_test_dossier);

        clear_test_database.clearDatabase();

        recordArchiveTestResult(
            clear_test_database.isEmpty()
            && clear_test_database.getDossierCount() == 0,
            "Database Clear",
            tests_passed,
            tests_failed
        );


        // --------------------------------------------------
        // RESET DATABASE
        // --------------------------------------------------

        Archive::AnomalyDatabase reset_test_database;

        Archive::AnomalyDossier reset_test_dossier;
        reset_test_dossier.id = "AX011";
        reset_test_dossier.designation = "Reset Test";

        reset_test_database.addDossier(reset_test_dossier);
        reset_test_database.resetDatabase();

        recordArchiveTestResult(
            reset_test_database.isEmpty()
            && reset_test_database.getDossierCount() == 0,
            "Database Reset",
            tests_passed,
            tests_failed
        );
    }


    // ============================================================
    //                  DOSSIER DISPLAY TEST
    // ============================================================

    void testAnomalyDossierDisplay(ArchiveTestContext& context)
    {
        int& tests_passed = context.tests_passed;
        int& tests_failed = context.tests_failed;

        Archive::AnomalyDossier display_test_dossier;

        display_test_dossier.id = "AX001";
        display_test_dossier.designation = "Whispering Archive";
        display_test_dossier.aliases.push_back("The Living Archive");

        display_test_dossier.threatLevel = Archive::ThreatLevel::MODERATE;
        display_test_dossier.containmentDifficulty =
            Archive::ContainmentDifficulty::HIGH;
        display_test_dossier.stability =
            Archive::StabilityRating::MOSTLY_STABLE;

        display_test_dossier.physicalDescription =
            "A collection of documents housed in an anomalous archive.";

        display_test_dossier.behavior =
            "The shelves whisper to personnel who remain nearby.";

        display_test_dossier.researchFindings.push_back(
            "Documents sometimes contain information about future events."
        );

        display_test_dossier.containmentLocation = "Records Room 4";

        display_test_dossier.containmentProcedure =
            "Access is restricted to authorized archive personnel.";

        
        std::cout << "\n======================= " << Helper::TANGERINE << "DOSSIER DISPLAY TEST" << Helper::RESET << " ======\n";

        Archive::displayDossier(display_test_dossier);

        recordArchiveTestResult(
            display_test_dossier.id == "AX001"
            && display_test_dossier.designation == "Whispering Archive",
            "Anomaly Dossier Display",
            tests_passed,
            tests_failed
        );
    }


    // ============================================================
    //                  ANOMALY DATABASE TESTS
    // ============================================================

    void testAnomalyDatabase(int& tests_passed, int& tests_failed)
    {
       
        std::cout << "\n===================== " << Helper::TANGERINE << "ANOMALY DATABASE TESTS" << Helper::RESET << " ======\n";

        ArchiveTestContext context{
            Archive::AnomalyDatabase{},
            tests_passed,
            tests_failed
        };

        Archive::AnomalyDatabase& database = context.database;

        bool test_passed = false;

        testDatabaseInsertion(context);
        testDatabaseUpdatesAndRetrieval(context);
        testDatabaseSearchAndFilters(context);
        testDatabaseSorting(context);
        testDatabaseRevisionTracking(context);
        testClassificationCounts(context);
        testDatabaseClearAndReset(context);
        testAnomalyDossierDisplay(context);
    }


}
