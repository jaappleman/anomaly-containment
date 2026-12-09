
// ======================== Includes ==========================

// Project dependencies.
#include "Testing.h"
#include "TestingUtilities.h"
#include "Mission.h"
#include "Facility.h"
#include "Anomaly.h"
#include "AnomalyDatabase.h"
#include "Staff.h"
#include "Researcher.h"
#include "Technician.h"
#include "ContainmentSpecialist.h"
#include "SecurityOfficer.h"
#include "MedicalOfficer.h"
#include "MissionSpecialist.h"
#include "MissionDatabase.h"
#include "Game.h"
#include "Helper.h"
#include "StaffSkillGenerator.h"
#include "AnomalyDiscovery.h"
#include "DiscoveryTypes.h"

// Standard library dependencies.
#include <iostream>
#include <memory>
#include <sstream>
#include <streambuf>
#include <string>
#include <utility>
#include <type_traits>
#include <vector>
#include <unordered_set>

namespace Testing
{
	// ============================================================
	//                  CORE FACILITY SYSTEM TESTS
	// ============================================================

	void testAnomalyMaintenance(TestResults& results)
	{
		// Display the standardized test suite heading.
		TestingUtilities::displayTestSuiteHeader(
			"ANOMALY MAINTENANCE TESTS"
		);

		bool test_passed = false;


		// --------------------------------------------------
		// SUCCESSFUL MAINTENANCE
		// Verify that maintenance deducts the correct resources
		// and increases the selected anomaly's stability.
		// --------------------------------------------------

		Facility facility;

		Anomaly* anomaly = facility.findAnomalyById(2);

		int credits_before = facility.getCredits();
		int power_before = facility.getPower();

		int stability_before = anomaly != nullptr
			? anomaly->getStability()
			: -1;

		bool maintenance_success =
			facility.performAnomalyMaintenance(2, 25);

		test_passed = maintenance_success
			&& anomaly != nullptr
			&& facility.getCredits() == credits_before - 50
			&& facility.getPower() == power_before - 10
			&& anomaly->getStability() == stability_before + 25;

		TestingUtilities::recordTestResult(
			test_passed,
			"Successful Maintenance",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Maintenance Successful",
			maintenance_success
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Credits",
			credits_before,
			facility.getCredits()
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Power",
			power_before,
			facility.getPower()
		);

		if (anomaly != nullptr)
		{
			TestingUtilities::displayTransitionDiagnostic(
				"Anomaly Stability",
				stability_before,
				anomaly->getStability()
			);
		}

		std::cout << '\n';


		// --------------------------------------------------
		// INSUFFICIENT CREDITS
		// Verify that maintenance fails when the Facility
		// cannot afford it, without changing any resources
		// or anomaly stability.
		// --------------------------------------------------

		Facility poor_facility;

		// Reduce available credits below the maintenance cost.
		poor_facility.adjustCredits(-1470);

		Anomaly* poor_anomaly = poor_facility.findAnomalyById(2);

		int poor_credits_before = poor_facility.getCredits();
		int poor_power_before = poor_facility.getPower();

		int poor_stability_before = poor_anomaly != nullptr
			? poor_anomaly->getStability()
			: -1;

		bool poor_maintenance_success =
			poor_facility.performAnomalyMaintenance(2, 25);

		test_passed = !poor_maintenance_success
			&& poor_anomaly != nullptr
			&& poor_facility.getCredits() == poor_credits_before
			&& poor_facility.getPower() == poor_power_before
			&& poor_anomaly->getStability() == poor_stability_before;

		TestingUtilities::recordTestResult(
			test_passed,
			"Insufficient Credits",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Maintenance Successful",
			poor_maintenance_success
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Credits",
			poor_credits_before,
			poor_facility.getCredits()
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Power",
			poor_power_before,
			poor_facility.getPower()
		);

		if (poor_anomaly != nullptr)
		{
			TestingUtilities::displayTransitionDiagnostic(
				"Anomaly Stability",
				poor_stability_before,
				poor_anomaly->getStability()
			);
		}

		std::cout << '\n';


		// --------------------------------------------------
		// INSUFFICIENT POWER
		// Verify that maintenance fails when the Facility
		// lacks sufficient power, preserving all values.
		// --------------------------------------------------

		Facility low_power_facility;

		// Reduce available power below the maintenance cost.
		low_power_facility.adjustPower(-95);

		Anomaly* low_power_anomaly =
			low_power_facility.findAnomalyById(2);

		int low_power_credits_before =
			low_power_facility.getCredits();

		int low_power_before =
			low_power_facility.getPower();

		int low_power_stability_before = low_power_anomaly != nullptr
			? low_power_anomaly->getStability()
			: -1;

		bool low_power_maintenance_success =
			low_power_facility.performAnomalyMaintenance(2, 25);

		test_passed = !low_power_maintenance_success
			&& low_power_anomaly != nullptr
			&& low_power_facility.getCredits() == low_power_credits_before
			&& low_power_facility.getPower() == low_power_before
			&& low_power_anomaly->getStability() == low_power_stability_before;

		TestingUtilities::recordTestResult(
			test_passed,
			"Insufficient Power",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Maintenance Successful",
			low_power_maintenance_success
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Credits",
			low_power_credits_before,
			low_power_facility.getCredits()
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Power",
			low_power_before,
			low_power_facility.getPower()
		);

		if (low_power_anomaly != nullptr)
		{
			TestingUtilities::displayTransitionDiagnostic(
				"Anomaly Stability",
				low_power_stability_before,
				low_power_anomaly->getStability()
			);
		}

		std::cout << '\n';


		// --------------------------------------------------
		// INVALID ANOMALY ID
		// Verify that maintenance fails when the requested
		// anomaly does not exist, preserving all values.
		// --------------------------------------------------

		Facility invalid_facility;

		// Retrieve a valid anomaly to verify that it remains unchanged.
		Anomaly* invalid_anomaly =
			invalid_facility.findAnomalyById(2);

		int invalid_credits_before = invalid_facility.getCredits();
		int invalid_power_before = invalid_facility.getPower();

		int invalid_stability_before = invalid_anomaly != nullptr
			? invalid_anomaly->getStability()
			: -1;

		// Attempt maintenance using a nonexistent anomaly ID.
		bool invalid_maintenance_success =
			invalid_facility.performAnomalyMaintenance(99, 25);

		test_passed = !invalid_maintenance_success
			&& invalid_anomaly != nullptr
			&& invalid_facility.getCredits() == invalid_credits_before
			&& invalid_facility.getPower() == invalid_power_before
			&& invalid_anomaly->getStability() == invalid_stability_before;

		TestingUtilities::recordTestResult(
			test_passed,
			"Invalid Anomaly ID",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Maintenance Successful",
			invalid_maintenance_success
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Credits",
			invalid_credits_before,
			invalid_facility.getCredits()
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Power",
			invalid_power_before,
			invalid_facility.getPower()
		);

		if (invalid_anomaly != nullptr)
		{
			TestingUtilities::displayTransitionDiagnostic(
				"Anomaly Stability",
				invalid_stability_before,
				invalid_anomaly->getStability()
			);
		}

		std::cout << '\n';


		// --------------------------------------------------
		// STABILITY CAP
		// Verify that maintenance cannot increase anomaly
		// stability beyond 100, while still charging resources.
		// --------------------------------------------------

		Facility cap_facility;

		Anomaly* cap_anomaly = cap_facility.findAnomalyById(2);

		// Set anomaly stability to 85 before maintenance.
		if (cap_anomaly != nullptr)
		{
			cap_anomaly->adjustStability(75);
		}

		int cap_credits_before = cap_facility.getCredits();
		int cap_power_before = cap_facility.getPower();

		int cap_stability_before = cap_anomaly != nullptr
			? cap_anomaly->getStability()
			: -1;

		// Perform maintenance, attempting to increase stability to 110.
		bool cap_maintenance_success =
			cap_facility.performAnomalyMaintenance(2, 25);

		test_passed = cap_maintenance_success
			&& cap_anomaly != nullptr
			&& cap_facility.getCredits() == cap_credits_before - 50
			&& cap_facility.getPower() == cap_power_before - 10
			&& cap_anomaly->getStability() == 100;

		TestingUtilities::recordTestResult(
			test_passed,
			"Stability Cap",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Maintenance Successful",
			cap_maintenance_success
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Credits",
			cap_credits_before,
			cap_facility.getCredits()
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Power",
			cap_power_before,
			cap_facility.getPower()
		);

		if (cap_anomaly != nullptr)
		{
			TestingUtilities::displayTransitionDiagnostic(
				"Anomaly Stability",
				cap_stability_before,
				cap_anomaly->getStability()
			);
		}

		std::cout << '\n';


		// --------------------------------------------------
		// STABILITY FLOOR
		// Verify that anomaly stability cannot fall below 0.
		// --------------------------------------------------

		Facility floor_facility;

		Anomaly* floor_anomaly = floor_facility.findAnomalyById(2);

		int floor_stability_before = floor_anomaly != nullptr
			? floor_anomaly->getStability()
			: -1;

		// Attempt to reduce stability below zero.
		if (floor_anomaly != nullptr)
		{
			floor_anomaly->adjustStability(-50);
		}

		test_passed = floor_anomaly != nullptr
			&& floor_anomaly->getStability() == 0;

		TestingUtilities::recordTestResult(
			test_passed,
			"Stability Floor",
			results
		);

		if (floor_anomaly != nullptr)
		{
			TestingUtilities::displayTransitionDiagnostic(
				"Anomaly Stability",
				floor_stability_before,
				floor_anomaly->getStability()
			);
		}
	}
    

	// ============================================================
	//                  ANOMALY REGISTRATION TESTS
	// ============================================================

	void testAnomalyRegistration(TestResults& results)
	{
		// Display the standardized test suite heading.
		TestingUtilities::displayTestSuiteHeader(
			"ANOMALY REGISTRATION TESTS"
		);

		bool test_passed = false;


		// --------------------------------------------------
		// SUCCESSFUL ANOMALY REGISTRATION
		// Verify that a new anomaly can be added to the Facility.
		// --------------------------------------------------

		Facility facility;

		Anomaly new_anomaly(
			8,
			"Asphodel",
			"A mysterious woman discovered inside the facility's "
			"oldest terminal, dealing cards from a unique 78-card "
			"ASCII deck. Her readings always come true within "
			"72 hours, and none have been favorable. She never "
			"speaks. The final card in every reading remains "
			"face-down, and researchers who have attempted to "
			"reveal it can no longer explain what they saw.",
			75
		);

		bool registration_success =
			facility.addAnomaly(new_anomaly);

		Anomaly* registered_anomaly =
			facility.findAnomalyById(8);

		test_passed = registration_success
			&& registered_anomaly != nullptr
			&& registered_anomaly->getAnomalyName() == "Asphodel"
			&& registered_anomaly->getStability() == 75;

		TestingUtilities::recordTestResult(
			test_passed,
			"Successful Anomaly Registration",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Registration Successful",
			registration_success
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Anomaly Found",
			registered_anomaly != nullptr
		);

		std::cout << '\n';


		// --------------------------------------------------
		// DUPLICATE ANOMALY ID
		// Verify that an existing anomaly ID cannot be added again.
		// --------------------------------------------------

		Anomaly duplicate_anomaly(
			8,
			"Duplicate Asphodel",
			"A mysterious woman discovered inside the facility's "
			"oldest terminal, dealing cards from a unique 78-card "
			"ASCII deck. Her readings always come true within "
			"72 hours, and none have been favorable. She never "
			"speaks. The final card in every reading remains "
			"face-down, and researchers who have attempted to "
			"reveal it can no longer explain what they saw.",
			50
		);

		bool duplicate_success =
			facility.addAnomaly(duplicate_anomaly);

		registered_anomaly = facility.findAnomalyById(8);

		test_passed = !duplicate_success
			&& registered_anomaly != nullptr
			&& registered_anomaly->getAnomalyName() == "Asphodel"
			&& registered_anomaly->getStability() == 75;

		TestingUtilities::recordTestResult(
			test_passed,
			"Duplicate Anomaly ID",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Duplicate Registration Successful",
			duplicate_success
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Original Anomaly Preserved",
			registered_anomaly != nullptr
			&& registered_anomaly->getAnomalyName() == "Asphodel"
			&& registered_anomaly->getStability() == 75
		);
	}

	// Test anomaly catalog initialization and retrieval.
	void testAnomalyCatalog(TestResults& results)
	{
		// Display the standardized test suite heading.
		TestingUtilities::displayTestSuiteHeader(
			"ANOMALY CATALOG TESTS"
		);

		// Construct the anomaly database.
		AnomalyDatabase database;

		// Populate the master anomaly catalog.
		database.initializeCatalog();

		// Verify catalog initialization and size.
		TestingUtilities::recordTestResult(
			database.getCatalogSize() == 101,
			"Catalog Initialization and Size",
			results
		);

		// Verify that AX001 exists.
		TestingUtilities::recordTestResult(
			database.containsAnomaly(1),
			"AX001 Exists in Catalog",
			results
		);

		// Verify that AX000 exists.
		TestingUtilities::recordTestResult(
			database.containsAnomaly(0),
			"AX000 Exists in Catalog",
			results
		);

		// Verify that AX040 exists.
		TestingUtilities::recordTestResult(
			database.containsAnomaly(40),
			"AX040 Exists in Catalog",
			results
		);

		// Retrieve and verify an anomaly description.
		const Anomaly* anomaly = database.getAnomalyById(1);

		TestingUtilities::recordTestResult(
			anomaly != nullptr &&
			!anomaly->getAnomalyDescription().empty(),
			"Anomaly Description Retrieval",
			results
		);

		// Verify that an invalid anomaly ID is rejected.
		TestingUtilities::recordTestResult(
			!database.containsAnomaly(999),
			"Invalid Anomaly ID Rejected",
			results
		);


		// ================= Master Catalog Integrity =================

		// Retrieve the complete master anomaly catalog.
		const std::vector<Anomaly>& catalog = database.getCatalog();

		// Track unique anomaly IDs.
		std::unordered_set<int> uniqueAnomalyIDs;

		// Track catalog integrity conditions.
		bool allIDsPresent = true;
		bool allIDsUnique = true;
		bool allNamesValid = true;
		bool allDescriptionsValid = true;
		bool allStabilityValuesValid = true;

		// Verify that every expected anomaly ID exists.
		for (int anomalyID = 0; anomalyID <= 100; ++anomalyID)
		{
			const Anomaly* catalogAnomaly =
				database.getAnomalyById(anomalyID);

			if (catalogAnomaly == nullptr ||
				catalogAnomaly->getAnomalyId() != anomalyID)
			{
				allIDsPresent = false;
			}
		}

		// Examine every master anomaly definition.
		for (const Anomaly& catalogAnomaly : catalog)
		{
			// Detect duplicate anomaly IDs.
			if (!uniqueAnomalyIDs.insert(
				catalogAnomaly.getAnomalyId()).second)
			{
				allIDsUnique = false;
			}

			// Verify that the anomaly has a name.
			if (catalogAnomaly.getAnomalyName().empty())
			{
				allNamesValid = false;
			}

			// Verify that the anomaly has a description.
			if (catalogAnomaly.getAnomalyDescription().empty())
			{
				allDescriptionsValid = false;
			}

			// Verify the original master stability value.
			if (catalogAnomaly.getStability() != 100)
			{
				allStabilityValuesValid = false;
			}
		}

		// Verify complete anomaly ID coverage.
		TestingUtilities::recordTestResult(
			allIDsPresent,
			"Complete AX000-AX100 Catalog Coverage",
			results
		);

		// Verify that every anomaly ID is unique.
		TestingUtilities::recordTestResult(
			allIDsUnique && uniqueAnomalyIDs.size() == 101,
			"Unique Master Anomaly IDs",
			results
		);

		// Verify that every anomaly has a name.
		TestingUtilities::recordTestResult(
			allNamesValid,
			"All Master Anomaly Names Valid",
			results
		);

		// Verify that every anomaly has a description.
		TestingUtilities::recordTestResult(
			allDescriptionsValid,
			"All Master Anomaly Descriptions Valid",
			results
		);

		// Verify that every master anomaly has full stability.
		TestingUtilities::recordTestResult(
			allStabilityValuesValid,
			"All Master Anomaly Stability Values Valid",
			results
		);

		// Verify the lower catalog boundary.
		TestingUtilities::recordTestResult(
			database.containsAnomaly(0) &&
			!database.containsAnomaly(-1),
			"Master Catalog Lower ID Boundary",
			results
		);

		// Verify the upper catalog boundary.
		TestingUtilities::recordTestResult(
			database.containsAnomaly(100) &&
			!database.containsAnomaly(101),
			"Master Catalog Upper ID Boundary",
			results
		);


		// ================= Pointer Lifetime Protection ==============

		// Capture the original catalog size.
		const int originalCatalogSize = database.getCatalogSize();

		// Capture the original anomaly pointer.
		const Anomaly* originalAnomaly = database.getAnomalyById(1);

		// Capture the original anomaly definition.
		const std::string originalName =
			originalAnomaly != nullptr
			? originalAnomaly->getAnomalyName()
			: "";

		const std::string originalDescription =
			originalAnomaly != nullptr
			? originalAnomaly->getAnomalyDescription()
			: "";

		const int originalStability =
			originalAnomaly != nullptr
			? originalAnomaly->getStability()
			: -1;

		// Attempt to initialize the catalog again.
		database.initializeCatalog();

		// Retrieve the anomaly after repeated initialization.
		const Anomaly* currentAnomaly = database.getAnomalyById(1);

		// Verify that repeated initialization preserves catalog size.
		TestingUtilities::recordTestResult(
			database.getCatalogSize() == originalCatalogSize &&
			database.getCatalogSize() == 101,
			"Repeated Initialization Preserves Catalog Size",
			results
		);

		// Verify that the original anomaly address remains unchanged.
		TestingUtilities::recordTestResult(
			currentAnomaly != nullptr &&
			currentAnomaly == originalAnomaly,
			"Repeated Initialization Preserves Pointer Identity",
			results
		);

		// Verify that the original anomaly definition remains unchanged.
		TestingUtilities::recordTestResult(
			currentAnomaly != nullptr &&
			currentAnomaly->getAnomalyName() == originalName &&
			currentAnomaly->getAnomalyDescription() == originalDescription &&
			currentAnomaly->getStability() == originalStability,
			"Repeated Initialization Preserves Anomaly Definition",
			results
		);

		// ================= Independent Database Ownership ===========

		// Construct and initialize a separate database.
		AnomalyDatabase independentDatabase;
		independentDatabase.initializeCatalog();

		// Retrieve the corresponding anomaly from the second database.
		const Anomaly* independentAnomaly =
			independentDatabase.getAnomalyById(1);

		// Verify that each database owns independent anomaly objects.
		TestingUtilities::recordTestResult(
			currentAnomaly != nullptr &&
			independentAnomaly != nullptr &&
			currentAnomaly != independentAnomaly,
			"Independent Database Object Ownership",
			results
		);

		// ================= Copy and Move Protection =================

		// Verify that database copy construction is prohibited.
		TestingUtilities::recordTestResult(
			!std::is_copy_constructible<AnomalyDatabase>::value,
			"Database Copy Construction Prohibited",
			results
		);

		// Verify that database copy assignment is prohibited.
		TestingUtilities::recordTestResult(
			!std::is_copy_assignable<AnomalyDatabase>::value,
			"Database Copy Assignment Prohibited",
			results
		);

		// Verify that database move construction is prohibited.
		TestingUtilities::recordTestResult(
			!std::is_move_constructible<AnomalyDatabase>::value,
			"Database Move Construction Prohibited",
			results
		);

		// Verify that database move assignment is prohibited.
		TestingUtilities::recordTestResult(
			!std::is_move_assignable<AnomalyDatabase>::value,
			"Database Move Assignment Prohibited",
			results
		);

	}


	// Test centralized anomaly discovery operations.
	void testAnomalyDiscovery(TestResults& results)
	{
		// Display the standardized test suite heading.
		TestingUtilities::displayTestSuiteHeader(
			"ANOMALY DISCOVERY TESTS"
		);

		// Construct an independent master anomaly database.
		AnomalyDatabase database;

		// Initialize the master catalog and discovery pools.
		database.initializeCatalog();

		// Construct an independent test facility.
		Facility facility;

		// Construct the centralized discovery service.
		AnomalyDiscovery discovery(database, facility);

		// Verify initial discovery pool integrity.
		TestingUtilities::recordTestResult(
			database.validateDiscoveryPools(),
			"Initial Discovery Pool Integrity",
			results
		);


		// ================= Empty Pool Initialization ================

		// Verify that the standard discovery pool is initially empty.
		TestingUtilities::recordTestResult(
			database.getStandardDiscoveryPool().empty(),
			"Standard Discovery Pool Initially Empty",
			results
		);

		// Verify that the intelligence discovery pool is initially empty.
		TestingUtilities::recordTestResult(
			database.getIntelligenceDiscoveryPool().empty(),
			"Intelligence Discovery Pool Initially Empty",
			results
		);

		// Verify that the narrative discovery pool is initially empty.
		TestingUtilities::recordTestResult(
			database.getNarrativeDiscoveryPool().empty(),
			"Narrative Discovery Pool Initially Empty",
			results
		);

		// ================= Empty Pool Eligibility ===================

		// Verify that an empty standard pool produces no candidates.
		TestingUtilities::recordTestResult(
			discovery.getEligibleAnomalies(
				DiscoveryPool::Standard
			).empty(),
			"Empty Standard Pool Produces No Candidates",
			results
		);

		// Verify that an empty intelligence pool produces no candidates.
		TestingUtilities::recordTestResult(
			discovery.getEligibleAnomalies(
				DiscoveryPool::Intelligence
			).empty(),
			"Empty Intelligence Pool Produces No Candidates",
			results
		);

		// Verify that an empty narrative pool produces no candidates.
		TestingUtilities::recordTestResult(
			discovery.getEligibleAnomalies(
				DiscoveryPool::Narrative
			).empty(),
			"Empty Narrative Pool Produces No Candidates",
			results
		);

		// Verify that the special classification produces no candidates.
		TestingUtilities::recordTestResult(
			discovery.getEligibleAnomalies(
				DiscoveryPool::Special
			).empty(),
			"Special Classification Produces No Candidates",
			results
		);


		// ================= Controlled Pool Configuration ===========

		// Configure the temporary standard discovery pool.
		const bool standardAssignment1 =
			database.assignAnomalyToDiscoveryPool(
				3, DiscoveryPool::Standard
			);

		const bool standardAssignment2 =
			database.assignAnomalyToDiscoveryPool(
				14, DiscoveryPool::Standard
			);

		const bool standardAssignment3 =
			database.assignAnomalyToDiscoveryPool(
				27, DiscoveryPool::Standard
			);

		// Verify successful standard pool configuration.
		TestingUtilities::recordTestResult(
			standardAssignment1 &&
			standardAssignment2 &&
			standardAssignment3,
			"Standard Discovery Pool Configuration",
			results
		);

		// Configure the temporary intelligence discovery pool.
		const bool intelligenceAssignment1 =
			database.assignAnomalyToDiscoveryPool(
				4, DiscoveryPool::Intelligence
			);

		const bool intelligenceAssignment2 =
			database.assignAnomalyToDiscoveryPool(
				19, DiscoveryPool::Intelligence
			);

		const bool intelligenceAssignment3 =
			database.assignAnomalyToDiscoveryPool(
				35, DiscoveryPool::Intelligence
			);

		// Verify successful intelligence pool configuration.
		TestingUtilities::recordTestResult(
			intelligenceAssignment1 &&
			intelligenceAssignment2 &&
			intelligenceAssignment3,
			"Intelligence Discovery Pool Configuration",
			results
		);

		// Configure the temporary narrative discovery pool.
		const bool narrativeAssignment1 =
			database.assignAnomalyToDiscoveryPool(
				5, DiscoveryPool::Narrative
			);

		const bool narrativeAssignment2 =
			database.assignAnomalyToDiscoveryPool(
				23, DiscoveryPool::Narrative
			);

		const bool narrativeAssignment3 =
			database.assignAnomalyToDiscoveryPool(
				42, DiscoveryPool::Narrative
			);

		// Verify successful narrative pool configuration.
		TestingUtilities::recordTestResult(
			narrativeAssignment1 &&
			narrativeAssignment2 &&
			narrativeAssignment3,
			"Narrative Discovery Pool Configuration",
			results
		);

		// ================= Configured Pool Sizes ====================

		// Verify the configured standard pool size.
		TestingUtilities::recordTestResult(
			database.getStandardDiscoveryPool().size() == 3,
			"Configured Standard Pool Size",
			results
		);

		// Verify the configured intelligence pool size.
		TestingUtilities::recordTestResult(
			database.getIntelligenceDiscoveryPool().size() == 3,
			"Configured Intelligence Pool Size",
			results
		);

		// Verify the configured narrative pool size.
		TestingUtilities::recordTestResult(
			database.getNarrativeDiscoveryPool().size() == 3,
			"Configured Narrative Pool Size",
			results
		);

		// ================= Configured Pool Integrity ================

		// Verify the integrity of all populated discovery pools.
		TestingUtilities::recordTestResult(
			database.validateDiscoveryPools(),
			"Populated Discovery Pool Integrity",
			results
		);

		// Verify that pool configuration does not expand the catalog.
		TestingUtilities::recordTestResult(
			database.getCatalogSize() == 101,
			"Pool Configuration Preserves Catalog Size",
			results
		);


		// ================= Restricted Anomaly Validation ===========

		// Define the anomaly IDs excluded from ordinary discovery.
		const std::vector<int> restrictedAnomalyIDs =
		{
			0, 1, 2, 8
		};

		// Define all ordinary discovery pool classifications.
		const std::vector<DiscoveryPool> ordinaryDiscoveryPools =
		{
			DiscoveryPool::Standard,
			DiscoveryPool::Intelligence,
			DiscoveryPool::Narrative
		};

		// Verify restricted anomaly identification and assignment rejection.
		for (int anomalyID : restrictedAnomalyIDs)
		{
			// Construct the formatted anomaly identifier.
			const std::string formattedAnomalyID =
				"AX00" + std::to_string(anomalyID);

			// Verify that the anomaly is identified as restricted.
			TestingUtilities::recordTestResult(
				database.isRestrictedDiscoveryAnomaly(anomalyID),
				formattedAnomalyID + " Identified as Restricted",
				results
			);

			// Attempt assignment to every ordinary discovery pool.
			for (DiscoveryPool pool : ordinaryDiscoveryPools)
			{
				// Identify the requested pool for test reporting.
				std::string poolName;

				switch (pool)
				{
				case DiscoveryPool::Standard:
					poolName = "Standard";
					break;

				case DiscoveryPool::Intelligence:
					poolName = "Intelligence";
					break;

				case DiscoveryPool::Narrative:
					poolName = "Narrative";
					break;

				default:
					poolName = "Unknown";
					break;
				}

				// Verify that the prohibited assignment is rejected.
				TestingUtilities::recordTestResult(
					!database.assignAnomalyToDiscoveryPool(
						anomalyID, pool
					),
					formattedAnomalyID +
					" Rejected from " + poolName + " Pool",
					results
				);
			}
		}

		// ================= Restricted Assignment Integrity =========

		// Verify that rejected assignments did not modify pool sizes.
		TestingUtilities::recordTestResult(
			database.getStandardDiscoveryPool().size() == 3 &&
			database.getIntelligenceDiscoveryPool().size() == 3 &&
			database.getNarrativeDiscoveryPool().size() == 3,
			"Restricted Assignments Preserve Pool Sizes",
			results
		);

		// Verify that discovery pool integrity remains intact.
		TestingUtilities::recordTestResult(
			database.validateDiscoveryPools(),
			"Restricted Assignments Preserve Pool Integrity",
			results
		);


		// ================= Invalid Anomaly ID Validation ===========

		// Define nonexistent anomaly identifiers.
		const std::vector<int> invalidAnomalyIDs =
		{
			-1, 101, 999
		};

		// Verify that invalid IDs cannot enter ordinary discovery pools.
		for (int anomalyID : invalidAnomalyIDs)
		{
			// Verify that the identifier does not exist in the catalog.
			TestingUtilities::recordTestResult(
				!database.containsAnomaly(anomalyID),
				"Invalid Anomaly ID " +
				std::to_string(anomalyID) +
				" Absent from Catalog",
				results
			);

			// Attempt assignment to every ordinary discovery pool.
			for (DiscoveryPool pool : ordinaryDiscoveryPools)
			{
				// Identify the requested pool for test reporting.
				std::string poolName;

				switch (pool)
				{
				case DiscoveryPool::Standard:
					poolName = "Standard";
					break;

				case DiscoveryPool::Intelligence:
					poolName = "Intelligence";
					break;

				case DiscoveryPool::Narrative:
					poolName = "Narrative";
					break;

				default:
					poolName = "Unknown";
					break;
				}

				// Verify that the invalid assignment is rejected.
				TestingUtilities::recordTestResult(
					!database.assignAnomalyToDiscoveryPool(
						anomalyID, pool
					),
					"Invalid Anomaly ID " +
					std::to_string(anomalyID) +
					" Rejected from " + poolName + " Pool",
					results
				);
			}
		}

		// ================= Unsupported Pool Validation =============

		// Define a valid, currently unassigned test anomaly.
		const int unsupportedPoolTestAnomalyID = 6;

		// Define an invalid discovery pool enumeration value.
		const DiscoveryPool invalidDiscoveryPool =
			static_cast<DiscoveryPool>(999);

		// Verify that the test anomaly exists and is unrestricted.
		TestingUtilities::recordTestResult(
			database.containsAnomaly(
				unsupportedPoolTestAnomalyID
			) &&
			!database.isRestrictedDiscoveryAnomaly(
				unsupportedPoolTestAnomalyID
			) &&
			!database.isAnomalyAssignedToDiscoveryPool(
				unsupportedPoolTestAnomalyID
			),
			"Unsupported Pool Test Anomaly Valid and Unassigned",
			results
		);

		// Verify that the special classification rejects assignment.
		TestingUtilities::recordTestResult(
			!database.assignAnomalyToDiscoveryPool(
				unsupportedPoolTestAnomalyID,
				DiscoveryPool::Special
			),
			"Special Discovery Pool Assignment Rejected",
			results
		);

		// Verify that an invalid enumeration rejects assignment.
		TestingUtilities::recordTestResult(
			!database.assignAnomalyToDiscoveryPool(
				unsupportedPoolTestAnomalyID,
				invalidDiscoveryPool
			),
			"Invalid Discovery Pool Assignment Rejected",
			results
		);

		// Verify that an invalid pool produces no eligible candidates.
		TestingUtilities::recordTestResult(
			discovery.getEligibleAnomalies(
				invalidDiscoveryPool
			).empty(),
			"Invalid Discovery Pool Produces No Candidates",
			results
		);

		// Verify that the rejected anomaly remains unassigned.
		TestingUtilities::recordTestResult(
			!database.isAnomalyAssignedToDiscoveryPool(
				unsupportedPoolTestAnomalyID
			),
			"Unsupported Pool Assignments Leave Anomaly Unassigned",
			results
		);

		// ================= Invalid Assignment Integrity =============

		// Verify that rejected assignments preserve pool sizes.
		TestingUtilities::recordTestResult(
			database.getStandardDiscoveryPool().size() == 3 &&
			database.getIntelligenceDiscoveryPool().size() == 3 &&
			database.getNarrativeDiscoveryPool().size() == 3,
			"Invalid Assignments Preserve Pool Sizes",
			results
		);

		// Verify that discovery pool integrity remains intact.
		TestingUtilities::recordTestResult(
			database.validateDiscoveryPools(),
			"Invalid Assignments Preserve Pool Integrity",
			results
		);


		// ================= Duplicate Membership Validation ==========

		// Preserve the original discovery pool contents.
		const std::vector<const Anomaly*> originalStandardPool =
			database.getStandardDiscoveryPool();

		const std::vector<const Anomaly*> originalIntelligencePool =
			database.getIntelligenceDiscoveryPool();

		const std::vector<const Anomaly*> originalNarrativePool =
			database.getNarrativeDiscoveryPool();

		// Define representative anomalies already assigned to pools.
		const std::vector<int> assignedTestAnomalyIDs =
		{
			3, 4, 5
		};

		// Verify existing membership and reject duplicate assignments.
		for (int anomalyID : assignedTestAnomalyIDs)
		{
			// Construct the formatted anomaly identifier.
			const std::string formattedAnomalyID =
				"AX00" + std::to_string(anomalyID);

			// Verify that existing discovery membership is detected.
			TestingUtilities::recordTestResult(
				database.isAnomalyAssignedToDiscoveryPool(
					anomalyID
				),
				formattedAnomalyID +
				" Existing Discovery Membership Detected",
				results
			);

			// Attempt reassignment to every ordinary discovery pool.
			for (DiscoveryPool pool : ordinaryDiscoveryPools)
			{
				// Identify the requested pool for test reporting.
				std::string poolName;

				switch (pool)
				{
				case DiscoveryPool::Standard:
					poolName = "Standard";
					break;

				case DiscoveryPool::Intelligence:
					poolName = "Intelligence";
					break;

				case DiscoveryPool::Narrative:
					poolName = "Narrative";
					break;

				default:
					poolName = "Unknown";
					break;
				}

				// Verify that duplicate membership is rejected.
				TestingUtilities::recordTestResult(
					!database.assignAnomalyToDiscoveryPool(
						anomalyID, pool
					),
					formattedAnomalyID +
					" Duplicate Assignment Rejected from " +
					poolName + " Pool",
					results
				);
			}
		}

		// ================= Membership State Preservation ==========

		// Verify that standard pool membership remains unchanged.
		TestingUtilities::recordTestResult(
			database.getStandardDiscoveryPool() ==
			originalStandardPool,
			"Duplicate Rejection Preserves Standard Pool",
			results
		);

		// Verify that intelligence pool membership remains unchanged.
		TestingUtilities::recordTestResult(
			database.getIntelligenceDiscoveryPool() ==
			originalIntelligencePool,
			"Duplicate Rejection Preserves Intelligence Pool",
			results
		);

		// Verify that narrative pool membership remains unchanged.
		TestingUtilities::recordTestResult(
			database.getNarrativeDiscoveryPool() ==
			originalNarrativePool,
			"Duplicate Rejection Preserves Narrative Pool",
			results
		);

		// Verify that discovery pool integrity remains intact.
		TestingUtilities::recordTestResult(
			database.validateDiscoveryPools(),
			"Duplicate Rejection Preserves Pool Integrity",
			results
		);


		// ================= Initial Discovery Eligibility ============

		// Verify that all standard anomalies are initially eligible.
		TestingUtilities::recordTestResult(
			discovery.getEligibleAnomalies(
				DiscoveryPool::Standard
			) == originalStandardPool,
			"Initial Standard Discovery Eligibility",
			results
		);

		// Verify that all intelligence anomalies are initially eligible.
		TestingUtilities::recordTestResult(
			discovery.getEligibleAnomalies(
				DiscoveryPool::Intelligence
			) == originalIntelligencePool,
			"Initial Intelligence Discovery Eligibility",
			results
		);

		// Verify that all narrative anomalies are initially eligible.
		TestingUtilities::recordTestResult(
			discovery.getEligibleAnomalies(
				DiscoveryPool::Narrative
			) == originalNarrativePool,
			"Initial Narrative Discovery Eligibility",
			results
		);

		// ================= Simulated Anomaly Acquisition ===========

		// Define one anomaly from each discovery pool.
		const std::vector<int> acquiredTestAnomalyIDs =
		{
			3, 4, 5
		};

		// Simulate acquisition of each selected anomaly.
		for (int anomalyID : acquiredTestAnomalyIDs)
		{
			// Retrieve the original master anomaly definition.
			const Anomaly* masterAnomaly =
				database.getAnomalyById(anomalyID);

			// Register an independent copy with the test facility.
			const bool acquisitionSuccessful =
				masterAnomaly != nullptr &&
				facility.addAnomaly(*masterAnomaly);

			// Verify successful simulated acquisition.
			TestingUtilities::recordTestResult(
				acquisitionSuccessful,
				"AX00" + std::to_string(anomalyID) +
				" Simulated Acquisition",
				results
			);
		}

		// ================= Filtered Candidate Expectations ==========

		// Define the remaining eligible standard anomalies.
		const std::vector<const Anomaly*> expectedStandardCandidates =
		{
			database.getAnomalyById(14),
			database.getAnomalyById(27)
		};

		// Define the remaining eligible intelligence anomalies.
		const std::vector<const Anomaly*> expectedIntelligenceCandidates =
		{
			database.getAnomalyById(19),
			database.getAnomalyById(35)
		};

		// Define the remaining eligible narrative anomalies.
		const std::vector<const Anomaly*> expectedNarrativeCandidates =
		{
			database.getAnomalyById(23),
			database.getAnomalyById(42)
		};

		// Verify that collected standard anomalies are excluded.
		TestingUtilities::recordTestResult(
			discovery.getEligibleAnomalies(
				DiscoveryPool::Standard
			) == expectedStandardCandidates,
			"Collected Standard Anomaly Excluded",
			results
		);

		// Verify that collected intelligence anomalies are excluded.
		TestingUtilities::recordTestResult(
			discovery.getEligibleAnomalies(
				DiscoveryPool::Intelligence
			) == expectedIntelligenceCandidates,
			"Collected Intelligence Anomaly Excluded",
			results
		);

		// Verify that collected narrative anomalies are excluded.
		TestingUtilities::recordTestResult(
			discovery.getEligibleAnomalies(
				DiscoveryPool::Narrative
			) == expectedNarrativeCandidates,
			"Collected Narrative Anomaly Excluded",
			results
		);

		// ================= Exhausted Discovery Pool =================

		// Define the remaining standard discovery anomalies.
		const std::vector<int> remainingStandardAnomalyIDs =
		{
			14, 27
		};

		// Acquire all remaining standard discovery anomalies.
		for (int anomalyID : remainingStandardAnomalyIDs)
		{
			// Retrieve the master anomaly definition.
			const Anomaly* masterAnomaly =
				database.getAnomalyById(anomalyID);

			// Register an independent copy with the test facility.
			const bool acquisitionSuccessful =
				masterAnomaly != nullptr &&
				facility.addAnomaly(*masterAnomaly);

			// Verify successful simulated acquisition.
			TestingUtilities::recordTestResult(
				acquisitionSuccessful,
				"Anomaly ID " + std::to_string(anomalyID) +
				" Simulated Acquisition",
				results
			);
		}

		// Verify that the fully collected standard pool is exhausted.
		TestingUtilities::recordTestResult(
			discovery.getEligibleAnomalies(
				DiscoveryPool::Standard
			).empty(),
			"Fully Collected Standard Pool Produces No Candidates",
			results
		);

		// ================= Independent Pool Eligibility =============

		// Verify that standard pool exhaustion does not affect intelligence.
		TestingUtilities::recordTestResult(
			discovery.getEligibleAnomalies(
				DiscoveryPool::Intelligence
			) == expectedIntelligenceCandidates,
			"Standard Pool Exhaustion Preserves Intelligence Eligibility",
			results
		);

		// Verify that standard pool exhaustion does not affect narrative.
		TestingUtilities::recordTestResult(
			discovery.getEligibleAnomalies(
				DiscoveryPool::Narrative
			) == expectedNarrativeCandidates,
			"Standard Pool Exhaustion Preserves Narrative Eligibility",
			results
		);

		// Verify the final number of collected facility anomalies.
		TestingUtilities::recordTestResult(
			facility.getAnomalies().size() == 7,
			"Simulated Acquisition Preserves Expected Facility Count",
			results
		);


		// ================= Permanent Pool Preservation =============

		// Verify that acquisition preserves the permanent standard pool.
		TestingUtilities::recordTestResult(
			database.getStandardDiscoveryPool() ==
			originalStandardPool,
			"Acquisition Preserves Permanent Standard Pool",
			results
		);

		// Verify that acquisition preserves the permanent intelligence pool.
		TestingUtilities::recordTestResult(
			database.getIntelligenceDiscoveryPool() ==
			originalIntelligencePool,
			"Acquisition Preserves Permanent Intelligence Pool",
			results
		);

		// Verify that acquisition preserves the permanent narrative pool.
		TestingUtilities::recordTestResult(
			database.getNarrativeDiscoveryPool() ==
			originalNarrativePool,
			"Acquisition Preserves Permanent Narrative Pool",
			results
		);

		// ================= Master Catalog Pointer Identity ==========

		// Verify that every permanent pool pointer references
		// its corresponding original master catalog object.
		for (DiscoveryPool pool : ordinaryDiscoveryPools)
		{
			const std::vector<const Anomaly*>* permanentPool = nullptr;

			std::string poolName;

			switch (pool)
			{
			case DiscoveryPool::Standard:
				permanentPool =
					&database.getStandardDiscoveryPool();
				poolName = "Standard";
				break;

			case DiscoveryPool::Intelligence:
				permanentPool =
					&database.getIntelligenceDiscoveryPool();
				poolName = "Intelligence";
				break;

			case DiscoveryPool::Narrative:
				permanentPool =
					&database.getNarrativeDiscoveryPool();
				poolName = "Narrative";
				break;

			default:
				break;
			}

			// Verify that the requested permanent pool exists.
			bool pointerIdentityPreserved =
				permanentPool != nullptr;

			// Examine every pointer in the permanent pool.
			if (permanentPool != nullptr)
			{
				for (const Anomaly* anomaly : *permanentPool)
				{
					if (anomaly == nullptr ||
						database.getAnomalyById(
							anomaly->getAnomalyId()
						) != anomaly)
					{
						pointerIdentityPreserved = false;
						break;
					}
				}
			}

			TestingUtilities::recordTestResult(
				pointerIdentityPreserved,
				poolName + " Pool Preserves Master Pointer Identity",
				results
			);
		}

		// ================= Independent Anomaly Ownership ===========

		// Retrieve the original AX003 master anomaly.
		const Anomaly* masterTestAnomaly =
			database.getAnomalyById(3);

		// Retrieve the independently collected AX003 anomaly.
		Anomaly* collectedTestAnomaly =
			facility.findAnomalyById(3);

		// Verify that both anomaly objects exist.
		TestingUtilities::recordTestResult(
			masterTestAnomaly != nullptr &&
			collectedTestAnomaly != nullptr,
			"Master and Collected Anomaly Objects Exist",
			results
		);

		// Verify that the facility owns an independent object.
		TestingUtilities::recordTestResult(
			masterTestAnomaly != nullptr &&
			collectedTestAnomaly != nullptr &&
			masterTestAnomaly != collectedTestAnomaly,
			"Facility Owns Independent Anomaly Copy",
			results
		);

		// Verify that the collected anomaly preserves its identity.
		TestingUtilities::recordTestResult(
			masterTestAnomaly != nullptr &&
			collectedTestAnomaly != nullptr &&
			masterTestAnomaly->getAnomalyId() ==
			collectedTestAnomaly->getAnomalyId() &&
			masterTestAnomaly->getAnomalyName() ==
			collectedTestAnomaly->getAnomalyName() &&
			masterTestAnomaly->getAnomalyDescription() ==
			collectedTestAnomaly->getAnomalyDescription(),
			"Collected Anomaly Preserves Master Definition",
			results
		);

		// ================= Independent Stability Modification =======

		// Verify the original master stability.
		TestingUtilities::recordTestResult(
			masterTestAnomaly != nullptr &&
			masterTestAnomaly->getStability() == 100,
			"Master Anomaly Initial Stability Preserved",
			results
		);

		// Modify only the independently collected anomaly.
		if (collectedTestAnomaly != nullptr)
		{
			collectedTestAnomaly->adjustStability(-35);
		}

		// Verify that the facility anomaly was modified.
		TestingUtilities::recordTestResult(
			collectedTestAnomaly != nullptr &&
			collectedTestAnomaly->getStability() == 65,
			"Collected Anomaly Stability Independently Modified",
			results
		);

		// Verify that the original master anomaly remains unchanged.
		TestingUtilities::recordTestResult(
			masterTestAnomaly != nullptr &&
			masterTestAnomaly->getStability() == 100,
			"Facility Modification Preserves Master Stability",
			results
		);

		// Verify that modifying stability does not restore eligibility.
		TestingUtilities::recordTestResult(
			discovery.getEligibleAnomalies(
				DiscoveryPool::Standard
			).empty(),
			"Stability Modification Does Not Restore Eligibility",
			results
		);

		// ================= Final Catalog Integrity ==================

		// Verify that acquisition preserves the master catalog size.
		TestingUtilities::recordTestResult(
			database.getCatalogSize() == 101,
			"Acquisition Preserves Master Catalog Size",
			results
		);

		// Verify final permanent discovery pool integrity.
		TestingUtilities::recordTestResult(
			database.validateDiscoveryPools(),
			"Final Discovery Pool Integrity",
			results
		);


	}

	// ============================================================
	//              ANOMALY STABILITY DECAY TESTS
	// ============================================================

	// Test daily anomaly stability decay across all status levels.
	void testAnomalyStabilityDecay(TestResults& results)
	{
		// Display the standardized test suite heading.
		TestingUtilities::displayTestSuiteHeader(
			"ANOMALY STABILITY DECAY TESTS"
		);

		bool test_passed = false;

		// --------------------------------------------------
		// STABLE ANOMALY DECAY
		// Verify stable anomalies lose 1 stability point.
		// --------------------------------------------------

		Anomaly stable_anomaly(101, "Stable Test", "Test anomaly", 85);

		stable_anomaly.applyDailyStabilityDecay();

		test_passed = stable_anomaly.getStability() == 84;

		TestingUtilities::recordTestResult(
			test_passed,
			"Stable Anomaly Decay",
			results
		);

		// --------------------------------------------------
		// UNSTABLE ANOMALY DECAY
		// Verify unstable anomalies lose 3 stability points.
		// --------------------------------------------------

		Anomaly unstable_anomaly(102, "Unstable Test", "Test anomaly", 50);

		unstable_anomaly.applyDailyStabilityDecay();

		test_passed = unstable_anomaly.getStability() == 47;

		TestingUtilities::recordTestResult(
			test_passed,
			"Unstable Anomaly Decay",
			results
		);

		// --------------------------------------------------
		// CRITICAL ANOMALY DECAY
		// Verify critical anomalies lose 5 stability points.
		// --------------------------------------------------

		Anomaly critical_anomaly(103, "Critical Test", "Test anomaly", 20);

		critical_anomaly.applyDailyStabilityDecay();

		test_passed = critical_anomaly.getStability() == 15;

		TestingUtilities::recordTestResult(
			test_passed,
			"Critical Anomaly Decay",
			results
		);

		// --------------------------------------------------
		// STATUS TRANSITION
		// Verify stability of 31 enters Critical after decay.
		// --------------------------------------------------

		Anomaly transition_anomaly(104, "Transition Test", "Test anomaly", 31);

		transition_anomaly.applyDailyStabilityDecay();

		test_passed = transition_anomaly.getStability() == 28
			&& transition_anomaly.getStatus() == "Critical";

		TestingUtilities::recordTestResult(
			test_passed,
			"Unstable to Critical Transition",
			results
		);

		// --------------------------------------------------
		// STABILITY FLOOR
		// Verify stability cannot drop below zero.
		// --------------------------------------------------

		Anomaly floor_anomaly(105, "Floor Test", "Test anomaly", 1);

		floor_anomaly.applyDailyStabilityDecay();

		test_passed = floor_anomaly.getStability() == 0;

		TestingUtilities::recordTestResult(
			test_passed,
			"Stability Floor",
			results
		);

		// --------------------------------------------------
		// ZERO STABILITY
		// Verify anomalies at zero remain at zero.
		// --------------------------------------------------

		Anomaly zero_anomaly(106, "Zero Test", "Test anomaly", 0);

		zero_anomaly.applyDailyStabilityDecay();

		test_passed = zero_anomaly.getStability() == 0;

		TestingUtilities::recordTestResult(
			test_passed,
			"Zero Stability Preservation",
			results
		);

		// --------------------------------------------------
		// DAILY ANOMALY STABILITY REPORT
		// Verify daily decay records capture before-and-after
		// stability values and updated anomaly status.
		// --------------------------------------------------

		Facility report_facility;

		// Advance the facility without displaying gameplay output.
		{
			TestingUtilities::ScopedOutputCapture capture;

			report_facility.advanceDay();
		}

		const auto& daily_report =
			report_facility.getDailyAnomalyStability();

		test_passed = daily_report.size() == 2;

		if (test_passed)
		{
			test_passed =
				daily_report[0].previousStability == 45
				&& daily_report[0].stabilityLost == 3
				&& daily_report[0].currentStability == 42
				&& daily_report[0].currentStatus == "Unstable"

				&& daily_report[1].previousStability == 10
				&& daily_report[1].stabilityLost == 5
				&& daily_report[1].currentStability == 5
				&& daily_report[1].currentStatus == "Critical";
		}

		TestingUtilities::recordTestResult(
			test_passed,
			"Daily Anomaly Stability Report",
			results
		);
	}


	// ============================================================
	//                     RESEARCH SYSTEM TESTS
	// ============================================================

	void testResearchSystem(TestResults& results)
	{
		// Display the standardized test suite heading.
		TestingUtilities::displayTestSuiteHeader(
			"RESEARCH SYSTEM TESTS"
		);

		// Create a Facility to test the shared research point pool.
		Facility research_facility;

		bool test_passed = false;

		// Tracks the research balance before each operation.
		int research_before = 0;


		// --------------------------------------------------
		// INITIAL RESEARCH BALANCE
		// Verify that a newly created Facility starts with
		// zero research points.
		// --------------------------------------------------

		test_passed = research_facility.getResearchPoints() == 0;

		TestingUtilities::recordTestResult(
			test_passed,
			"Initial Research Balance",
			results
		);

		TestingUtilities::displayNumericDiagnostic(
			"Initial Research Points",
			research_facility.getResearchPoints()
		);

		std::cout << '\n';


		// --------------------------------------------------
		// ADD RESEARCH POINTS
		// Verify that valid research contributions increase
		// the balance.
		// --------------------------------------------------

		research_before = research_facility.getResearchPoints();

		research_facility.addResearchPoints(50);

		test_passed = research_facility.getResearchPoints() == 50;

		TestingUtilities::recordTestResult(
			test_passed,
			"Add Research Points",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Research Points",
			research_before,
			research_facility.getResearchPoints()
		);

		std::cout << '\n';


		// --------------------------------------------------
		// INVALID RESEARCH CONTRIBUTIONS
		// Verify that zero and negative contributions are
		// rejected without changing the existing balance.
		// --------------------------------------------------

		research_before = research_facility.getResearchPoints();

		research_facility.addResearchPoints(0);
		research_facility.addResearchPoints(-20);

		test_passed = research_facility.getResearchPoints() == 50;

		TestingUtilities::recordTestResult(
			test_passed,
			"Invalid Research Contributions",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Research Points",
			research_before,
			research_facility.getResearchPoints()
		);

		std::cout << '\n';


		// --------------------------------------------------
		// SPEND RESEARCH POINTS
		// Verify that a valid purchase deducts the correct
		// amount.
		// --------------------------------------------------

		research_before = research_facility.getResearchPoints();

		test_passed = research_facility.spendResearchPoints(20)
			&& research_facility.getResearchPoints() == 30;

		TestingUtilities::recordTestResult(
			test_passed,
			"Spend Research Points",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Research Points",
			research_before,
			research_facility.getResearchPoints()
		);

		std::cout << '\n';


		// --------------------------------------------------
		// INSUFFICIENT RESEARCH POINTS
		// Verify that spending more than the available balance
		// fails without changing the existing balance.
		// --------------------------------------------------

		research_before = research_facility.getResearchPoints();

		test_passed = !research_facility.spendResearchPoints(40)
			&& research_facility.getResearchPoints() == 30;

		TestingUtilities::recordTestResult(
			test_passed,
			"Insufficient Research Points",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Research Points",
			research_before,
			research_facility.getResearchPoints()
		);

		std::cout << '\n';


		// --------------------------------------------------
		// INVALID RESEARCH SPENDING
		// Verify that zero and negative spending amounts
		// are rejected.
		// --------------------------------------------------

		research_before = research_facility.getResearchPoints();

		research_facility.spendResearchPoints(0);
		research_facility.spendResearchPoints(-10);

		test_passed = research_facility.getResearchPoints() == 30;

		TestingUtilities::recordTestResult(
			test_passed,
			"Invalid Research Spending",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Research Points",
			research_before,
			research_facility.getResearchPoints()
		);
	}


	// ============================================================
	//                       STAFF ROSTER TESTS
	// ============================================================

	void testStaffRoster(TestResults& results)
	{
		// Display the standardized test suite heading.
		TestingUtilities::displayTestSuiteHeader(
			"STAFF ROSTER TESTS"
		);


		// --------------------------------------------------
		// SUCCESSFUL HIRING
		// Verify that hiring adds a staff member to the roster
		// and deducts the correct hiring cost.
		// --------------------------------------------------

		Facility facility;

		int credits_before = facility.getCredits();

		// Create a Researcher and capture the automatically generated ID.
		auto researcher = std::make_unique<Researcher>(
			"Dr. Helena Voss", 200, 7, true
		);

		int researcher_id = researcher->getStaffId();

		// Transfer ownership to the Facility.
		bool hiring_success = facility.hireStaff(
			std::move(researcher)
		);

		// Verify that hiring succeeded and the correct credits were deducted.
		bool test_passed = hiring_success
			&& facility.getCredits() == credits_before - 200
			&& facility.findStaffById(researcher_id) != nullptr;

		TestingUtilities::recordTestResult(
			test_passed,
			"Successful Staff Hiring",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Credits",
			credits_before,
			facility.getCredits()
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Staff Found",
			facility.findStaffById(researcher_id) != nullptr
		);

		std::cout << '\n';

		std::cout << "Credits Before: " << credits_before << '\n';
		std::cout << "Credits After: " << facility.getCredits() << '\n';

		std::cout << "Staff Found: "
			<< (facility.findStaffById(researcher_id) != nullptr) << '\n';

		// --------------------------------------------------
		// INSUFFICIENT CREDITS
		// Verify that hiring fails when the Facility cannot
		// afford the employee, preserving its credit balance.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- INSUFFICIENT HIRING CREDITS TEST ---\n" << Helper::RESET;

		Facility poor_facility;

		// Reduce available credits below the hiring cost.
		poor_facility.adjustCredits(-1350);

		int poor_credits_before = poor_facility.getCredits();

		// Create a test employee.
		auto poor_employee = std::make_unique<Researcher>(
			"Dr. Elias Reed", 200, 6, true
		);

		// Capture the automatically generated staff ID.
		const int poor_staff_id = poor_employee->getStaffId();

		// Capture the original staff count.
		const auto poor_staff_count_before =
			poor_facility.getStaffCount();

		// Attempt to hire the employee.
		bool poor_hiring_success = poor_facility.hireStaff(
			std::move(poor_employee)
		);

		// Verify that the hiring attempt was rejected
		// without modifying the facility's credits or roster.
		test_passed = !poor_hiring_success
			&& poor_facility.getCredits() == poor_credits_before
			&& poor_facility.findStaffById(poor_staff_id) == nullptr
			&& poor_facility.getStaffCount() == poor_staff_count_before;

		TestingUtilities::recordTestResult(
			test_passed,
			"Insufficient Hiring Credits",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Credits",
			poor_credits_before,
			poor_facility.getCredits()
		);

		std::cout << '\n';

		std::cout << "Credits Before: "
			<< poor_credits_before << '\n';

		std::cout << "Credits After: "
			<< poor_facility.getCredits() << '\n';

		// --------------------------------------------------
		// DUPLICATE STAFF ID
		// Verify that the Facility rejects a staff member
		// whose ID is already assigned to another employee.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- DUPLICATE STAFF ID TEST ---\n" << Helper::RESET;

		Facility duplicate_facility;

		// Create the original employee.
		auto original_employee = std::make_unique<Researcher>(
			"Dr. Helena Voss", 200, 7, true
		);

		// Capture the automatically generated ID.
		int original_staff_id = original_employee->getStaffId();

		// Hire the original employee.
		bool first_hiring_success = duplicate_facility.hireStaff(
			std::move(original_employee)
		);

		// Retrieve and verify the original employee's specialization.
		Researcher* original_staff = dynamic_cast<Researcher*>(
			duplicate_facility.findStaffById(original_staff_id)
			);

		// Capture the credit balance before attempting duplicate hiring.
		int duplicate_credits_before = duplicate_facility.getCredits();

		// Track whether the duplicate hiring attempt succeeds.
		bool duplicate_hiring_success = false;

		// Only create a duplicate when the original employee is valid.
		if (first_hiring_success && original_staff != nullptr)
		{
			// Create a copy with the same staff ID.
			auto duplicate_employee = std::make_unique<Researcher>(
				*original_staff
			);

			// Attempt to hire the duplicate.
			duplicate_hiring_success = duplicate_facility.hireStaff(
				std::move(duplicate_employee)
			);
		}

		// Verify that the original remains and the duplicate was rejected.
		test_passed = first_hiring_success
			&& original_staff != nullptr
			&& !duplicate_hiring_success
			&& duplicate_facility.getCredits() == duplicate_credits_before
			&& duplicate_facility.getStaffCount() == 1
			&& duplicate_facility.findStaffById(original_staff_id) != nullptr
			&& duplicate_facility.findStaffById(original_staff_id)->getStaffName()
			== "Dr. Helena Voss";

		TestingUtilities::recordTestResult(
			test_passed,
			"Duplicate Staff ID",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Credits",
			duplicate_credits_before,
			duplicate_facility.getCredits()
		);

		std::cout << '\n';

		std::cout << "Credits Before Duplicate Attempt: "
			<< duplicate_credits_before << '\n';

		std::cout << "Credits After Duplicate Attempt: "
			<< duplicate_facility.getCredits() << '\n';

		// --------------------------------------------------
		// INVALID STAFF POINTER
		// Verify that the Facility rejects a null staff
		// pointer without changing its credit balance.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- INVALID STAFF POINTER TEST ---\n" << Helper::RESET;

		Facility invalid_facility;

		int invalid_credits_before = invalid_facility.getCredits();

		bool invalid_hiring_success = invalid_facility.hireStaff(nullptr);

		test_passed = !invalid_hiring_success
			&& invalid_facility.getCredits() == invalid_credits_before;

		TestingUtilities::recordTestResult(
			test_passed,
			"Invalid Staff Pointer",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Credits",
			invalid_credits_before,
			invalid_facility.getCredits()
		);

		std::cout << '\n';

		std::cout << "Credits Before: "
			<< invalid_credits_before << '\n';

		std::cout << "Credits After: "
			<< invalid_facility.getCredits() << '\n';

		// --------------------------------------------------
		// SUCCESSFUL STAFF DISMISSAL
		// Verify that dismissing an employee removes them
		// from the Facility roster.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- SUCCESSFUL STAFF DISMISSAL TEST ---\n" << Helper::RESET;

		Facility dismissal_facility;

		// Create the employee and capture the automatically generated ID.
		auto dismissal_staff = std::make_unique<Researcher>(
			"Dr. Nadia Cross", 200, 6, true
		);

		int dismissal_staff_id = dismissal_staff->getStaffId();

		// Hire the employee.
		bool dismissal_hiring_success =
			dismissal_facility.hireStaff(std::move(dismissal_staff));

		// Dismiss the newly hired employee using their actual ID.
		bool dismissal_success =
			dismissal_facility.dismissStaff(dismissal_staff_id);

		// Verify that the employee is no longer in the roster.
		test_passed = dismissal_hiring_success
			&& dismissal_success
			&& dismissal_facility.findStaffById(dismissal_staff_id) == nullptr;

		TestingUtilities::recordTestResult(
			test_passed,
			"Successful Staff Dismissal",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Staff Found After Dismissal",
			dismissal_facility.findStaffById(
				dismissal_staff_id
			) != nullptr
		);

		std::cout << '\n';

		std::cout << "Staff Found After Dismissal: "
			<< (dismissal_facility.findStaffById(dismissal_staff_id) != nullptr)
			<< '\n';

		// --------------------------------------------------
		// INVALID STAFF DISMISSAL
		// Verify that dismissing a nonexistent employee
		// fails without affecting existing staff.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- INVALID STAFF DISMISSAL TEST ---\n" << Helper::RESET;

		Facility invalid_dismissal_facility;

		// Create the employee and capture their generated ID.
		auto existing_staff = std::make_unique<Technician>(
			"Morgan Hale", 150, 8, true
		);

		int existing_staff_id = existing_staff->getStaffId();

		// Hire the employee.
		bool existing_hiring_success =
			invalid_dismissal_facility.hireStaff(std::move(existing_staff));

		// Attempt to dismiss an ID that does not exist.
		bool invalid_dismissal_success =
			invalid_dismissal_facility.dismissStaff(999);

		// Verify the dismissal failed and the existing employee remains.
		test_passed = existing_hiring_success
			&& !invalid_dismissal_success
			&& invalid_dismissal_facility.findStaffById(existing_staff_id) != nullptr;

		TestingUtilities::recordTestResult(
			test_passed,
			"Invalid Staff Dismissal",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Existing Staff Still Found",
			invalid_dismissal_facility.findStaffById(
				existing_staff_id
			) != nullptr
		);

		std::cout << '\n';

		std::cout << "Existing Staff Still Found: "
			<< (invalid_dismissal_facility.findStaffById(existing_staff_id) != nullptr)
			<< '\n';

		// --------------------------------------------------
		// STAFF COUNT
		// Verify that the Facility accurately tracks the
		// number of employees in its roster.
		// --------------------------------------------------

		Facility count_facility;

		// Verify that a new Facility starts with zero employees.
		bool empty_roster_correct = count_facility.getStaffCount() == 0;

		// Create the first employee and capture their generated ID.
		auto first_staff = std::make_unique<Researcher>(
			"Dr. Evelyn Shaw", 200, 7, true
		);

		int first_staff_id = first_staff->getStaffId();

		// Create the second employee.
		auto second_staff = std::make_unique<Technician>(
			"Morgan Hale", 150, 8, true
		);

		// Hire both employees.
		bool first_hire =
			count_facility.hireStaff(std::move(first_staff));

		bool second_hire =
			count_facility.hireStaff(std::move(second_staff));

		// Capture and verify the roster count after hiring.
		const int staff_count_after_hiring =
			static_cast<int>(count_facility.getStaffCount());

		bool hiring_count_correct =
			staff_count_after_hiring == 2;

		// Dismiss the first employee using their generated ID.
		bool count_dismissal_success =
			count_facility.dismissStaff(first_staff_id);

		// Verify the roster count decreases after dismissal.
		bool dismissal_count_correct = count_facility.getStaffCount() == 1;

		test_passed = empty_roster_correct
			&& first_hire
			&& second_hire
			&& hiring_count_correct
			&& count_dismissal_success
			&& dismissal_count_correct;

		TestingUtilities::recordTestResult(
			test_passed,
			"Staff Count",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Staff Count (Hiring to Dismissal)",
			staff_count_after_hiring,
			static_cast<int>(count_facility.getStaffCount())
		);

		std::cout << '\n';

		// --------------------------------------------------
		// SUCCESSFUL STAFF ASSIGNMENT
		// Verify that assigning an employee to an upgrade
		// makes them unavailable for normal duties.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- STAFF ASSIGNMENT TEST ---\n" << Helper::RESET;

		Facility assignment_facility;

		// Create an employee and capture their generated ID.
		auto assignment_staff = std::make_unique<Researcher>(
			"Dr. Samuel Cross", 200, 7, true
		);

		int assignment_staff_id = assignment_staff->getStaffId();

		// Hire the employee.
		bool assignment_hiring_success =
			assignment_facility.hireStaff(std::move(assignment_staff));

		// Verify the employee is initially available.
		bool initially_available =
			assignment_facility.isStaffAvailable(assignment_staff_id);

		// Assign the employee to an upgrade.
		bool assignment_success =
			assignment_facility.assignStaffToUpgrade(assignment_staff_id);

		// Verify the employee is no longer available.
		bool unavailable_after_assignment =
			!assignment_facility.isStaffAvailable(assignment_staff_id);

		test_passed = assignment_hiring_success
			&& initially_available
			&& assignment_success
			&& unavailable_after_assignment;

		TestingUtilities::recordTestResult(
			test_passed,
			"Successful Staff Assignment",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Available Before Assignment",
			initially_available
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Available After Assignment",
			!unavailable_after_assignment
		);

		std::cout << '\n';

		std::cout << "Available Before Assignment: "
			<< initially_available << '\n';

		std::cout << "Available After Assignment: "
			<< assignment_facility.isStaffAvailable(assignment_staff_id)
			<< '\n';

		// --------------------------------------------------
		// DUPLICATE STAFF ASSIGNMENT
		// Verify that an employee cannot be assigned to
		// an upgrade more than once.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- DUPLICATE STAFF ASSIGNMENT TEST ---\n" << Helper::RESET;

		Facility duplicate_assignment_facility;

		// Create an employee and capture their generated ID.
		auto duplicate_assignment_staff = std::make_unique<Technician>(
			"Morgan Hale", 150, 8, true
		);

		int duplicate_assignment_staff_id =
			duplicate_assignment_staff->getStaffId();

		// Hire the employee.
		bool duplicate_assignment_hiring =
			duplicate_assignment_facility.hireStaff(
				std::move(duplicate_assignment_staff)
			);

		// Perform the initial assignment.
		bool first_assignment =
			duplicate_assignment_facility.assignStaffToUpgrade(
				duplicate_assignment_staff_id
			);

		// Attempt to assign the same employee again.
		bool second_assignment =
			duplicate_assignment_facility.assignStaffToUpgrade(
				duplicate_assignment_staff_id
			);

		test_passed = duplicate_assignment_hiring
			&& first_assignment
			&& !second_assignment
			&& !duplicate_assignment_facility.isStaffAvailable(
				duplicate_assignment_staff_id
			);

		TestingUtilities::recordTestResult(
			test_passed,
			"Duplicate Staff Assignment",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"First Assignment",
			first_assignment
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Second Assignment",
			second_assignment
		);

		std::cout << '\n';

		std::cout << "First Assignment: " << first_assignment << '\n';
		std::cout << "Second Assignment: " << second_assignment << '\n';

		// --------------------------------------------------
		// SUCCESSFUL STAFF UNASSIGNMENT
		// Verify that removing an employee's upgrade
		// assignment restores their availability.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- STAFF UNASSIGNMENT TEST ---\n" << Helper::RESET;

		Facility unassignment_facility;

		// Create an employee and capture their generated ID.
		auto unassignment_staff = std::make_unique<Researcher>(
			"Dr. Elias Reed", 200, 6, true
		);

		int unassignment_staff_id = unassignment_staff->getStaffId();

		// Hire the employee.
		bool unassignment_hiring =
			unassignment_facility.hireStaff(
				std::move(unassignment_staff)
			);

		// Assign the employee to an upgrade.
		bool initial_assignment =
			unassignment_facility.assignStaffToUpgrade(
				unassignment_staff_id
			);

		// Verify the employee is unavailable.
		bool unavailable_before_unassignment =
			!unassignment_facility.isStaffAvailable(
				unassignment_staff_id
			);

		// Remove the employee's upgrade assignment.
		bool unassignment_success =
			unassignment_facility.unassignStaffFromUpgrade(
				unassignment_staff_id
			);

		// Verify the employee is available again.
		bool available_after_unassignment =
			unassignment_facility.isStaffAvailable(
				unassignment_staff_id
			);

		test_passed = unassignment_hiring
			&& initial_assignment
			&& unavailable_before_unassignment
			&& unassignment_success
			&& available_after_unassignment;

		TestingUtilities::recordTestResult(
			test_passed,
			"Successful Staff Unassignment",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Available Before Unassignment",
			!unavailable_before_unassignment
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Available After Unassignment",
			available_after_unassignment
		);

		std::cout << '\n';

		std::cout << "Available Before Unassignment: "
			<< !unavailable_before_unassignment << '\n';

		std::cout << "Available After Unassignment: "
			<< available_after_unassignment << '\n';

		// --------------------------------------------------
		// INVALID STAFF UNASSIGNMENT
		// Verify that an employee without an active
		// upgrade assignment cannot be unassigned.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- INVALID STAFF UNASSIGNMENT TEST ---\n" << Helper::RESET;

		Facility invalid_unassignment_facility;

		// Create an employee and capture their generated ID.
		auto invalid_unassignment_staff = std::make_unique<Technician>(
			"Morgan Hale", 150, 8, true
		);

		int invalid_unassignment_staff_id =
			invalid_unassignment_staff->getStaffId();

		// Hire the employee without assigning them.
		bool invalid_unassignment_hiring =
			invalid_unassignment_facility.hireStaff(
				std::move(invalid_unassignment_staff)
			);

		// Attempt to unassign an employee who was never assigned.
		bool invalid_unassignment =
			invalid_unassignment_facility.unassignStaffFromUpgrade(
				invalid_unassignment_staff_id
			);

		// Verify the employee remains available.
		bool employee_still_available =
			invalid_unassignment_facility.isStaffAvailable(
				invalid_unassignment_staff_id
			);

		test_passed = invalid_unassignment_hiring
			&& !invalid_unassignment
			&& employee_still_available;

		TestingUtilities::recordTestResult(
			test_passed,
			"Invalid Staff Unassignment",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Unassignment Successful",
			invalid_unassignment
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Employee Still Available",
			employee_still_available
		);

		std::cout << '\n';

		std::cout << "Unassignment Successful: "
			<< invalid_unassignment << '\n';

		std::cout << "Employee Still Available: "
			<< employee_still_available << '\n';

		// --------------------------------------------------
		// DISMISSAL WHILE ASSIGNED
		// Verify that an employee assigned to an upgrade
		// cannot be dismissed from the Facility.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- DISMISSAL WHILE ASSIGNED TEST ---\n" << Helper::RESET;

		Facility assigned_dismissal_facility;

		// Create an employee and capture their generated ID.
		auto assigned_dismissal_staff = std::make_unique<Researcher>(
			"Dr. Voss", 200, 5, true
		);

		int assigned_dismissal_staff_id =
			assigned_dismissal_staff->getStaffId();

		// Hire the employee.
		bool assigned_dismissal_hiring =
			assigned_dismissal_facility.hireStaff(
				std::move(assigned_dismissal_staff)
			);

		// Assign the employee to an upgrade.
		bool assigned_dismissal_assignment =
			assigned_dismissal_facility.assignStaffToUpgrade(
				assigned_dismissal_staff_id
			);

		// Attempt to dismiss the assigned employee.
		bool assigned_dismissal_result =
			assigned_dismissal_facility.dismissStaff(
				assigned_dismissal_staff_id
			);

		// Verify the employee remains in the roster.
		bool employee_still_exists =
			assigned_dismissal_facility.findStaffById(
				assigned_dismissal_staff_id
			) != nullptr;

		test_passed = assigned_dismissal_hiring
			&& assigned_dismissal_assignment
			&& !assigned_dismissal_result
			&& employee_still_exists;

		TestingUtilities::recordTestResult(
			test_passed,
			"Dismissal While Assigned",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Dismissal Successful",
			assigned_dismissal_result
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Employee Still Exists",
			employee_still_exists
		);

		std::cout << '\n';

		std::cout << "Dismissal Successful: "
			<< assigned_dismissal_result << '\n';

		std::cout << "Employee Still Exists: "
			<< employee_still_exists << '\n';

		// --------------------------------------------------
		// DISMISSAL AFTER UNASSIGNMENT
		// Verify that an employee can be dismissed after
		// their upgrade assignment has been removed.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- DISMISSAL AFTER UNASSIGNMENT TEST ---\n" << Helper::RESET;

		Facility released_dismissal_facility;

		// Create an employee and capture their generated ID.
		auto released_staff = std::make_unique<Technician>(
			"Morgan Hale", 150, 8, true
		);

		int released_staff_id = released_staff->getStaffId();

		// Hire the employee.
		bool released_hiring =
			released_dismissal_facility.hireStaff(
				std::move(released_staff)
			);

		// Assign the employee to an upgrade.
		bool released_assignment =
			released_dismissal_facility.assignStaffToUpgrade(
				released_staff_id
			);

		// Remove the employee's upgrade assignment.
		bool released_unassignment =
			released_dismissal_facility.unassignStaffFromUpgrade(
				released_staff_id
			);

		// Attempt to dismiss the now-available employee.
		bool released_dismissal =
			released_dismissal_facility.dismissStaff(
				released_staff_id
			);

		// Verify the employee no longer exists.
		bool employee_removed =
			released_dismissal_facility.findStaffById(
				released_staff_id
			) == nullptr;

		test_passed = released_hiring
			&& released_assignment
			&& released_unassignment
			&& released_dismissal
			&& employee_removed;

		TestingUtilities::recordTestResult(
			test_passed,
			"Dismissal After Unassignment",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Unassignment Successful",
			released_unassignment
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Dismissal Successful",
			released_dismissal
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Employee Removed",
			employee_removed
		);

		std::cout << "Unassignment Successful: "
			<< released_unassignment << '\n';

		std::cout << "Dismissal Successful: "
			<< released_dismissal << '\n';

		std::cout << "Employee Removed: "
			<< employee_removed << '\n';

		// --------------------------------------------------
// STAFF CONDITION DISPLAY
// Visually verify employee information, availability,
// and condition-bar rendering.
// --------------------------------------------------

		std::cout << '\n'
			<< Helper::CYAN
			<< "--- STAFF CONDITION DISPLAY DIAGNOSTICS ---\n"
			<< Helper::RESET;

		Facility display_facility;

		// Create an employee and capture their generated ID.
		auto display_employee = std::make_unique<Researcher>(
			"Dr. Elias Reed", 200, 6, true
		);

		int display_staff_id = display_employee->getStaffId();

		// Hire the employee.
		display_facility.hireStaff(std::move(display_employee));

		// Retrieve the employee using their generated ID.
		Staff* display_staff =
			display_facility.findStaffById(display_staff_id);

		// Verify that the employee exists before displaying information.
		if (display_staff != nullptr)
		{
			// Display employee information and initial condition.
			display_staff->displayInfo();

			// ---------------- Assignment Status ----------------

			std::cout << '\n'
				<< Helper::CYAN
				<< "Assignment Status\n"
				<< Helper::RESET;

			// Assign the employee to an upgrade.
			display_facility.assignStaffToUpgrade(display_staff_id);

			TestingUtilities::displayBooleanDiagnostic(
				"Available While Assigned",
				display_facility.isStaffAvailable(display_staff_id)
			);

			// Release the employee from the upgrade.
			display_facility.unassignStaffFromUpgrade(display_staff_id);

			TestingUtilities::displayBooleanDiagnostic(
				"Available After Unassignment",
				display_facility.isStaffAvailable(display_staff_id)
			);

			// ---------------- Condition Display ----------------

			std::cout << '\n'
				<< Helper::CYAN
				<< "Condition Display\n"
				<< Helper::RESET;

			// Display full condition (100%).
			display_staff->displayCondition();

			// Display good condition (75%).
			display_staff->adjustStaffCondition(-25);
			display_staff->displayCondition();

			// Display moderate condition (40%).
			display_staff->adjustStaffCondition(-35);
			display_staff->displayCondition();

			// Display low condition (15%).
			display_staff->adjustStaffCondition(-25);
			display_staff->displayCondition();
		}
		else
		{
			std::cout << Helper::SCARLET
				<< "Unable to retrieve staff for visual diagnostics.\n"
				<< Helper::RESET;
		}
}

	// ============================================================
	//                DEPARTMENT CONSTRUCTION TESTS
	// ============================================================

	// Test department construction functionality.
	void testDepartmentConstruction(TestResults& results)
	{
		// Display the standardized test suite heading.
		TestingUtilities::displayTestSuiteHeader(
			"DEPARTMENT CONSTRUCTION TESTS"
		);

		// ==================================================
		// SUCCESSFUL DEPARTMENT CONSTRUCTION
		// ==================================================

		Facility facility;

		// Hire two test researchers.
		auto researcher1 = std::make_unique<Researcher>(
			"Test Researcher 1", 200, 5, true);

		auto researcher2 = std::make_unique<Researcher>(
			"Test Researcher 2", 200, 5, true);

		bool hired1 = facility.hireStaff(std::move(researcher1));
		bool hired2 = facility.hireStaff(std::move(researcher2));

		bool construction_started =
			facility.startDepartmentConstruction(0);

		// Retrieve the active department projects.
		auto projects = facility.getActiveDepartmentProjects();

		// Verify that the project exists.
		bool project_created = projects.size() == 1;

		// Verify that two staff members were assigned.
		bool correct_staff_assignment =
			project_created &&
			projects[0]->getAssignedStaffIds().size() == 2;

		// Capture the assigned staff IDs.
		int staff_id_1 = -1;
		int staff_id_2 = -1;

		if (correct_staff_assignment)
		{
			staff_id_1 = projects[0]->getAssignedStaffIds()[0];
			staff_id_2 = projects[0]->getAssignedStaffIds()[1];
		}

		// Verify the project duration.
		bool correct_duration =
			project_created &&
			projects[0]->getDaysRemaining() == 3;

		// Verify the department type.
		bool correct_department_type =
			project_created &&
			projects[0]->getDepartmentType() == 0;

		// Verify the remaining facility credits.
		bool correct_credit_balance =
			facility.getCredits() == 700;

		// Verify that construction is not already complete.
		bool correct_department_status =
			!facility.isDepartmentBuilt(0);

		TestingUtilities::recordTestResult(
			hired1 &&
			hired2 &&
			construction_started &&
			project_created &&
			correct_duration &&
			correct_department_type &&
			correct_staff_assignment &&
			correct_credit_balance &&
			correct_department_status,
			"Successful Department Construction",
			results
		);


		// ==================================================
		// COMPLETE DEPARTMENT CONSTRUCTION
		// ==================================================

		// Advance the facility without displaying gameplay output.
		{
			TestingUtilities::ScopedOutputCapture capture;

			facility.advanceDay();
			facility.advanceDay();
			facility.advanceDay();
		}

		// Verify that the department was completed.
		bool department_completed =
			facility.isDepartmentBuilt(0);

		// Verify that the completed project was removed.
		bool project_removed =
			facility.getActiveDepartmentProjects().empty();

		TestingUtilities::recordTestResult(
			department_completed && project_removed,
			"Department Construction Completion",
			results
		);

		// Verify that both assigned staff members were released.
		bool staff_released =
			correct_staff_assignment &&
			facility.isStaffAvailable(staff_id_1) &&
			facility.isStaffAvailable(staff_id_2);

		TestingUtilities::recordTestResult(
			staff_released,
			"Department Staff Released",
			results
		);


		// ==================================================
		// DAILY DEPARTMENT CONSTRUCTION PROGRESS REPORT
		// ==================================================

		Facility reportFacility;

		// Create the required construction personnel.
		auto reportResearcher1 = std::make_unique<Researcher>(
			"Report Researcher 1", 200, 5, true);

		auto reportResearcher2 = std::make_unique<Researcher>(
			"Report Researcher 2", 200, 5, true);

		bool reportHire1 =
			reportFacility.hireStaff(std::move(reportResearcher1));

		bool reportHire2 =
			reportFacility.hireStaff(std::move(reportResearcher2));

		bool reportConstructionStarted =
			reportFacility.startDepartmentConstruction(0);

		// Advance through the three-day construction period.
		// Advance the facility without displaying gameplay output.
		{
			TestingUtilities::ScopedOutputCapture capture;

			reportFacility.advanceDay();
		}
		// Retrieve the recorded construction progress.
		const auto& dailyProgress =
			reportFacility.getDailyDepartmentProgress();

		// Verify the first day's progress.
		bool correctDailyProgress =
			dailyProgress.size() == 1 &&
			dailyProgress[0].totalDuration == 3 &&
			dailyProgress[0].daysRemaining == 2 &&
			!dailyProgress[0].completed;

		TestingUtilities::recordTestResult(
			reportHire1 &&
			reportHire2 &&
			reportConstructionStarted &&
			correctDailyProgress,
			"Daily Department Construction Progress",
			results
		);

		// Advance the second construction day.
		{
			TestingUtilities::ScopedOutputCapture capture;

			reportFacility.advanceDay();
		}
		// Retrieve the updated daily report.
		const auto& secondDayProgress =
			reportFacility.getDailyDepartmentProgress();

		// Verify the second day's progress.
		bool correctSecondDayProgress =
			secondDayProgress.size() == 1 &&
			secondDayProgress[0].totalDuration == 3 &&
			secondDayProgress[0].daysRemaining == 1 &&
			!secondDayProgress[0].completed;

		TestingUtilities::recordTestResult(
			correctSecondDayProgress,
			"Daily Construction Progress Updates",
			results
		);

		// Advance the final construction day.
		{
			TestingUtilities::ScopedOutputCapture capture;

			reportFacility.advanceDay();
		}

		// Retrieve the completed construction report.
		const auto& thirdDayProgress =
			reportFacility.getDailyDepartmentProgress();

		// Verify the completed project was recorded.
		bool correctThirdDayProgress =
			thirdDayProgress.size() == 1 &&
			thirdDayProgress[0].totalDuration == 3 &&
			thirdDayProgress[0].daysRemaining == 0 &&
			thirdDayProgress[0].completed;

		TestingUtilities::recordTestResult(
			correctThirdDayProgress,
			"Completed Department Construction Report",
			results
		);


		// ==================================================
		// DAILY FACILITY UPGRADE PROGRESS REPORT
		// ==================================================

		Facility upgradeReportFacility;

		// Create the required upgrade personnel.
		auto upgradeResearcher1 = std::make_unique<Researcher>(
			"Upgrade Researcher 1", 200, 5, true);

		auto upgradeResearcher2 = std::make_unique<Researcher>(
			"Upgrade Researcher 2", 200, 5, true);

		bool upgradeHire1 =
			upgradeReportFacility.hireStaff(
				std::move(upgradeResearcher1));

		bool upgradeHire2 =
			upgradeReportFacility.hireStaff(
				std::move(upgradeResearcher2));

		// Start the Power Infrastructure upgrade.
		UpgradeStartResult upgradeStarted =
			upgradeReportFacility.startFacilityUpgrade(0);

		// Advance the first upgrade day.
		{
			TestingUtilities::ScopedOutputCapture capture;

			upgradeReportFacility.advanceDay();
		}

		// Retrieve the daily upgrade report.
		const auto& upgradeProgress =
			upgradeReportFacility.getDailyUpgradeProgress();

		// Verify the first day's progress.
		bool correctUpgradeProgress =
			upgradeProgress.size() == 1 &&
			upgradeProgress[0].totalDuration == 3 &&
			upgradeProgress[0].daysRemaining == 2 &&
			!upgradeProgress[0].completed;

		TestingUtilities::recordTestResult(
			upgradeHire1 &&
			upgradeHire2 &&
			upgradeStarted == UpgradeStartResult::Success &&
			correctUpgradeProgress,
			"Daily Facility Upgrade Progress",
			results
		);

		// Advance the second upgrade day.
		{
			TestingUtilities::ScopedOutputCapture capture;

			upgradeReportFacility.advanceDay();
		}

		// Retrieve the updated upgrade report.
		const auto& secondDayUpgradeProgress =
			upgradeReportFacility.getDailyUpgradeProgress();

		// Verify the second day's progress.
		bool correctSecondDayUpgradeProgress =
			secondDayUpgradeProgress.size() == 1 &&
			secondDayUpgradeProgress[0].totalDuration == 3 &&
			secondDayUpgradeProgress[0].daysRemaining == 1 &&
			!secondDayUpgradeProgress[0].completed;

		TestingUtilities::recordTestResult(
			correctSecondDayUpgradeProgress,
			"Daily Facility Upgrade Progress Updates",
			results
		);

		// Advance the final upgrade day.
		{
			TestingUtilities::ScopedOutputCapture capture;

			upgradeReportFacility.advanceDay();
		}

		// Retrieve the completed upgrade report.
		const auto& thirdDayUpgradeProgress =
			upgradeReportFacility.getDailyUpgradeProgress();

		// Verify the completed upgrade was recorded.
		bool correctThirdDayUpgradeProgress =
			thirdDayUpgradeProgress.size() == 1 &&
			thirdDayUpgradeProgress[0].totalDuration == 3 &&
			thirdDayUpgradeProgress[0].daysRemaining == 0 &&
			thirdDayUpgradeProgress[0].completed;

		TestingUtilities::recordTestResult(
			correctThirdDayUpgradeProgress,
			"Completed Facility Upgrade Report",
			results
		);


		// ==================================================
		// DAILY STAFF CONTRIBUTION REPORT
		// ==================================================

		Facility staffReportFacility;

		// Create test staff members.
		auto reportResearcher = std::make_unique<Researcher>(
			"Report Researcher", 200, 8, true);

		auto reportTechnician = std::make_unique<Technician>(
			"Report Technician", 150, 6, true);

		auto reportSecurityOfficer = std::make_unique<SecurityOfficer>(
			"Report Security Officer", 200, 5, true);

		// Hire all three staff members.
		bool researcherHired =
			staffReportFacility.hireStaff(
				std::move(reportResearcher));

		bool technicianHired =
			staffReportFacility.hireStaff(
				std::move(reportTechnician));

		bool securityOfficerHired =
			staffReportFacility.hireStaff(
				std::move(reportSecurityOfficer));

		// Advance one day to process staff contributions.
		{
			TestingUtilities::ScopedOutputCapture capture;

			staffReportFacility.advanceDay();
		}

		// Retrieve the daily contribution report.
		const auto& staffContributions =
			staffReportFacility.getDailyStaffContributions();

		// Verify that all three contributions were recorded.
		bool allContributionsRecorded =
			staffContributions.size() == 3;

		// Track individual contribution verification.
		bool correctResearchContribution = false;
		bool correctPowerContribution = false;
		bool correctStabilityContribution = false;

		// Verify each recorded staff contribution.
		for (const auto& contribution : staffContributions)
		{
			if (contribution.specialization == "Researcher")
			{
				correctResearchContribution =
					contribution.staffName == "Report Researcher" &&
					contribution.contributionAmount == 8;
			}
			else if (contribution.specialization == "Technician")
			{
				correctPowerContribution =
					contribution.staffName == "Report Technician" &&
					contribution.contributionAmount == 6;
			}
			else if (contribution.specialization == "Security Officer")
			{
				correctStabilityContribution =
					contribution.staffName == "Report Security Officer" &&
					contribution.contributionAmount == 5;
			}
		}

		TestingUtilities::recordTestResult(
			researcherHired &&
			technicianHired &&
			securityOfficerHired &&
			allContributionsRecorded &&
			correctResearchContribution &&
			correctPowerContribution &&
			correctStabilityContribution,
			"Daily Staff Contributions",
			results
		);
	}

	// ============================================================
	//              DEPARTMENT START RESULT TESTS
	// ============================================================

	// Test detailed department construction outcomes.
	void testDepartmentStartResults(TestResults& results)
	{
		// Display the standardized test suite heading.
		TestingUtilities::displayTestSuiteHeader(
			"DEPARTMENT START RESULT TESTS"
		);

		// ==================================================
		// INVALID DEPARTMENT TYPE
		// ==================================================

		{
			Facility facility;

			// Record the original credit balance.
			const int originalCredits = facility.getCredits();

			// Attempt construction using invalid department identifiers.
			const DepartmentStartResult negativeResult =
				facility.startDepartmentConstructionDetailed(-1);

			const DepartmentStartResult outOfRangeResult =
				facility.startDepartmentConstructionDetailed(10);

			// Verify that invalid identifiers are rejected.
			TestingUtilities::recordTestResult(
				negativeResult == DepartmentStartResult::InvalidDepartment &&
				outOfRangeResult == DepartmentStartResult::InvalidDepartment,
				"Invalid Department Construction Type",
				results
			);

			// Verify that rejected construction attempts preserve resources.
			TestingUtilities::recordTestResult(
				facility.getCredits() == originalCredits &&
				facility.getActiveDepartmentProjects().empty(),
				"Invalid Department Construction Preserves Facility State",
				results
			);
		}

		// ==================================================
		// INSUFFICIENT CONSTRUCTION CREDITS
		// ==================================================

		{
			Facility facility;

			// Remove the available construction funding.
			facility.adjustCredits(-facility.getCredits());

			const int originalCredits = facility.getCredits();

			// Attempt construction without sufficient funding.
			const DepartmentStartResult result =
				facility.startDepartmentConstructionDetailed(0);

			// Verify the detailed construction result.
			TestingUtilities::recordTestResult(
				result == DepartmentStartResult::InsufficientCredits,
				"Insufficient Department Construction Credits",
				results
			);

			// Verify that failed construction preserves facility state.
			TestingUtilities::recordTestResult(
				facility.getCredits() == originalCredits &&
				facility.getActiveDepartmentProjects().empty(),
				"Insufficient Construction Credits Preserve Facility State",
				results
			);
		}

		// ==================================================
		// INSUFFICIENT CONSTRUCTION PERSONNEL
		// ==================================================

		{
			Facility facility;

			const int originalCredits = facility.getCredits();

			// Attempt construction without any personnel.
			const DepartmentStartResult result =
				facility.startDepartmentConstructionDetailed(0);

			// Verify that insufficient personnel are detected.
			TestingUtilities::recordTestResult(
				result == DepartmentStartResult::InsufficientStaff,
				"Insufficient Department Construction Personnel",
				results
			);

			// Verify that failed construction preserves facility state.
			TestingUtilities::recordTestResult(
				facility.getCredits() == originalCredits &&
				facility.getActiveDepartmentProjects().empty(),
				"Insufficient Personnel Preserve Facility State",
				results
			);
		}

		// ==================================================
		// PARTIAL PERSONNEL ASSIGNMENT ROLLBACK
		// ==================================================

		{
			Facility facility;

			// Hire one researcher for a department requiring two staff.
			auto researcher = std::make_unique<Researcher>(
				"Rollback Test Researcher", 200, 5, true);

			const bool hired =
				facility.hireStaff(std::move(researcher));

			// Retrieve the hired staff member's identifier.
			const auto roster = facility.getStaffRoster();

			const int staffID =
				roster.empty() ? -1 : roster[0]->getStaffId();

			const int originalCredits = facility.getCredits();

			// Attempt construction with insufficient personnel.
			const DepartmentStartResult result =
				facility.startDepartmentConstructionDetailed(0);

			// Verify that construction fails.
			TestingUtilities::recordTestResult(
				hired &&
				result == DepartmentStartResult::InsufficientStaff,
				"Partial Department Staffing Rejected",
				results
			);

			// Verify that the partial assignment was reversed.
			TestingUtilities::recordTestResult(
				hired &&
				staffID != -1 &&
				facility.isStaffAvailable(staffID) &&
				!facility.isStaffAssignedToDepartment(staffID),
				"Partial Department Staff Assignment Rollback",
				results
			);

			// Verify that failed construction preserves facility state.
			TestingUtilities::recordTestResult(
				facility.getCredits() == originalCredits &&
				facility.getActiveDepartmentProjects().empty(),
				"Partial Department Staffing Preserves Facility State",
				results
			);
		}

		// ==================================================
		// DEPARTMENT PREREQUISITE VALIDATION
		// ==================================================

		{
			Facility facility;

			// Record the original facility state.
			const int originalCredits = facility.getCredits();

			// Verify that the Engineering Workshop prerequisites
			// have not been satisfied.
			const bool prerequisitesMissing =
				!facility.areDepartmentPrerequisitesMet(2);

			// Attempt construction before completing the Research Lab.
			const DepartmentStartResult result =
				facility.startDepartmentConstructionDetailed(2);

			// Verify that unmet prerequisites are correctly reported.
			TestingUtilities::recordTestResult(
				prerequisitesMissing &&
				result == DepartmentStartResult::PrerequisitesNotMet,
				"Unmet Department Prerequisites Rejected",
				results
			);

			// Verify that rejected construction preserves facility state.
			TestingUtilities::recordTestResult(
				facility.getCredits() == originalCredits &&
				facility.getActiveDepartmentProjects().empty() &&
				!facility.isDepartmentBuilt(2),
				"Unmet Department Prerequisites Preserve Facility State",
				results
			);

			// Verify backward compatibility with the Boolean wrapper.
			const bool constructionStarted =
				facility.startDepartmentConstruction(2);

			TestingUtilities::recordTestResult(
				!constructionStarted &&
				facility.getCredits() == originalCredits &&
				facility.getActiveDepartmentProjects().empty(),
				"Boolean Department Wrapper Rejects Unmet Prerequisites",
				results
			);
		}

		// ==================================================
		// DEPARTMENT CONSTRUCTION LIFECYCLE RESULTS
		// ==================================================

		{
			Facility facility;

			// Hire the required construction personnel.
			auto researcher1 = std::make_unique<Researcher>(
				"Lifecycle Researcher 1", 200, 5, true);

			auto researcher2 = std::make_unique<Researcher>(
				"Lifecycle Researcher 2", 200, 5, true);

			const bool hired1 =
				facility.hireStaff(std::move(researcher1));

			const bool hired2 =
				facility.hireStaff(std::move(researcher2));

			// Record the construction requirements.
			const int originalCredits = facility.getCredits();
			const int constructionCost = facility.getDepartmentCost(0);
			const int constructionDuration = facility.getDepartmentDuration(0);

			// Attempt department construction.
			const DepartmentStartResult startResult =
				facility.startDepartmentConstructionDetailed(0);

			// Verify successful construction.
			TestingUtilities::recordTestResult(
				hired1 &&
				hired2 &&
				startResult == DepartmentStartResult::Success,
				"Detailed Department Construction Success",
				results
			);

			// Verify the resulting facility state.
			TestingUtilities::recordTestResult(
				facility.getCredits() ==
				originalCredits - constructionCost &&
				facility.getActiveDepartmentProjects().size() == 1 &&
				!facility.isDepartmentBuilt(0),
				"Successful Department Construction Updates Facility State",
				results
			);

			// Record the credit balance after construction begins.
			const int activeProjectCredits = facility.getCredits();

			// Attempt to start the same department again.
			const DepartmentStartResult duplicateResult =
				facility.startDepartmentConstructionDetailed(0);

			// Verify duplicate construction prevention.
			TestingUtilities::recordTestResult(
				duplicateResult ==
				DepartmentStartResult::ProjectAlreadyActive,
				"Duplicate Department Construction Rejected",
				results
			);

			// Verify duplicate construction preserves facility state.
			TestingUtilities::recordTestResult(
				facility.getCredits() == activeProjectCredits &&
				facility.getActiveDepartmentProjects().size() == 1,
				"Duplicate Department Construction Preserves Facility State",
				results
			);

			// Advance through the construction period.
			{
				TestingUtilities::ScopedOutputCapture capture;

				for (int day = 0; day < constructionDuration; day++)
				{
					facility.advanceDay();
				}
			}

			// Verify that construction has completed.
			TestingUtilities::recordTestResult(
				facility.isDepartmentBuilt(0) &&
				facility.getActiveDepartmentProjects().empty(),
				"Department Lifecycle Construction Completion",
				results
			);

			// Record the completed facility state.
			const int completedProjectCredits = facility.getCredits();

			// Attempt to reconstruct the completed department.
			const DepartmentStartResult completedResult =
				facility.startDepartmentConstructionDetailed(0);

			// Verify completed department construction prevention.
			TestingUtilities::recordTestResult(
				completedResult == DepartmentStartResult::AlreadyBuilt,
				"Completed Department Reconstruction Rejected",
				results
			);

			// Verify that reconstruction preserves facility state.
			TestingUtilities::recordTestResult(
				facility.getCredits() == completedProjectCredits &&
				facility.getActiveDepartmentProjects().empty() &&
				facility.isDepartmentBuilt(0),
				"Completed Department Reconstruction Preserves Facility State",
				results
			);
		}

		// ==================================================
		// DEPARTMENT CONSTRUCTION OUTPUT ISOLATION
		// ==================================================

		{
			Facility facility;

			// Create a stream to capture unexpected console output.
			std::ostringstream capturedOutput;

			// Store and redirect the standard output stream buffer.
			std::streambuf* originalBuffer =
				std::cout.rdbuf(capturedOutput.rdbuf());

			// Attempt construction with unmet prerequisites.
			const DepartmentStartResult result =
				facility.startDepartmentConstructionDetailed(2);

			// Restore the original standard output stream buffer.
			std::cout.rdbuf(originalBuffer);

			// Verify that construction logic produces no console output.
			TestingUtilities::recordTestResult(
				result == DepartmentStartResult::PrerequisitesNotMet &&
				capturedOutput.str().empty(),
				"Department Construction Console Output Isolation",
				results
			);

		}
	}


	// ============================================================
	//                  STAFF SPECIALIZATION TESTS
	// ============================================================

	void testResearcher(TestResults& results)
	{
		// Display the standardized test suite heading.
		TestingUtilities::displayTestSuiteHeader(
			"RESEARCHER TESTS"
		);

		// Create a Facility and a Researcher.
		Facility facility;
		Researcher researcher("Dr. Voss", 200, 5, true);

		// Exercise polymorphism through a base-class pointer
		// while suppressing gameplay duty messages.
		Staff* staff_ptr = &researcher;

		{
			TestingUtilities::ScopedOutputCapture capture;
			staff_ptr->performDuty();
		}

		// Record the initial research balance.
		const int research_before = facility.getResearchPoints();

		// Have the Researcher conduct research.
		researcher.conductResearch(facility);

		// Verify that research points increased by the
		// Researcher's skill level.
		bool test_passed = facility.getResearchPoints()
			== research_before + researcher.getSkillLevel();

		TestingUtilities::recordTestResult(
			test_passed,
			"Researcher Contribution",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Research Points",
			research_before,
			facility.getResearchPoints()
		);
	}



	void testTechnician(TestResults& results)
	{
		// Display the standardized test suite heading.
		TestingUtilities::displayTestSuiteHeader(
			"TECHNICIAN TESTS"
		);

		// Create a Facility and a Technician.
		Facility facility;
		Technician technician("Morgan Hale", 150, 8, true);

		// Exercise polymorphism through a base-class pointer
		// while suppressing gameplay duty messages.
		Staff* staff_ptr = &technician;

		{
			TestingUtilities::ScopedOutputCapture capture;
			staff_ptr->performDuty();
		}

		// Record the Facility's original power level.
		const int power_before = facility.getPower();

		// Have the Technician restore power.
		technician.restorePower(facility);

		// Verify that power increased by the
		// Technician's skill level.
		bool test_passed = facility.getPower()
			== power_before + technician.getSkillLevel();

		TestingUtilities::recordTestResult(
			test_passed,
			"Technician Power Restoration",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Power",
			power_before,
			facility.getPower()
		);
	}



	void testContainmentSpecialist(TestResults& results)
	{
		// Display the standardized test suite heading.
		TestingUtilities::displayTestSuiteHeader(
			"CONTAINMENT SPECIALIST TESTS"
		);

		// --------------------------------------------------
		// CONTAINMENT SPECIALIST STABILIZATION
		// Verify that stabilization increases anomaly stability
		// by the specialist's skill level.
		// --------------------------------------------------

		// Create a Facility and a ContainmentSpecialist.
		Facility facility;

		ContainmentSpecialist specialist(
			"Morgan Hale", 200, 8, true
		);

		// Exercise the specialist's assigned duty while
		// suppressing gameplay output.
		{
			TestingUtilities::ScopedOutputCapture capture;
			specialist.performDuty();
		}

		// Retrieve the anomaly that will receive maintenance.
		Anomaly* anomaly = facility.findAnomalyById(2);

		bool test_passed = false;
		int stability_before = -1;

		if (anomaly != nullptr)
		{
			// Record its original stability.
			stability_before = anomaly->getStability();

			// Apply the specialist's maintenance ability.
			specialist.stabilizeAnomaly(facility, 2);

			// Verify the expected stability increase.
			test_passed = anomaly->getStability()
				== stability_before + specialist.getSkillLevel();
		}

		TestingUtilities::recordTestResult(
			test_passed,
			"Containment Specialist Stabilization",
			results
		);

		if (anomaly != nullptr)
		{
			TestingUtilities::displayTransitionDiagnostic(
				"Stability",
				stability_before,
				anomaly->getStability()
			);
		}
		else
		{
			TestingUtilities::displayBooleanDiagnostic(
				"Anomaly Found",
				false
			);
		}

		std::cout << '\n';


		// --------------------------------------------------
		// STABILITY CAP TEST
		// Verify that specialist maintenance cannot exceed
		// 100% stability.
		// --------------------------------------------------

		Facility cap_facility;

		ContainmentSpecialist cap_specialist(
			"Elena Cross", 200, 20, true
		);

		Anomaly* cap_anomaly = cap_facility.findAnomalyById(2);

		int cap_stability_before = -1;

		// Set stability to 85 before testing the specialist.
		if (cap_anomaly != nullptr)
		{
			cap_anomaly->adjustStability(75);

			// Capture stability immediately before stabilization.
			cap_stability_before = cap_anomaly->getStability();
		}

		// Apply the specialist's stabilization ability.
		cap_specialist.stabilizeAnomaly(cap_facility, 2);

		// Verify stability reaches the maximum of 100.
		test_passed = cap_anomaly != nullptr
			&& cap_anomaly->getStability() == 100;

		TestingUtilities::recordTestResult(
			test_passed,
			"Containment Stability Cap",
			results
		);

		if (cap_anomaly != nullptr)
		{
			TestingUtilities::displayTransitionDiagnostic(
				"Stability",
				cap_stability_before,
				cap_anomaly->getStability()
			);
		}
		else
		{
			TestingUtilities::displayBooleanDiagnostic(
				"Anomaly Found",
				false
			);
		}

		std::cout << '\n';


		// --------------------------------------------------
		// INVALID ANOMALY ID
		// Verify that maintenance fails when the requested
		// anomaly does not exist, preserving all values.
		// --------------------------------------------------

		Facility invalid_facility;

		// Retrieve a valid anomaly to verify that it remains unchanged.
		Anomaly* invalid_anomaly =
			invalid_facility.findAnomalyById(2);

		// Capture the original facility resources.
		const int invalid_credits_before =
			invalid_facility.getCredits();

		const int invalid_power_before =
			invalid_facility.getPower();

		const int invalid_stability_before =
			invalid_anomaly != nullptr
			? invalid_anomaly->getStability()
			: -1;

		// Attempt maintenance using a nonexistent anomaly ID.
		bool invalid_maintenance_success =
			invalid_facility.performAnomalyMaintenance(99, 25);

		// Evaluate test results.
		test_passed = !invalid_maintenance_success
			&& invalid_anomaly != nullptr
			&& invalid_facility.getCredits() == invalid_credits_before
			&& invalid_facility.getPower() == invalid_power_before
			&& invalid_anomaly->getStability() == invalid_stability_before;

		TestingUtilities::recordTestResult(
			test_passed,
			"Invalid Anomaly ID",
			results
		);

		// Display standardized diagnostic information.
		TestingUtilities::displayBooleanDiagnostic(
			"Maintenance Successful",
			invalid_maintenance_success
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Valid Anomaly Found",
			invalid_anomaly != nullptr
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Credits",
			invalid_credits_before,
			invalid_facility.getCredits()
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Power",
			invalid_power_before,
			invalid_facility.getPower()
		);

		if (invalid_anomaly != nullptr)
		{
			TestingUtilities::displayTransitionDiagnostic(
				"Stability",
				invalid_stability_before,
				invalid_anomaly->getStability()
			);
		}
	}


	void testSecurityOfficer(TestResults& results)
	{
		// Display the standardized test suite heading.
		TestingUtilities::displayTestSuiteHeader(
			"SECURITY OFFICER TESTS"
		);

		// --------------------------------------------------
		// SECURITY THREAT RESPONSE
		// Verify that the officer restores facility stability
		// according to their skill level.
		// --------------------------------------------------

		// Create a Facility and a SecurityOfficer.
		Facility facility;

		SecurityOfficer officer(
			"Alex Mercer", 200, 8, true
		);

		// Exercise the officer's assigned duty while
		// suppressing gameplay output.
		{
			TestingUtilities::ScopedOutputCapture capture;
			officer.performDuty();
		}

		// Lower stability to create room for the security response.
		facility.adjustFacilityStability(-35);

		// Record the Facility's original stability.
		const int stability_before =
			facility.getFacilityStability();

		// Respond to a security threat.
		officer.respondToSecurityThreat(facility);

		// Verify the expected stability increase.
		bool test_passed = facility.getFacilityStability()
			== stability_before + officer.getSkillLevel();

		TestingUtilities::recordTestResult(
			test_passed,
			"Security Threat Response",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Stability",
			stability_before,
			facility.getFacilityStability()
		);

		std::cout << '\n';


		// --------------------------------------------------
		// SECURITY STABILITY CAP
		// Verify that security responses cannot increase
		// facility stability beyond 100%.
		// --------------------------------------------------

		// Create a separate Facility for this test.
		Facility cap_facility;

		// Create an officer with a skill level of 20.
		SecurityOfficer cap_officer(
			"Elena Cross", 200, 20, true
		);

		// Set Facility Stability to 95.
		cap_facility.adjustFacilityStability(-5);

		// Capture stability immediately before restoration.
		const int cap_stability_before =
			cap_facility.getFacilityStability();

		// Attempt to restore another 20 stability points.
		cap_officer.respondToSecurityThreat(cap_facility);

		// Verify that stability never exceeds 100.
		test_passed =
			cap_facility.getFacilityStability() == 100;

		TestingUtilities::recordTestResult(
			test_passed,
			"Security Stability Cap",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Stability",
			cap_stability_before,
			cap_facility.getFacilityStability()
		);
	}


	void testMedicalOfficer(TestResults& results)
	{
		// Display the standardized test suite heading.
		TestingUtilities::displayTestSuiteHeader(
			"MEDICAL OFFICER TESTS"
		);

		// --------------------------------------------------
		// MEDICAL TREATMENT
		// Verify that medical treatment restores employee
		// condition according to the officer's skill level.
		// --------------------------------------------------

		// Create a MedicalOfficer and a Researcher.
		MedicalOfficer medical_officer(
			"Dr. Evelyn Hart", 250, 12, true
		);

		Researcher researcher(
			"Dr. Voss", 200, 5, true
		);

		// Reduce the researcher's condition to simulate fatigue.
		researcher.adjustStaffCondition(-40);

		// Record the researcher's original condition.
		const int condition_before =
			researcher.getStaffCondition();

		// Exercise the MedicalOfficer's assigned duty while
		// suppressing gameplay output.
		{
			TestingUtilities::ScopedOutputCapture capture;
			medical_officer.performDuty();
		}

		// Treat the researcher.
		medical_officer.treatStaff(researcher);

		// Verify the expected condition increase.
		bool test_passed = researcher.getStaffCondition()
			== condition_before + medical_officer.getSkillLevel();

		TestingUtilities::recordTestResult(
			test_passed,
			"Medical Treatment",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Condition",
			condition_before,
			researcher.getStaffCondition()
		);

		std::cout << '\n';


		// --------------------------------------------------
		// MEDICAL CONDITION CAP
		// Verify that medical treatment cannot increase
		// employee condition beyond 100%.
		// --------------------------------------------------

		// Create a separate MedicalOfficer and Technician.
		MedicalOfficer cap_medical_officer(
			"Dr. Sarah Chen", 250, 20, true
		);

		Technician technician(
			"Morgan Hale", 150, 8, true
		);

		// Set the Technician's condition to 95.
		technician.adjustStaffCondition(-5);

		// Capture condition immediately before treatment.
		const int cap_condition_before =
			technician.getStaffCondition();

		// Treat the Technician.
		cap_medical_officer.treatStaff(technician);

		// Verify that condition does not exceed 100.
		test_passed = technician.getStaffCondition() == 100;

		TestingUtilities::recordTestResult(
			test_passed,
			"Medical Condition Cap",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Condition",
			cap_condition_before,
			technician.getStaffCondition()
		);
	}


	// ============================================================
	//                  MISSION SPECIALIST TESTS
	// ============================================================


	void testMissionSpecialist(TestResults& results)
	{
		// Display the standardized test suite heading.
		TestingUtilities::displayTestSuiteHeader(
			"MISSION SPECIALIST TESTS"
		);

		// Create a Mission Specialist with skill level 12.
		MissionSpecialist specialist(
			"Field Operative", 300, 12, true
		);


		// --------------------------------------------------
		// INITIAL MISSION PROFICIENCY
		// Verify proficiency is derived from skill level.
		// --------------------------------------------------

		TestingUtilities::recordTestResult(
			specialist.getMissionProficiency() == 62,
			"Mission Specialist Calculated Proficiency",
			results
		);

		TestingUtilities::displayNumericDiagnostic(
			"Skill Level",
			specialist.getSkillLevel()
		);

		TestingUtilities::displayNumericDiagnostic(
			"Calculated Proficiency",
			specialist.getMissionProficiency()
		);

		std::cout << '\n';


		// --------------------------------------------------
		// HIGHER SKILL PROFICIENCY
		// Verify that higher skill produces higher proficiency.
		// --------------------------------------------------

		MissionSpecialist advancedSpecialist(
			"Advanced Operative", 300, 15, true
		);

		TestingUtilities::recordTestResult(
			advancedSpecialist.getMissionProficiency() == 76
			&& advancedSpecialist.getMissionProficiency()
		> specialist.getMissionProficiency(),
			"Mission Specialist Higher Skill Proficiency",
			results
		);

		TestingUtilities::displayNumericDiagnostic(
			"Skill Level",
			advancedSpecialist.getSkillLevel()
		);

		TestingUtilities::displayNumericDiagnostic(
			"Calculated Proficiency",
			advancedSpecialist.getMissionProficiency()
		);

		std::cout << '\n';


		// --------------------------------------------------
		// LOWER SKILL PROFICIENCY
		// Verify that lower skill produces lower proficiency.
		// --------------------------------------------------

		MissionSpecialist juniorSpecialist(
			"Junior Operative", 300, 5, true
		);

		TestingUtilities::recordTestResult(
			juniorSpecialist.getMissionProficiency() == 29
			&& juniorSpecialist.getMissionProficiency()
			< specialist.getMissionProficiency(),
			"Mission Specialist Lower Skill Proficiency",
			results
		);

		TestingUtilities::displayNumericDiagnostic(
			"Skill Level",
			juniorSpecialist.getSkillLevel()
		);

		TestingUtilities::displayNumericDiagnostic(
			"Calculated Proficiency",
			juniorSpecialist.getMissionProficiency()
		);

		std::cout << '\n';


		// --------------------------------------------------
		// MAXIMUM PROFICIENCY LIMIT
		// Verify that maximum skill produces 100% proficiency.
		// --------------------------------------------------

		MissionSpecialist maximumSpecialist(
			"Maximum Skill Operative",
			300,
			Staff::MAX_SKILL_LEVEL,
			true
		);

		TestingUtilities::recordTestResult(
			maximumSpecialist.getMissionProficiency() == 100,
			"Mission Specialist Maximum Proficiency Limit",
			results
		);

		TestingUtilities::displayNumericDiagnostic(
			"Skill Level",
			maximumSpecialist.getSkillLevel()
		);

		TestingUtilities::displayNumericDiagnostic(
			"Maximum Proficiency",
			maximumSpecialist.getMissionProficiency()
		);

		std::cout << '\n';


		// --------------------------------------------------
		// MINIMUM PROFICIENCY LIMIT
		// Verify that minimum skill produces 10% proficiency.
		// --------------------------------------------------

		MissionSpecialist minimumSpecialist(
			"Minimum Skill Operative",
			300,
			Staff::MIN_SKILL_LEVEL,
			true
		);

		TestingUtilities::recordTestResult(
			minimumSpecialist.getMissionProficiency() == 10,
			"Mission Specialist Minimum Proficiency Limit",
			results
		);

		TestingUtilities::displayNumericDiagnostic(
			"Skill Level",
			minimumSpecialist.getSkillLevel()
		);

		TestingUtilities::displayNumericDiagnostic(
			"Minimum Proficiency",
			minimumSpecialist.getMissionProficiency()
		);

		std::cout << '\n';


		// --------------------------------------------------
		// UPPER SKILL BOUNDARY
		// Verify that excessive skill cannot produce
		// proficiency above 100%.
		// --------------------------------------------------

		MissionSpecialist excessiveSpecialist(
			"Upper Boundary Operative", 300, 100, true
		);

		TestingUtilities::recordTestResult(
			excessiveSpecialist.getSkillLevel()
			== Staff::MAX_SKILL_LEVEL
			&& excessiveSpecialist.getMissionProficiency() == 100,
			"Mission Specialist Upper Skill Boundary",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Skill Level",
			100,
			excessiveSpecialist.getSkillLevel()
		);

		TestingUtilities::displayNumericDiagnostic(
			"Calculated Proficiency",
			excessiveSpecialist.getMissionProficiency()
		);

		std::cout << '\n';


		// --------------------------------------------------
		// LOWER SKILL BOUNDARY
		// Verify that insufficient skill cannot produce
		// proficiency below 10%.
		// --------------------------------------------------

		MissionSpecialist insufficientSpecialist(
			"Lower Boundary Operative", 300, -10, true
		);

		TestingUtilities::recordTestResult(
			insufficientSpecialist.getSkillLevel()
			== Staff::MIN_SKILL_LEVEL
			&& insufficientSpecialist.getMissionProficiency() == 10,
			"Mission Specialist Lower Skill Boundary",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Skill Level",
			-10,
			insufficientSpecialist.getSkillLevel()
		);

		TestingUtilities::displayNumericDiagnostic(
			"Calculated Proficiency",
			insufficientSpecialist.getMissionProficiency()
		);

		std::cout << '\n';


		// --------------------------------------------------
		// POLYMORPHIC CONSTRUCTION
		// Verify construction through a base-class pointer.
		// --------------------------------------------------

		std::unique_ptr<Staff> polymorphicSpecialist =
			std::make_unique<MissionSpecialist>(
				"Test Operative", 300, 10, true
			);

		const bool construction_success =
			polymorphicSpecialist != nullptr;

		TestingUtilities::recordTestResult(
			construction_success,
			"Mission Specialist Polymorphic Construction",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Construction Successful",
			construction_success
		);

		std::cout << '\n';


		// --------------------------------------------------
		// FIELD OPERATIONS DUTY
		// Verify the Mission Specialist's assigned duty.
		// --------------------------------------------------

		// Store the captured field operations output.
		std::string dutyOutput;

		// Capture gameplay output without displaying it.
		{
			TestingUtilities::ScopedOutputCapture capture;

			specialist.performDuty();

			dutyOutput = capture.getOutput();
		}

		// Verify that the expected duty message was generated.
		const bool duty_verified =
			dutyOutput.find("preparing for field operations")
			!= std::string::npos;

		TestingUtilities::recordTestResult(
			duty_verified,
			"Mission Specialist Field Operations Duty",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Duty Output Verified",
			duty_verified
		);
	}



	// ============================================================
	//                STAFF SKILL GENERATION TESTS
	// ============================================================

	// Test baseline staff skill generation.
	void Testing::testStaffSkillGeneration(TestResults& results)
	{
		// Display the standardized test suite heading.
		TestingUtilities::displayTestSuiteHeader(
			"STAFF SKILL GENERATION TESTS"
		);

		Facility testFacility;

		// Define the available staff specializations.
		const int specializations[] = { 1, 2, 3, 4, 5, 6 };

		const std::string specializationNames[] =
		{
			"Researcher",
			"Technician",
			"Containment Specialist",
			"Security Officer",
			"Medical Officer",
			"Mission Specialist"
		};

		// Define the number of simulations per specialization.
		constexpr int SIMULATION_COUNT = 1000;

		// Test each staff specialization.
		for (int i = 0; i < 6; i++)
		{
			bool testPassed = true;

			// Generate and verify randomized skill values.
			for (int roll = 0; roll < SIMULATION_COUNT; roll++)
			{
				int skill = StaffSkillGenerator::generateSkill(
					testFacility,
					specializations[i]
				);

				// Record the completed simulation.
				results.scenario_simulations++;

				// Verify the baseline skill range.
				if (skill < 3 || skill > 8)
				{
					testPassed = false;
					break;
				}
			}

			// Record the specialization test result.
			TestingUtilities::recordTestResult(
				testPassed,
				specializationNames[i] + " Baseline Skill Generation",
				results
			);
		}
	}


	// ============================================================
	//                    MISSION OUTCOME TESTS
	// ============================================================

	// Test randomized mission outcomes and proficiency bonuses.
	void testMissionOutcomes(TestResults& results)
	{
		// Display the standardized test suite heading.
		TestingUtilities::displayTestSuiteHeader(
			"MISSION OUTCOME TESTS"
		);

		// Initialize the test mission.
		Mission testMission(
			1,
			"Probability Test",
			"Testing randomized mission outcomes.",
			"Test Sector",
			1,
			1,
			100,
			10,
			5
		);

		// Track the occurrence of each possible mission outcome.
		int successCount = 0;
		int partialSuccessCount = 0;
		int failureCount = 0;
		int criticalIncidentCount = 0;

		// Define the number of simulations per scenario.
		constexpr int simulationCount = 10000;

		// Record the total number of scenario simulations.
		results.scenario_simulations += simulationCount * 2;

		// ==================================================
		// BASELINE MISSION OUTCOME DISTRIBUTION
		// ==================================================

		// Test outcomes without Mission Specialist proficiency.
		for (int i = 0; i < simulationCount; i++)
		{
			testMission.calculateOutcome(0);

			switch (testMission.getOutcome())
			{
			case MissionOutcome::Success:
				successCount++;
				break;

			case MissionOutcome::PartialSuccess:
				partialSuccessCount++;
				break;

			case MissionOutcome::Failure:
				failureCount++;
				break;

			case MissionOutcome::CriticalIncident:
				criticalIncidentCount++;
				break;

			case MissionOutcome::Pending:
				break;
			}
		}

		// Verify all four outcomes can occur.
		TestingUtilities::recordTestResult(
			successCount > 0 &&
			partialSuccessCount > 0 &&
			failureCount > 0 &&
			criticalIncidentCount > 0,
			"All Four Mission Outcomes Possible",
			results
		);

		// Verify the approximate probability distributions.
		TestingUtilities::recordTestResult(
			successCount >= 2000 && successCount <= 3000,
			"Mission Success Probability Distribution",
			results
		);

		TestingUtilities::recordTestResult(
			partialSuccessCount >= 4000 && partialSuccessCount <= 5000,
			"Partial Success Probability Distribution",
			results
		);

		TestingUtilities::recordTestResult(
			failureCount >= 1700 && failureCount <= 2700,
			"Mission Failure Probability Distribution",
			results
		);

		TestingUtilities::recordTestResult(
			criticalIncidentCount >= 400 && criticalIncidentCount <= 1200,
			"Critical Incident Probability Distribution",
			results
		);


		// ==================================================
		// MISSION SPECIALIST PROFICIENCY BONUS
		// ==================================================

		// Track successful outcomes with maximum proficiency.
		int improvedSuccessCount = 0;

		// Test the effect of maximum Mission Specialist proficiency.
		for (int i = 0; i < simulationCount; i++)
		{
			testMission.calculateOutcome(100);

			if (testMission.getOutcome() == MissionOutcome::Success)
			{
				improvedSuccessCount++;
			}
		}

		// Verify the expected proficiency success bonus.
		TestingUtilities::recordTestResult(
			improvedSuccessCount >= 3500 &&
			improvedSuccessCount <= 4500,
			"Mission Specialist Proficiency Success Bonus",
			results
		);
	}


	// ============================================================
	// Mission Discovery Configuration Tests
	// ============================================================

	void testMissionDiscoveryConfiguration(TestResults& results)
	{
		TestingUtilities::displayTestSuiteHeader(
			"MISSION DISCOVERY CONFIGURATION TESTS"
		);

		// ================= Default Configuration =================

		// Construct a mission using the original constructor format.
		Mission defaultMission(
			1,
			"Default Configuration Test",
			"Verify default discovery configuration.",
			"Test Sector",
			2, 3, 250, 40
		);

		// Verify backward compatibility with default difficulty.
		TestingUtilities::recordTestResult(
			defaultMission.getDifficulty() == 1,
			"Default Mission Difficulty Preserved",
			results
		);

		// Verify default successful mission discovery probability.
		TestingUtilities::recordTestResult(
			defaultMission.getDiscoveryReward().successChance == 0,
			"Default Success Discovery Probability",
			results
		);

		// Verify default partial success discovery probability.
		TestingUtilities::recordTestResult(
			defaultMission.getDiscoveryReward().partialSuccessChance == 0,
			"Default Partial Success Discovery Probability",
			results
		);

		// Construct a mission using an explicit difficulty.
		Mission explicitDifficultyMission(
			2,
			"Explicit Difficulty Test",
			"Verify existing constructor compatibility.",
			"Test Sector",
			2, 3, 250, 40, 4
		);

		TestingUtilities::recordTestResult(
			explicitDifficultyMission.getDifficulty() == 4,
			"Explicit Mission Difficulty Preserved",
			results
		);

		TestingUtilities::recordTestResult(
			explicitDifficultyMission.getDiscoveryReward().successChance == 0 &&
			explicitDifficultyMission.getDiscoveryReward().partialSuccessChance == 0,
			"Explicit Difficulty Preserves Default Discovery Configuration",
			results
		);

		// ================= Custom Configuration ==================

		// Construct a mission with custom discovery probabilities.
		Mission configuredMission(
			3,
			"Custom Configuration Test",
			"Verify custom discovery probabilities.",
			"Test Sector",
			3, 5, 500, 100, 3,
			DiscoveryRewardConfig{ 75, 35 }
		);

		TestingUtilities::recordTestResult(
			configuredMission.getDiscoveryReward().successChance == 75,
			"Custom Success Discovery Probability",
			results
		);

		TestingUtilities::recordTestResult(
			configuredMission.getDiscoveryReward().partialSuccessChance == 35,
			"Custom Partial Success Discovery Probability",
			results
		);

		// Verify that existing mission rewards remain unchanged.
		TestingUtilities::recordTestResult(
			configuredMission.getCreditReward() == 500,
			"Discovery Configuration Preserves Credit Reward",
			results
		);

		TestingUtilities::recordTestResult(
			configuredMission.getResearchReward() == 100,
			"Discovery Configuration Preserves Research Reward",
			results
		);

		// Verify that existing mission requirements remain unchanged.
		TestingUtilities::recordTestResult(
			configuredMission.getRequiredStaff() == 3 &&
			configuredMission.getDuration() == 5 &&
			configuredMission.getDifficulty() == 3,
			"Discovery Configuration Preserves Mission Requirements",
			results
		);

		// Verify that the initial mission lifecycle remains unchanged.
		TestingUtilities::recordTestResult(
			!configuredMission.getIsActive() &&
			!configuredMission.getIsCompleted() &&
			configuredMission.getDaysRemaining() == 5 &&
			configuredMission.getOutcome() == MissionOutcome::Pending,
			"Discovery Configuration Preserves Initial Mission State",
			results
		);

		// ================= Probability Boundaries ===============

		// Construct a mission with probabilities below zero.
		Mission negativeProbabilityMission(
			4,
			"Negative Probability Test",
			"Verify minimum probability enforcement.",
			"Test Sector",
			2, 3, 250, 40, 2,
			DiscoveryRewardConfig{ -25, -10 }
		);

		TestingUtilities::recordTestResult(
			negativeProbabilityMission.getDiscoveryReward().successChance == 0,
			"Negative Success Probability Clamped",
			results
		);

		TestingUtilities::recordTestResult(
			negativeProbabilityMission.getDiscoveryReward().partialSuccessChance == 0,
			"Negative Partial Success Probability Clamped",
			results
		);

		// Construct a mission with probabilities above 100.
		Mission excessiveProbabilityMission(
			5,
			"Excessive Probability Test",
			"Verify maximum probability enforcement.",
			"Test Sector",
			2, 3, 250, 40, 2,
			DiscoveryRewardConfig{ 150, 125 }
		);

		TestingUtilities::recordTestResult(
			excessiveProbabilityMission.getDiscoveryReward().successChance == 100,
			"Excessive Success Probability Clamped",
			results
		);

		TestingUtilities::recordTestResult(
			excessiveProbabilityMission.getDiscoveryReward().partialSuccessChance == 100,
			"Excessive Partial Success Probability Clamped",
			results
		);

		// Verify that exact probability boundaries are preserved.
		Mission boundaryMission(
			6,
			"Boundary Probability Test",
			"Verify exact probability boundaries.",
			"Test Sector",
			2, 3, 250, 40, 2,
			DiscoveryRewardConfig{ 100, 0 }
		);

		TestingUtilities::recordTestResult(
			boundaryMission.getDiscoveryReward().successChance == 100 &&
			boundaryMission.getDiscoveryReward().partialSuccessChance == 0,
			"Exact Probability Boundaries Preserved",
			results
		);

		// Verify that probabilities are validated independently.
		Mission mixedProbabilityMission(
			7,
			"Mixed Probability Test",
			"Verify independent probability enforcement.",
			"Test Sector",
			2, 3, 250, 40, 2,
			DiscoveryRewardConfig{ -20, 150 }
		);

		TestingUtilities::recordTestResult(
			mixedProbabilityMission.getDiscoveryReward().successChance == 0 &&
			mixedProbabilityMission.getDiscoveryReward().partialSuccessChance == 100,
			"Discovery Probabilities Independently Clamped",
			results
		);

		// Verify that partial success may have a higher discovery chance.
		Mission unusualProbabilityMission(
			8,
			"Unusual Probability Test",
			"Verify independent discovery configuration.",
			"Test Sector",
			2, 3, 250, 40, 2,
			DiscoveryRewardConfig{ 50, 90 }
		);

		TestingUtilities::recordTestResult(
			unusualProbabilityMission.getDiscoveryReward().successChance == 50 &&
			unusualProbabilityMission.getDiscoveryReward().partialSuccessChance == 90,
			"Independent Probability Ordering Preserved",
			results
		);

		// ================= Independent Configuration ============

		// Establish an externally owned discovery configuration.
		DiscoveryRewardConfig externalConfiguration{ 80, 40 };

		// Construct a mission using the external configuration.
		Mission independentMission(
			9,
			"Independent Configuration Test",
			"Verify independent configuration ownership.",
			"Test Sector",
			2, 3, 250, 40, 2,
			externalConfiguration
		);

		// Modify the original external configuration.
		externalConfiguration.successChance = 10;
		externalConfiguration.partialSuccessChance = 5;

		// Verify that the mission retains its original configuration.
		TestingUtilities::recordTestResult(
			independentMission.getDiscoveryReward().successChance == 80 &&
			independentMission.getDiscoveryReward().partialSuccessChance == 40,
			"Mission Owns Independent Discovery Configuration",
			results
		);

		// Verify that separate missions retain separate configurations.
		TestingUtilities::recordTestResult(
			configuredMission.getDiscoveryReward().successChance == 75 &&
			configuredMission.getDiscoveryReward().partialSuccessChance == 35 &&
			independentMission.getDiscoveryReward().successChance == 80 &&
			independentMission.getDiscoveryReward().partialSuccessChance == 40,
			"Separate Missions Preserve Independent Configurations",
			results
		);

		// ================= Read-Only Configuration Access =======

		// Verify the getter returns a constant reference.
		TestingUtilities::recordTestResult(
			std::is_same<
			decltype(
				std::declval<const Mission&>().getDiscoveryReward()
				),
			const DiscoveryRewardConfig&
			>::value,
			"Discovery Configuration Getter Returns Constant Reference",
			results
		);
	}


	// Test discovery configurations in the production mission catalog.
	void testMissionCatalogDiscoveryConfiguration(
		TestResults& results
	)
	{
		// Display the standardized test suite heading.
		TestingUtilities::displayTestSuiteHeader(
			"MISSION CATALOG DISCOVERY CONFIGURATION TESTS"
		);

		// Construct the production mission database.
		MissionDatabase database;

		// Retrieve the complete mission catalog.
		const std::vector<Mission>& missions =
			database.getMissions();

		// Verify the expected mission catalog size.
		TestingUtilities::recordTestResult(
			missions.size() == 20,
			"Mission Catalog Contains 20 Missions",
			results
		);

		// Define the approved discovery configurations.
		struct ExpectedMissionDiscovery
		{
			int missionID;
			int successChance;
			int partialSuccessChance;
		};

		const ExpectedMissionDiscovery expectedConfigurations[] =
		{
			{ 1,  75, 40 },
			{ 2,  75, 40 },
			{ 3,  25, 10 },
			{ 4,  90, 50 },
			{ 5,  75, 40 },
			{ 6,  50, 25 },
			{ 7,  90, 50 },
			{ 8,  50, 25 },
			{ 9,  90, 50 },
			{ 10, 75, 40 },
			{ 11, 50, 25 },
			{ 12,  0,  0 },
			{ 13, 100, 50 },
			{ 14, 75, 40 },
			{ 15, 90, 50 },
			{ 16, 90, 50 },
			{ 17, 50, 25 },
			{ 18, 90, 50 },
			{ 19, 75, 40 },
			{ 20, 25, 10 }
		};

		// Verify every approved mission configuration.
		for (const ExpectedMissionDiscovery& expected :
			expectedConfigurations)
		{
			const Mission* mission =
				database.getMissionByID(expected.missionID);

			const bool configurationValid =
				mission != nullptr &&
				mission->getDiscoveryReward().successChance ==
				expected.successChance &&
				mission->getDiscoveryReward().partialSuccessChance ==
				expected.partialSuccessChance;

			TestingUtilities::recordTestResult(
				configurationValid,
				"Mission " +
				std::to_string(expected.missionID) +
				" Discovery Configuration",
				results
			);
		}

		// Track the number of discovery-enabled missions.
		int enabledMissionCount = 0;
		int disabledMissionCount = 0;

		// Track the validity of all configured probabilities.
		bool allProbabilitiesValid = true;

		// Examine every mission in the production catalog.
		for (const Mission& mission : missions)
		{
			const DiscoveryRewardConfig& config =
				mission.getDiscoveryReward();

			// Verify that both probabilities are within range.
			if (config.successChance < 0 ||
				config.successChance > 100 ||
				config.partialSuccessChance < 0 ||
				config.partialSuccessChance > 100)
			{
				allProbabilitiesValid = false;
			}

			// Determine whether anomaly discovery is enabled.
			if (config.successChance > 0 ||
				config.partialSuccessChance > 0)
			{
				++enabledMissionCount;
			}
			else
			{
				++disabledMissionCount;
			}
		}

		// Verify the number of discovery-enabled missions.
		TestingUtilities::recordTestResult(
			enabledMissionCount == 19,
			"19 Discovery-Enabled Missions",
			results
		);

		// Verify the number of discovery-disabled missions.
		TestingUtilities::recordTestResult(
			disabledMissionCount == 1,
			"One Discovery-Disabled Mission",
			results
		);

		// Verify all discovery probability boundaries.
		TestingUtilities::recordTestResult(
			allProbabilitiesValid,
			"All Mission Discovery Probabilities Valid",
			results
		);

		// Verify that an invalid mission ID is rejected.
		TestingUtilities::recordTestResult(
			database.getMissionByID(21) == nullptr,
			"Invalid Mission ID Rejected",
			results
		);
	}


	// ============================================================
	//                     RUN ALL TESTS IN MAIN
	// ============================================================

	// Execute all automated test suites and return their results.
	TestResults runAllTests()
	{
		// Initialize the centralized test results.
		TestResults results;

		// ================= Facility System Tests =================

		TestingUtilities::executeTestSuite(testAnomalyMaintenance, results);
		TestingUtilities::executeTestSuite(testAnomalyStabilityDecay, results);
		TestingUtilities::executeTestSuite(testAnomalyRegistration, results);
		TestingUtilities::executeTestSuite(testAnomalyCatalog, results);
		TestingUtilities::executeTestSuite(testAnomalyDiscovery, results);
		TestingUtilities::executeTestSuite(testResearchSystem, results);
		TestingUtilities::executeTestSuite(testStaffRoster, results);

		// ================= Staff Specialization Tests ============

		TestingUtilities::executeTestSuite(testResearcher, results);
		TestingUtilities::executeTestSuite(testTechnician, results);
		TestingUtilities::executeTestSuite(testContainmentSpecialist, results);
		TestingUtilities::executeTestSuite(testSecurityOfficer, results);
		TestingUtilities::executeTestSuite(testMedicalOfficer, results);
		TestingUtilities::executeTestSuite(testMissionSpecialist, results);

		// ================= Staff Generation Tests ================

		TestingUtilities::executeTestSuite(testStaffSkillGeneration, results);

		// ================= Mission Outcome Tests =================

		TestingUtilities::executeTestSuite(testMissionOutcomes, results);
		TestingUtilities::executeTestSuite(
			testMissionDiscoveryConfiguration,
			results
		);
		TestingUtilities::executeTestSuite(
			testMissionCatalogDiscoveryConfiguration,
			results
		);

		// ================= Department Construction Tests =========

		TestingUtilities::executeTestSuite(testDepartmentConstruction, results);
		TestingUtilities::executeTestSuite(testDepartmentStartResults, results);

		// Return the accumulated test results.
		return results;
	}
}