
// ======================== Includes ==========================

// Project dependencies.
#include "Testing.h"
#include "Mission.h"
#include "Facility.h"
#include "Anomaly.h"
#include "AnomalyDatabase.h"
#include "Researcher.h"
#include "Technician.h"
#include "ContainmentSpecialist.h"
#include "SecurityOfficer.h"
#include "MedicalOfficer.h"
#include "MissionSpecialist.h"
#include "Game.h"
#include "Helper.h"
#include "StaffSkillGenerator.h"

// Standard library dependencies.
#include <iostream>
#include <memory>
#include <sstream>
#include <streambuf>
#include <string>
#include <utility>

namespace Testing
{
	// ============================================================
	//                     TEST RESULT UTILITY
	// ============================================================

	// Records test results, updates counters, and displays the result.
	void recordTestResult(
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
			<< Helper::PEACH << (test_passed ? "PASS" : "FAIL") << Helper::RESET << '\n';
	}

	// ============================================================
	//                  CORE FACILITY SYSTEM TESTS
	// ============================================================

	void testAnomalyMaintenance(int& tests_passed, int& tests_failed)
	{
		
		std::cout << "\n==================" << Helper::TANGERINE << " ANOMALY MAINTENANCE TESTS " << Helper::RESET << "======\n";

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

		bool maintenance_success = facility.performAnomalyMaintenance(2, 25);

		test_passed = maintenance_success
			&& anomaly != nullptr
			&& facility.getCredits() == credits_before - 50
			&& facility.getPower() == power_before - 10
			&& anomaly->getStability() == stability_before + 25;

		recordTestResult(
			test_passed,
			"Successful Maintenance",
			tests_passed,
			tests_failed
		);

		std::cout << "Maintenance Successful: "
			<< maintenance_success << '\n';

		std::cout << "Credits: "
			<< credits_before << " -> " << facility.getCredits() << '\n';

		std::cout << "Power: "
			<< power_before << " -> " << facility.getPower() << '\n';

		if (anomaly != nullptr)
		{
			std::cout << "Anomaly Stability: "
				<< stability_before << " -> "
				<< anomaly->getStability() << '\n';
		}



		// --------------------------------------------------
		// INSUFFICIENT CREDITS
		// Verify that maintenance fails when the Facility
		// cannot afford it, without changing any resources
		// or anomaly stability.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- INSUFFICIENT CREDITS TEST ---\n" << Helper::RESET;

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

		recordTestResult(
			test_passed,
			"Insufficient Credits",
			tests_passed,
			tests_failed
		);

		std::cout << "Maintenance Successful: "
			<< poor_maintenance_success << '\n';

		std::cout << "Credits: "
			<< poor_credits_before << " -> "
			<< poor_facility.getCredits() << '\n';

		std::cout << "Power: "
			<< poor_power_before << " -> "
			<< poor_facility.getPower() << '\n';

		if (poor_anomaly != nullptr)
		{
			std::cout << "Anomaly Stability: "
				<< poor_stability_before << " -> "
				<< poor_anomaly->getStability() << '\n';
		}




		// --------------------------------------------------
		// INSUFFICIENT POWER
		// Verify that maintenance fails when the Facility
		// lacks sufficient power, preserving all values.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- INSUFFICIENT POWER TEST ---\n" << Helper::RESET;

		Facility low_power_facility;

		// Reduce available power below the maintenance cost.
		low_power_facility.adjustPower(-95);

		Anomaly* low_power_anomaly =
			low_power_facility.findAnomalyById(2);

		int low_power_credits_before = low_power_facility.getCredits();
		int low_power_before = low_power_facility.getPower();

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

		recordTestResult(
			test_passed,
			"Insufficient Power",
			tests_passed,
			tests_failed
		);

		std::cout << "Maintenance Successful: "
			<< low_power_maintenance_success << '\n';

		std::cout << "Credits: "
			<< low_power_credits_before << " -> "
			<< low_power_facility.getCredits() << '\n';

		std::cout << "Power: "
			<< low_power_before << " -> "
			<< low_power_facility.getPower() << '\n';

		if (low_power_anomaly != nullptr)
		{
			std::cout << "Anomaly Stability: "
				<< low_power_stability_before << " -> "
				<< low_power_anomaly->getStability() << '\n';
		}



		// --------------------------------------------------
		// INVALID ANOMALY ID
		// Verify that maintenance fails when the requested
		// anomaly does not exist, preserving all values.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- INVALID ANOMALY ID TEST ---\n" << Helper::RESET;

		Facility invalid_facility;

		// Retrieve a valid anomaly to verify that it remains unchanged.
		Anomaly* invalid_anomaly = invalid_facility.findAnomalyById(2);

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

		recordTestResult(
			test_passed,
			"Invalid Anomaly ID",
			tests_passed,
			tests_failed
		);

		std::cout << "Maintenance Successful: "
			<< invalid_maintenance_success << '\n';

		std::cout << "Credits: "
			<< invalid_credits_before << " -> "
			<< invalid_facility.getCredits() << '\n';

		std::cout << "Power: "
			<< invalid_power_before << " -> "
			<< invalid_facility.getPower() << '\n';

		if (invalid_anomaly != nullptr)
		{
			std::cout << "Anomaly Stability: "
				<< invalid_stability_before << " -> "
				<< invalid_anomaly->getStability() << '\n';
		}


		// --------------------------------------------------
		// STABILITY CAP
		// Verify that maintenance cannot increase anomaly
		// stability beyond 100, while still charging resources.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- STABILITY CAP TEST ---\n" << Helper::RESET;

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

		recordTestResult(
			test_passed,
			"Stability Cap",
			tests_passed,
			tests_failed
		);

		std::cout << "Maintenance Successful: "
			<< cap_maintenance_success << '\n';

		std::cout << "Credits: "
			<< cap_credits_before << " -> "
			<< cap_facility.getCredits() << '\n';

		std::cout << "Power: "
			<< cap_power_before << " -> "
			<< cap_facility.getPower() << '\n';

		if (cap_anomaly != nullptr)
		{
			std::cout << "Anomaly Stability: "
				<< cap_stability_before << " -> "
				<< cap_anomaly->getStability() << '\n';
		}



		// --------------------------------------------------
		// STABILITY FLOOR
		// Verify that anomaly stability cannot fall below 0.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- STABILITY FLOOR TEST ---\n" << Helper::RESET;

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

		recordTestResult(
			test_passed,
			"Stability Floor",
			tests_passed,
			tests_failed
		);

		if (floor_anomaly != nullptr)
		{
			std::cout << "Anomaly Stability: "
				<< floor_stability_before << " -> "
				<< floor_anomaly->getStability() << '\n';
		}

	}
    

	// ============================================================
	//                  ANOMALY REGISTRATION TESTS
	// ============================================================

	void testAnomalyRegistration(int& tests_passed, int& tests_failed)
	{
		std::cout << "\n=================" << Helper::TANGERINE << " ANOMALY REGISTRATION TESTS " << Helper::RESET << "======\n";

		bool test_passed = false;

		// --------------------------------------------------
		// SUCCESSFUL ANOMALY REGISTRATION
		// Verify that a new anomaly can be added to the Facility.
		// --------------------------------------------------

		Facility facility;

		Anomaly new_anomaly(8, "Asphodel", "A mysterious woman discovered inside the facility's oldest terminal, dealing cards from a unique 78-card ASCII deck. Her readings always come true within 72 hours, and none have been favorable. She never speaks. The final card in every reading remains face-down, and researchers who have attempted to reveal it can no longer explain what they saw.", 75);

		bool registration_success = facility.addAnomaly(new_anomaly);

		Anomaly* registered_anomaly = facility.findAnomalyById(8);

		test_passed = registration_success
			&& registered_anomaly != nullptr
			&& registered_anomaly->getAnomalyName() == "Asphodel"
			&& registered_anomaly->getStability() == 75;

		recordTestResult(
			test_passed,
			"Successful Anomaly Registration",
			tests_passed,
			tests_failed
		);

		std::cout << "Registration Successful: "
			<< registration_success << '\n';

		std::cout << "Anomaly Found: "
			<< (registered_anomaly != nullptr) << '\n';


		// --------------------------------------------------
		// DUPLICATE ANOMALY ID
		// Verify that an existing anomaly ID cannot be added again.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- DUPLICATE ANOMALY ID TEST ---\n" << Helper::RESET;

		Anomaly duplicate_anomaly(8, "Duplicate Asphodel", "A mysterious woman discovered inside the facility's oldest terminal, dealing cards from a unique 78-card ASCII deck. Her readings always come true within 72 hours, and none have been favorable. She never speaks. The final card in every reading remains face-down, and researchers who have attempted to reveal it can no longer explain what they saw.", 50);

		bool duplicate_success = facility.addAnomaly(duplicate_anomaly);

		registered_anomaly = facility.findAnomalyById(8);

		test_passed = !duplicate_success
			&& registered_anomaly != nullptr
			&& registered_anomaly->getAnomalyName() == "Asphodel"
			&& registered_anomaly->getStability() == 75;

		recordTestResult(
			test_passed,
			"Duplicate Anomaly ID",
			tests_passed,
			tests_failed
		);

		std::cout << "Duplicate Registration Successful: "
			<< duplicate_success << '\n';

		std::cout << "Original Anomaly Preserved: "
			<< (registered_anomaly != nullptr
				&& registered_anomaly->getAnomalyName() == "Asphodel")
			<< '\n';


		

	}

	// Test the master anomaly catalog.
	void testAnomalyCatalog(int& tests_passed, int& tests_failed)
	{
		std::cout << "\n======================" << Helper::TANGERINE << " ANOMALY CATALOG TESTS " << Helper::RESET << "======\n";

		AnomalyDatabase database;

		// Initialize the master catalog.
		database.initializeCatalog();

		// Verify catalog initialization.
		if (database.getCatalogSize() == 41)
		{
			tests_passed++;
			std::cout << Helper::EMERALD << "[PASS] Catalog initialization and size.\n" << Helper::RESET;
		}
		else
		{
			tests_failed++;
			std::cout << Helper::SCARLET << "[FAIL] Catalog initialization and size.\n" << Helper::RESET;
		}

		// Verify AX001 exists.
		if (database.containsAnomaly(1))
		{
			tests_passed++;
			std::cout << Helper::EMERALD << "[PASS] AX001 exists in catalog.\n" << Helper::RESET;
		}
		else
		{
			tests_failed++;
			std::cout << Helper::SCARLET << "[FAIL] AX001 exists in catalog.\n" << Helper::RESET;
		}

		// Verify AX000 exists in the master catalog.
		if (database.containsAnomaly(0))
		{
			tests_passed++;
			std::cout << Helper::EMERALD << "[PASS] AX000 exists in catalog.\n" << Helper::RESET;
		}
		else
		{
			tests_failed++;
			std::cout << Helper::SCARLET << "[FAIL] AX000 exists in catalog.\n" << Helper::RESET;
		}

		// Verify AX040 exists in the master catalog.
		if (database.containsAnomaly(40))
		{
			tests_passed++;
			std::cout << Helper::EMERALD << "[PASS] AX040 exists in catalog.\n" << Helper::RESET;
		}
		else
		{
			tests_failed++;
			std::cout << Helper::SCARLET << "[FAIL] AX040 exists in catalog.\n" << Helper::RESET;
		}

		// Verify anomaly descriptions can be retrieved.
		const Anomaly* anomaly = database.getAnomalyById(1);

		if (anomaly != nullptr &&
			!anomaly->getAnomalyDescription().empty())
		{
			tests_passed++;
			std::cout << Helper::EMERALD << "[PASS] Anomaly description retrieval.\n" << Helper::RESET;
		}
		else
		{
			tests_failed++;
			std::cout << Helper::SCARLET << "[FAIL] Anomaly description retrieval.\n" << Helper::RESET;
		}

		// Verify AX999 does not exist.
		if (!database.containsAnomaly(999))
		{
			tests_passed++;
			std::cout << Helper::EMERALD << "[PASS] Invalid anomaly ID rejected.\n" << Helper::RESET;
		}
		else
		{
			tests_failed++;
			std::cout << Helper::SCARLET << "[FAIL] Invalid anomaly ID rejected.\n" << Helper::RESET;
		}
	}


	// ============================================================
	//              ANOMALY STABILITY DECAY TESTS
	// ============================================================

	// Test daily anomaly stability decay across all status levels.
	void testAnomalyStabilityDecay(int& tests_passed, int& tests_failed)
	{
		std::cout << "\n=================="
			<< Helper::TANGERINE
			<< " ANOMALY STABILITY DECAY TESTS "
			<< Helper::RESET << "======\n";

		bool test_passed = false;

		// --------------------------------------------------
		// STABLE ANOMALY DECAY
		// Verify stable anomalies lose 1 stability point.
		// --------------------------------------------------

		Anomaly stable_anomaly(101, "Stable Test", "Test anomaly", 85);

		stable_anomaly.applyDailyStabilityDecay();

		test_passed = stable_anomaly.getStability() == 84;

		recordTestResult(
			test_passed,
			"Stable Anomaly Decay",
			tests_passed,
			tests_failed
		);

		// --------------------------------------------------
		// UNSTABLE ANOMALY DECAY
		// Verify unstable anomalies lose 3 stability points.
		// --------------------------------------------------

		Anomaly unstable_anomaly(102, "Unstable Test", "Test anomaly", 50);

		unstable_anomaly.applyDailyStabilityDecay();

		test_passed = unstable_anomaly.getStability() == 47;

		recordTestResult(
			test_passed,
			"Unstable Anomaly Decay",
			tests_passed,
			tests_failed
		);

		// --------------------------------------------------
		// CRITICAL ANOMALY DECAY
		// Verify critical anomalies lose 5 stability points.
		// --------------------------------------------------

		Anomaly critical_anomaly(103, "Critical Test", "Test anomaly", 20);

		critical_anomaly.applyDailyStabilityDecay();

		test_passed = critical_anomaly.getStability() == 15;

		recordTestResult(
			test_passed,
			"Critical Anomaly Decay",
			tests_passed,
			tests_failed
		);

		// --------------------------------------------------
		// STATUS TRANSITION
		// Verify stability of 31 enters Critical after decay.
		// --------------------------------------------------

		Anomaly transition_anomaly(104, "Transition Test", "Test anomaly", 31);

		transition_anomaly.applyDailyStabilityDecay();

		test_passed = transition_anomaly.getStability() == 28
			&& transition_anomaly.getStatus() == "Critical";

		recordTestResult(
			test_passed,
			"Unstable to Critical Transition",
			tests_passed,
			tests_failed
		);

		// --------------------------------------------------
		// STABILITY FLOOR
		// Verify stability cannot drop below zero.
		// --------------------------------------------------

		Anomaly floor_anomaly(105, "Floor Test", "Test anomaly", 1);

		floor_anomaly.applyDailyStabilityDecay();

		test_passed = floor_anomaly.getStability() == 0;

		recordTestResult(
			test_passed,
			"Stability Floor",
			tests_passed,
			tests_failed
		);

		// --------------------------------------------------
		// ZERO STABILITY
		// Verify anomalies at zero remain at zero.
		// --------------------------------------------------

		Anomaly zero_anomaly(106, "Zero Test", "Test anomaly", 0);

		zero_anomaly.applyDailyStabilityDecay();

		test_passed = zero_anomaly.getStability() == 0;

		recordTestResult(
			test_passed,
			"Zero Stability Preservation",
			tests_passed,
			tests_failed
		);

		// --------------------------------------------------
// DAILY ANOMALY STABILITY REPORT
// Verify daily decay records capture before-and-after
// stability values and updated anomaly status.
// --------------------------------------------------

		Facility report_facility;

		report_facility.advanceDay();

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

		recordTestResult(
			test_passed,
			"Daily Anomaly Stability Report",
			tests_passed,
			tests_failed
		);
	}


	// ============================================================
	//                     RESEARCH SYSTEM TESTS
	// ============================================================

	void testResearchSystem(int& tests_passed, int& tests_failed)
	{
		
		std::cout << "\n======================" << Helper::TANGERINE << " RESEARCH SYSTEM TESTS " << Helper::RESET << "======\n";

		// Create a Facility to test the shared research point pool.
		Facility research_facility;

		bool test_passed = false;

		// --------------------------------------------------
		// INITIAL RESEARCH BALANCE
		// Verify that a newly created Facility starts with 0 research points.
		// --------------------------------------------------

		test_passed = research_facility.getResearchPoints() == 0;

		recordTestResult(
			test_passed,
			"Initial Research Balance",
			tests_passed,
			tests_failed
		);

		std::cout << "Initial Research Points: "
			<< research_facility.getResearchPoints() << '\n';


		// --------------------------------------------------
		// ADD RESEARCH POINTS
		// Verify that valid research contributions increase the balance.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- ADD RESEARCH POINTS TEST ---\n" << Helper::RESET;

		research_facility.addResearchPoints(50);

		test_passed = research_facility.getResearchPoints() == 50;

		recordTestResult(
			test_passed,
			"Add Research Points",
			tests_passed,
			tests_failed
		);

		std::cout << "Research Points After Addition: "
			<< research_facility.getResearchPoints() << '\n';


		// --------------------------------------------------
		// INVALID RESEARCH CONTRIBUTIONS
		// Verify that zero and negative contributions are rejected.
		// The existing balance should remain unchanged.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- INVALID RESEARCH CONTRIBUTION TEST ---\n" << Helper::RESET;

		research_facility.addResearchPoints(0);
		research_facility.addResearchPoints(-20);

		test_passed = research_facility.getResearchPoints() == 50;

		recordTestResult(
			test_passed,
			"Invalid Research Contributions",
			tests_passed,
			tests_failed
		);

		std::cout << "Research Points After Invalid Contributions: "
			<< research_facility.getResearchPoints() << '\n';


		// --------------------------------------------------
		// SPEND RESEARCH POINTS
		// Verify that a valid purchase deducts the correct amount.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- SPEND RESEARCH POINTS TEST ---\n" << Helper::RESET;

		test_passed = research_facility.spendResearchPoints(20)
			&& research_facility.getResearchPoints() == 30;

		recordTestResult(
			test_passed,
			"Spend Research Points",
			tests_passed,
			tests_failed
		);

		std::cout << "Research Points After Spending: "
			<< research_facility.getResearchPoints() << '\n';


		// --------------------------------------------------
		// INSUFFICIENT RESEARCH POINTS
		// Verify that spending more than the available balance fails.
		// The balance must remain unchanged.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- INSUFFICIENT RESEARCH POINTS TEST ---\n" << Helper::RESET; 

		test_passed = !research_facility.spendResearchPoints(40)
			&& research_facility.getResearchPoints() == 30;

		recordTestResult(
			test_passed,
			"Insufficient Research Points",
			tests_passed,
			tests_failed
		);

		std::cout << "Research Points After Failed Spending: "
			<< research_facility.getResearchPoints() << '\n';


		// --------------------------------------------------
		// INVALID RESEARCH SPENDING
		// Verify that zero and negative spending amounts are rejected.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- INVALID RESEARCH SPENDING TEST ---\n" << Helper::RESET;

		research_facility.spendResearchPoints(0);
		research_facility.spendResearchPoints(-10);

		test_passed = research_facility.getResearchPoints() == 30;

		recordTestResult(
			test_passed,
			"Invalid Research Spending",
			tests_passed,
			tests_failed
		);

		std::cout << "Research Points After Invalid Spending: "
			<< research_facility.getResearchPoints() << '\n';
	}


	// ============================================================
	//                       STAFF ROSTER TESTS
	// ============================================================

	void testStaffRoster(int& tests_passed, int& tests_failed)
	{
		
		std::cout << "\n=========================" << Helper::TANGERINE << " STAFF ROSTER TESTS " << Helper::RESET << "======\n";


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

		recordTestResult(
			test_passed,
			"Successful Staff Hiring",
			tests_passed,
			tests_failed
		);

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

		bool poor_hiring_success = poor_facility.hireStaff(
			std::make_unique<Researcher>(
				"Dr. Elias Reed", 200, 6, true
			)
		);

		test_passed = !poor_hiring_success
			&& poor_facility.getCredits() == poor_credits_before
			&& poor_facility.findStaffById(502) == nullptr;

		recordTestResult(
			test_passed,
			"Insufficient Hiring Credits",
			tests_passed,
			tests_failed
		);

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

		// --------------------------------------------------
		// DUPLICATE STAFF ID
		// Verify that the Facility rejects a second employee
		// with an ID that already exists in the roster.
		// --------------------------------------------------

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

		// Retrieve the original employee.
		Staff* original_staff =
			duplicate_facility.findStaffById(original_staff_id);

		// Create a copy with the same staff ID.
		auto duplicate_employee = std::make_unique<Researcher>(
			*static_cast<Researcher*>(original_staff)
		);

		int duplicate_credits_before = duplicate_facility.getCredits();

		// Attempt to hire the duplicate.
		bool duplicate_hiring_success = duplicate_facility.hireStaff(
			std::move(duplicate_employee)
		);

		// Verify that the original remains and the duplicate was rejected.
		test_passed = first_hiring_success
			&& !duplicate_hiring_success
			&& duplicate_facility.getCredits() == duplicate_credits_before
			&& duplicate_facility.getStaffCount() == 1
			&& duplicate_facility.findStaffById(original_staff_id) != nullptr
			&& duplicate_facility.findStaffById(original_staff_id)->getStaffName()
			== "Dr. Helena Voss";

		recordTestResult(
			test_passed,
			"Duplicate Staff ID",
			tests_passed,
			tests_failed
		);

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

		recordTestResult(
			test_passed,
			"Invalid Staff Pointer",
			tests_passed,
			tests_failed
		);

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

		recordTestResult(
			test_passed,
			"Successful Staff Dismissal",
			tests_passed,
			tests_failed
		);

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

		recordTestResult(
			test_passed,
			"Invalid Staff Dismissal",
			tests_passed,
			tests_failed
		);

		std::cout << "Existing Staff Still Found: "
			<< (invalid_dismissal_facility.findStaffById(existing_staff_id) != nullptr)
			<< '\n';

		// --------------------------------------------------
		// STAFF COUNT
		// Verify that the Facility accurately tracks the
		// number of employees in its roster.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- STAFF COUNT TEST ---\n" << Helper::RESET;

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

		// Verify the roster count increases after hiring.
		bool hiring_count_correct = count_facility.getStaffCount() == 2;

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

		recordTestResult(
			test_passed,
			"Staff Count",
			tests_passed,
			tests_failed
		);

		std::cout << "Staff Count After Hiring: 2\n";
		std::cout << "Staff Count After Dismissal: "
			<< count_facility.getStaffCount() << '\n';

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

		recordTestResult(
			test_passed,
			"Successful Staff Assignment",
			tests_passed,
			tests_failed
		);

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

		recordTestResult(
			test_passed,
			"Duplicate Staff Assignment",
			tests_passed,
			tests_failed
		);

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

		recordTestResult(
			test_passed,
			"Successful Staff Unassignment",
			tests_passed,
			tests_failed
		);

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

		recordTestResult(
			test_passed,
			"Invalid Staff Unassignment",
			tests_passed,
			tests_failed
		);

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

		recordTestResult(
			test_passed,
			"Dismissal While Assigned",
			tests_passed,
			tests_failed
		);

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

		recordTestResult(
			test_passed,
			"Dismissal After Unassignment",
			tests_passed,
			tests_failed
		);

		std::cout << "Unassignment Successful: "
			<< released_unassignment << '\n';

		std::cout << "Dismissal Successful: "
			<< released_dismissal << '\n';

		std::cout << "Employee Removed: "
			<< employee_removed << '\n';

		// --------------------------------------------------
		// STAFF CONDITION DISPLAY
		// Verify that staff information and condition
		// are displayed correctly.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- STAFF CONDITION DISPLAY TEST ---\n" << Helper::RESET;

		Facility display_facility;

		// Create an employee and capture their generated ID.
		auto display_employee = std::make_unique<Researcher>(
			"Dr. Elias Reed", 200, 6, true
		);

		int display_staff_id = display_employee->getStaffId();

		// Hire the employee.
		display_facility.hireStaff(std::move(display_employee));

		// Assign the employee to an upgrade.
		display_facility.assignStaffToUpgrade(display_staff_id);

		std::cout << "\n--- ASSIGNED STAFF DISPLAY ---\n";
		display_facility.displayStaffRoster();

		// Release the employee from the upgrade.
		display_facility.unassignStaffFromUpgrade(display_staff_id);

		std::cout << "\n--- AVAILABLE STAFF DISPLAY ---\n";
		display_facility.displayStaffRoster();

		// Display the employee at full condition.
		std::cout << "\n--- FULL CONDITION ---\n";
		display_facility.displayStaffRoster();

		// Retrieve the employee using their generated ID.
		Staff* display_staff =
			display_facility.findStaffById(display_staff_id);

		// Reduce condition to 75%.
		if (display_staff != nullptr)
		{
			display_staff->adjustStaffCondition(-25);
		}

		std::cout << "\n--- GOOD CONDITION ---\n";
		display_facility.displayStaffRoster();

		// Reduce condition to 40%.
		if (display_staff != nullptr)
		{
			display_staff->adjustStaffCondition(-35);
		}

		std::cout << "\n--- MODERATE CONDITION ---\n";
		display_facility.displayStaffRoster();

		// Reduce condition to 15%.
		if (display_staff != nullptr)
		{
			display_staff->adjustStaffCondition(-25);
		}

		std::cout << "\n--- LOW CONDITION ---\n";
		display_facility.displayStaffRoster();
	}

	// ============================================================
	//                DEPARTMENT CONSTRUCTION TESTS
	// ============================================================

	// Test department construction functionality.
	void testDepartmentConstruction(
		int& tests_passed,
		int& tests_failed
	)
	{
		std::cout << "\n======================== "
			<< Helper::TANGERINE
			<< " DEPARTMENT CONSTRUCTION TESTS "
			<< Helper::RESET << "=====\n";

		// --------------------------------------------------
		// SUCCESSFUL DEPARTMENT CONSTRUCTION
		// Verify that construction starts when all
		// requirements are satisfied.
		// --------------------------------------------------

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

		// Capture staff IDs only when both conditions are satisfied.
		int staff_id_1 = -1;
		int staff_id_2 = -1;

		if (correct_staff_assignment)
		{
			staff_id_1 = projects[0]->getAssignedStaffIds()[0];
			staff_id_2 = projects[0]->getAssignedStaffIds()[1];
		}

		bool correct_duration =
			project_created &&
			projects[0]->getDaysRemaining() == 3;

		bool correct_department_type =
			project_created &&
			projects[0]->getDepartmentType() == 0;

		bool correct_credit_balance =
			facility.getCredits() == 700;

		bool correct_department_status =
			!facility.isDepartmentBuilt(0);

		if (hired1 &&
			hired2 &&
			construction_started &&
			project_created &&
			correct_duration &&
			correct_department_type &&
			correct_staff_assignment &&
			correct_credit_balance &&
			correct_department_status)
		{
			tests_passed++;
			std::cout << Helper::EMERALD
				<< "[PASS] Successful department construction."
				<< Helper::RESET << '\n';
		}
		else
		{
			tests_failed++;
			std::cout << Helper::SCARLET
				<< "[FAIL] Successful department construction."
				<< Helper::RESET << '\n';
		}


		// --------------------------------------------------
		// COMPLETE DEPARTMENT CONSTRUCTION
		// Verify construction completes after three days.
		// --------------------------------------------------

		facility.advanceDay();
		facility.advanceDay();
		facility.advanceDay();

		// Verify that both staff members were released.
		bool staff_released =
			staff_id_1 != -1 &&
			staff_id_2 != -1 &&
			facility.isStaffAvailable(staff_id_1) &&
			facility.isStaffAvailable(staff_id_2);

		bool department_completed =
			facility.isDepartmentBuilt(0);

		bool project_removed =
			facility.getActiveDepartmentProjects().empty();

		if (department_completed && project_removed)
		{
			tests_passed++;

			std::cout << Helper::EMERALD
				<< "[PASS] Department construction completes successfully."
				<< Helper::RESET << '\n';
		}
		else
		{
			tests_failed++;

			std::cout << Helper::SCARLET
				<< "[FAIL] Department construction completes successfully."
				<< Helper::RESET << '\n';
		}

		// Verify that both staff members were released.
		staff_released =
			staff_id_1 != -1 &&
			staff_id_2 != -1 &&
			facility.isStaffAvailable(staff_id_1) &&
			facility.isStaffAvailable(staff_id_2);

		

		if (staff_released)
		{
			tests_passed++;

			std::cout << Helper::EMERALD
				<< "[PASS] Department staff released after construction."
				<< Helper::RESET << '\n';
		}
		else
		{
			tests_failed++;

			std::cout << Helper::SCARLET
				<< "[FAIL] Department staff released after construction."
				<< Helper::RESET << '\n';
		}


		// ==================================================
		// DAILY DEPARTMENT CONSTRUCTION PROGRESS REPORT
		// ==================================================

		Facility reportFacility;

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

		// Advance one day.
		reportFacility.advanceDay();

		// Retrieve the recorded construction progress.
		const auto& dailyProgress =
			reportFacility.getDailyDepartmentProgress();

		// Verify that the report contains one project.
		bool reportContainsProject =
			dailyProgress.size() == 1;

		// Verify the recorded progress.
		bool correctDailyProgress =
			reportContainsProject &&
			dailyProgress[0].totalDuration == 3 &&
			dailyProgress[0].daysRemaining == 2 &&
			!dailyProgress[0].completed;

		if (reportHire1 &&
			reportHire2 &&
			reportConstructionStarted &&
			correctDailyProgress)
		{
			tests_passed++;

			std::cout << Helper::EMERALD
				<< "[PASS] Daily department construction progress recorded."
				<< Helper::RESET << '\n';
		}
		else
		{
			tests_failed++;

			std::cout << Helper::SCARLET
				<< "[FAIL] Daily department construction progress recorded."
				<< Helper::RESET << '\n';
		}

		// Advance another day.
		reportFacility.advanceDay();

		// Retrieve the updated daily report.
		const auto& secondDayProgress =
			reportFacility.getDailyDepartmentProgress();

		// Verify the report reflects the second day.
		bool correctSecondDayProgress =
			secondDayProgress.size() == 1 &&
			secondDayProgress[0].totalDuration == 3 &&
			secondDayProgress[0].daysRemaining == 1 &&
			!secondDayProgress[0].completed;

		if (correctSecondDayProgress)
		{
			tests_passed++;

			std::cout << Helper::EMERALD
				<< "[PASS] Daily construction progress updates correctly."
				<< Helper::RESET << '\n';
		}
		else
		{
			tests_failed++;

			std::cout << Helper::SCARLET
				<< "[FAIL] Daily construction progress updates correctly."
				<< Helper::RESET << '\n';
		}

		// Advance the final construction day.
		reportFacility.advanceDay();

		// Retrieve the final daily report.
		const auto& thirdDayProgress =
			reportFacility.getDailyDepartmentProgress();

		// Verify the completed project was recorded.
		bool correctThirdDayProgress =
			thirdDayProgress.size() == 1 &&
			thirdDayProgress[0].totalDuration == 3 &&
			thirdDayProgress[0].daysRemaining == 0 &&
			thirdDayProgress[0].completed;

		if (correctThirdDayProgress)
		{
			tests_passed++;

			std::cout << Helper::GREEN
				<< "[PASS] Completed department construction recorded in daily report."
				<< Helper::RESET << '\n';
		}
		else
		{
			tests_failed++;

			std::cout << Helper::SCARLET
				<< "[FAIL] Completed department construction recorded in daily report."
				<< Helper::RESET << '\n';
		}

		// ==================================================
		// DAILY FACILITY UPGRADE PROGRESS REPORT
		// ==================================================

		Facility upgradeReportFacility;

		auto upgradeResearcher1 = std::make_unique<Researcher>(
			"Upgrade Researcher 1", 200, 5, true);

		auto upgradeResearcher2 = std::make_unique<Researcher>(
			"Upgrade Researcher 2", 200, 5, true);

		bool upgradeHire1 =
			upgradeReportFacility.hireStaff(std::move(upgradeResearcher1));

		bool upgradeHire2 =
			upgradeReportFacility.hireStaff(std::move(upgradeResearcher2));

		// Start Power Infrastructure upgrade.
		UpgradeStartResult upgradeStarted =
			upgradeReportFacility.startFacilityUpgrade(0);

		// Advance one day.
		upgradeReportFacility.advanceDay();

		// Retrieve the daily upgrade report.
		const auto& upgradeProgress =
			upgradeReportFacility.getDailyUpgradeProgress();

		// Verify the first day's progress.
		bool correctUpgradeProgress =
			upgradeProgress.size() == 1 &&
			upgradeProgress[0].totalDuration == 3 &&
			upgradeProgress[0].daysRemaining == 2 &&
			!upgradeProgress[0].completed;

		if (upgradeHire1 &&
			upgradeHire2 &&
			upgradeStarted == UpgradeStartResult::Success &&
			correctUpgradeProgress)
		{
			tests_passed++;

			std::cout << Helper::GREEN
				<< "[PASS] Daily facility upgrade progress recorded."
				<< Helper::RESET << '\n';
		}
		else
		{
			tests_failed++;

			std::cout << Helper::SCARLET
				<< "[FAIL] Daily facility upgrade progress recorded."
				<< Helper::RESET << '\n';
		}

		// Advance another day.
		upgradeReportFacility.advanceDay();

		// Retrieve the updated upgrade report.
		const auto& secondDayUpgradeProgress =
			upgradeReportFacility.getDailyUpgradeProgress();

		// Verify the second day's progress.
		bool correctSecondDayUpgradeProgress =
			secondDayUpgradeProgress.size() == 1 &&
			secondDayUpgradeProgress[0].totalDuration == 3 &&
			secondDayUpgradeProgress[0].daysRemaining == 1 &&
			!secondDayUpgradeProgress[0].completed;

		if (correctSecondDayUpgradeProgress)
		{
			tests_passed++;

			std::cout << Helper::GREEN
				<< "[PASS] Daily facility upgrade progress updates correctly."
				<< Helper::RESET << '\n';
		}
		else
		{
			tests_failed++;

			std::cout << Helper::SCARLET
				<< "[FAIL] Daily facility upgrade progress updates correctly."
				<< Helper::RESET << '\n';
		}

		// Advance the final upgrade day.
		upgradeReportFacility.advanceDay();

		// Retrieve the final daily upgrade report.
		const auto& thirdDayUpgradeProgress =
			upgradeReportFacility.getDailyUpgradeProgress();

		// Verify the completed upgrade was recorded.
		bool correctThirdDayUpgradeProgress =
			thirdDayUpgradeProgress.size() == 1 &&
			thirdDayUpgradeProgress[0].totalDuration == 3 &&
			thirdDayUpgradeProgress[0].daysRemaining == 0 &&
			thirdDayUpgradeProgress[0].completed;

		if (correctThirdDayUpgradeProgress)
		{
			tests_passed++;

			std::cout << Helper::GREEN
				<< "[PASS] Completed facility upgrade recorded in daily report."
				<< Helper::RESET << '\n';
		}
		else
		{
			tests_failed++;

			std::cout << Helper::SCARLET
				<< "[FAIL] Completed facility upgrade recorded in daily report."
				<< Helper::RESET << '\n';
		}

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
			staffReportFacility.hireStaff(std::move(reportResearcher));

		bool technicianHired =
			staffReportFacility.hireStaff(std::move(reportTechnician));

		bool securityOfficerHired =
			staffReportFacility.hireStaff(std::move(reportSecurityOfficer));

		// Advance one day to process staff contributions.
		staffReportFacility.advanceDay();

		// Retrieve the daily contribution report.
		const auto& staffContributions =
			staffReportFacility.getDailyStaffContributions();

		// Verify that all three contributions were recorded.
		bool allContributionsRecorded =
			staffContributions.size() == 3;

		// Verify individual contribution records.
		bool correctResearchContribution = false;
		bool correctPowerContribution = false;
		bool correctStabilityContribution = false;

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

		if (researcherHired &&
			technicianHired &&
			securityOfficerHired &&
			allContributionsRecorded &&
			correctResearchContribution &&
			correctPowerContribution &&
			correctStabilityContribution)
		{
			tests_passed++;

			std::cout << Helper::GREEN
				<< "[PASS] Daily staff contributions recorded correctly."
				<< Helper::RESET << '\n';
		}
		else
		{
			tests_failed++;

			std::cout << Helper::SCARLET
				<< "[FAIL] Daily staff contributions recorded correctly."
				<< Helper::RESET << '\n';
		}

	}


	// ============================================================
	//                  STAFF SPECIALIZATION TESTS
	// ============================================================

	void testResearcher(int& tests_passed, int& tests_failed)
	{
		
		std::cout << "\n===========================" << Helper::TANGERINE << " RESEARCHER TESTS " << Helper::RESET << "======\n";

		// Create a Facility and a Researcher.
		Facility facility;
		Researcher researcher("Dr. Voss", 200, 5, true);

		// Test polymorphism through a base-class pointer.
		Staff* staff_ptr = &researcher;
		staff_ptr->performDuty();

		// Record the initial research balance.
		int research_before = facility.getResearchPoints();

		// Have the Researcher conduct research.
		researcher.conductResearch(facility);

		// Verify that research points increased by the Researcher's skill level.
		bool test_passed = facility.getResearchPoints()
			== research_before + researcher.getSkillLevel();

		recordTestResult(
			test_passed,
			"Researcher Contribution",
			tests_passed,
			tests_failed
		);

		std::cout << "Research Points Before: "
			<< research_before << '\n';

		std::cout << "Research Points After: "
			<< facility.getResearchPoints() << '\n';
	}



	void testTechnician(int& tests_passed, int& tests_failed)
	{
		
		std::cout << "\n===========================" << Helper::TANGERINE << " TECHNICIAN TESTS " << Helper::RESET << "======\n";

		// Create a Facility and a Technician.
		Facility facility;
		Technician technician("Morgan Hale", 150, 8, true);

		// Test polymorphism through a base-class pointer.
		Staff* staff_ptr = &technician;
		staff_ptr->performDuty();

		// Record the Facility's original power level.
		int power_before = facility.getPower();

		// Have the Technician restore power.
		technician.restorePower(facility);

		// Verify that power increased by the Technician's skill level.
		bool test_passed = facility.getPower()
			== power_before + technician.getSkillLevel();

		recordTestResult(
			test_passed,
			"Technician Power Restoration",
			tests_passed,
			tests_failed
		);

		std::cout << "Power Before: " << power_before << '\n';
		std::cout << "Power After: " << facility.getPower() << '\n';
	}



	void testContainmentSpecialist(int& tests_passed, int& tests_failed)
	{
		
		std::cout << "\n===============" << Helper::TANGERINE << " CONTAINMENT SPECIALIST TESTS " << Helper::RESET  << "======\n";

		// Create a Facility and a ContainmentSpecialist.
		Facility facility;

		ContainmentSpecialist specialist("Morgan Hale", 200, 8, true);

		// Test the specialist's assigned duty.
		specialist.performDuty();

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
			// Verify that stability increased by the specialist's skill level.
			test_passed = anomaly->getStability() == stability_before + 8;
		}

		recordTestResult(
			test_passed,
			"Containment Specialist Stabilization",
			tests_passed,
			tests_failed
		);

		if (anomaly != nullptr)
		{
			std::cout << "Stability Before: " << stability_before << '\n';
			std::cout << "Stability After: " << anomaly->getStability() << '\n';
		}
		else
		{
			std::cout << "Anomaly not found. Stability test could not run.\n";
		}

		// --------------------------------------------------
		// STABILITY CAP TEST
		// Verify that specialist maintenance cannot exceed 100% stability.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- CONTAINMENT STABILITY CAP TEST ---\n" << Helper::RESET;

		Facility cap_facility;

		ContainmentSpecialist cap_specialist("Elena Cross", 200, 20, true);

		Anomaly* cap_anomaly = cap_facility.findAnomalyById(2);

		// Set stability to 85 before testing the specialist.
		if (cap_anomaly != nullptr)
		{
			cap_anomaly->adjustStability(75);
		}

		// Apply 20 points of stabilization.
		cap_specialist.stabilizeAnomaly(cap_facility, 2);

		// Verify stability reaches the maximum of 100.
		test_passed = cap_anomaly != nullptr
			&& cap_anomaly->getStability() == 100;

		recordTestResult(
			test_passed,
			"Containment Stability Cap",
			tests_passed,
			tests_failed
		);

		if (cap_anomaly != nullptr)
		{
			std::cout << "Final Stability: "
				<< cap_anomaly->getStability() << '\n';
		}


		// --------------------------------------------------
		// INVALID ANOMALY ID
		// Verify that maintenance fails when the requested
		// anomaly does not exist, preserving all values.
		// --------------------------------------------------

		std::cout << Helper::CYAN << "\n--- INVALID ANOMALY ID TEST ---\n" << Helper::RESET;

		Facility invalid_facility;

		// Retrieve a valid anomaly to verify that it remains unchanged.
		Anomaly* invalid_anomaly = invalid_facility.findAnomalyById(2);

		int invalid_credits_before = invalid_facility.getCredits();
		int invalid_power_before = invalid_facility.getPower();

		int invalid_stability_before = invalid_anomaly != nullptr
			? invalid_anomaly->getStability()
			: -1;

		// Attempt maintenance using a nonexistent anomaly ID.
		bool invalid_maintenance_success =
			invalid_facility.performAnomalyMaintenance(99, 25);

		// Diagnostic output.
		std::cout << "Maintenance Result: "
			<< invalid_maintenance_success << '\n';

		std::cout << "Valid Anomaly Found: "
			<< (invalid_anomaly != nullptr) << '\n';

		std::cout << "Credits Unchanged: "
			<< (invalid_facility.getCredits() == invalid_credits_before) << '\n';

		std::cout << "Power Unchanged: "
			<< (invalid_facility.getPower() == invalid_power_before) << '\n';

		std::cout << "Stability Unchanged: "
			<< (invalid_anomaly != nullptr
				&& invalid_anomaly->getStability() == invalid_stability_before) << '\n';

		// Evaluate test results.
		test_passed = !invalid_maintenance_success
			&& invalid_anomaly != nullptr
			&& invalid_facility.getCredits() == invalid_credits_before
			&& invalid_facility.getPower() == invalid_power_before
			&& invalid_anomaly->getStability() == invalid_stability_before;

		recordTestResult(
			test_passed,
			"Invalid Anomaly ID",
			tests_passed,
			tests_failed
		);

	}


	void testSecurityOfficer(int& tests_passed, int& tests_failed)
	{
		std::cout << "\n=====================" << Helper::TANGERINE << " SECURITY OFFICER TESTS " << Helper::RESET << "======\n";

		// Create a Facility and a SecurityOfficer.
		Facility facility;

		SecurityOfficer officer("Alex Mercer", 200, 8, true);

		// Display the officer's assigned duty.
		officer.performDuty();

		// Lower stability to create room for the security response.
		facility.adjustFacilityStability(-35);
		// Record the Facility's original stability.
		int stability_before = facility.getFacilityStability();

		// Respond to a security threat.
		officer.respondToSecurityThreat(facility);

		// Verify that stability increased by the officer's skill level.
		bool test_passed = facility.getFacilityStability()
			== stability_before + 8;

		recordTestResult(
			test_passed,
			"Security Threat Response",
			tests_passed,
			tests_failed
		);

		std::cout << "Stability Before: " << stability_before << '\n';
		std::cout << "Stability After: "
			<< facility.getFacilityStability() << '\n';

		// ==========================================
		//          SECURITY STABILITY CAP TEST
		// ==========================================

		std::cout << Helper::CYAN << "\n--- SECURITY STABILITY CAP TEST ---\n" << Helper::RESET;

		// Create a separate Facility for this test.
		Facility cap_facility;

		// Create an officer with a skill level of 20.
		SecurityOfficer cap_officer("Elena Cross", 200, 20, true);

		// Set Facility Stability to 95.
		cap_facility.adjustFacilityStability(-5);

		// Attempt to restore another 20 stability points.
		cap_officer.respondToSecurityThreat(cap_facility);

		// Verify that stability never exceeds 100.
		test_passed = cap_facility.getFacilityStability() == 100;

		recordTestResult(
			test_passed,
			"Security Stability Cap",
			tests_passed,
			tests_failed
		);

		std::cout << "Final Stability: "
			<< cap_facility.getFacilityStability() << '\n';
	}


	void testMedicalOfficer(int& tests_passed, int& tests_failed)
	{
		std::cout << "\n======================" << Helper::TANGERINE << " MEDICAL OFFICER TESTS " << Helper::RESET << "======\n";

		// Create a MedicalOfficer and a Researcher.
		MedicalOfficer medical_officer("Dr. Evelyn Hart", 250, 12, true);
		Researcher researcher("Dr. Voss", 200, 5, true);

		// Reduce the researcher's condition to simulate fatigue.
		researcher.adjustStaffCondition(-40);

		// Record the researcher's original condition.
		int condition_before = researcher.getStaffCondition();

		// Display the MedicalOfficer's assigned duty.
		medical_officer.performDuty();

		// Treat the researcher.
		medical_officer.treatStaff(researcher);

		// Verify that condition increased by the MedicalOfficer's skill level.
		bool test_passed = researcher.getStaffCondition()
			== condition_before + 12;

		recordTestResult(
			test_passed,
			"Medical Treatment",
			tests_passed,
			tests_failed
		);

		std::cout << "Condition Before: " << condition_before << '\n';
		std::cout << "Condition After: "
			<< researcher.getStaffCondition() << '\n';

		// ==========================================
		//           MEDICAL CONDITION CAP TEST
		// ==========================================

		std::cout << Helper::CYAN << "\n--- MEDICAL CONDITION CAP TEST ---\n" << Helper::RESET;

		// Create a separate MedicalOfficer and Technician.
		MedicalOfficer cap_medical_officer("Dr. Sarah Chen", 250, 20, true);
		Technician technician("Morgan Hale", 200, 8, true);

		// Set the Technician's condition to 95.
		technician.adjustStaffCondition(-5);

		// Treat the Technician.
		cap_medical_officer.treatStaff(technician);

		// Verify that condition does not exceed 100.
		test_passed = technician.getStaffCondition() == 100;

		recordTestResult(
			test_passed,
			"Medical Condition Cap",
			tests_passed,
			tests_failed
		);

		std::cout << "Final Condition: "
			<< technician.getStaffCondition() << '\n';
	}


	// ============================================================
	//                  MISSION SPECIALIST TESTS
	// ============================================================

	void testMissionSpecialist(int& tests_passed, int& tests_failed)
	{
		std::cout << "\n===================" << Helper::TANGERINE << " MISSION SPECIALIST TESTS " << Helper::RESET << "======\n";

		MissionSpecialist specialist("Field Operative", 300, 12, 75, true);

		// Test initial mission proficiency
		recordTestResult(
			specialist.getMissionProficiency() == 75,
			"Mission Specialist Initial Proficiency",
			tests_passed,
			tests_failed
		);

		// Test increasing mission proficiency
		specialist.adjustMissionProficiency(10);

		recordTestResult(
			specialist.getMissionProficiency() == 85,
			"Mission Specialist Proficiency Increase",
			tests_passed,
			tests_failed
		);

		// Test decreasing mission proficiency
		specialist.adjustMissionProficiency(-15);

		recordTestResult(
			specialist.getMissionProficiency() == 70,
			"Mission Specialist Proficiency Decrease",
			tests_passed,
			tests_failed
		);

		// Test maximum proficiency limit
		specialist.adjustMissionProficiency(50);

		recordTestResult(
			specialist.getMissionProficiency() == 100,
			"Mission Specialist Maximum Proficiency Limit",
			tests_passed,
			tests_failed
		);

		// Test minimum proficiency limit
		specialist.adjustMissionProficiency(-150);

		recordTestResult(
			specialist.getMissionProficiency() == 0,
			"Mission Specialist Minimum Proficiency Limit",
			tests_passed,
			tests_failed
		);

		// Test polymorphic behavior
		std::unique_ptr<Staff> polymorphicSpecialist =
			std::make_unique<MissionSpecialist>("Test Operative", 300, 10, 60, true);

		recordTestResult(
			polymorphicSpecialist != nullptr,
			"Mission Specialist Polymorphic Construction",
			tests_passed,
			tests_failed
		);

		// Test performDuty output
		std::ostringstream output;
		std::streambuf* originalOutput = std::cout.rdbuf(output.rdbuf());

		specialist.performDuty();

		std::cout.rdbuf(originalOutput);

		recordTestResult(
			output.str().find("preparing for field operations") != std::string::npos,
			"Mission Specialist Field Operations Duty",
			tests_passed,
			tests_failed
		);
	}


	// ============================================================
	//                STAFF SKILL GENERATION TESTS
	// ============================================================

	// Test automatic skill generation for all staff specializations.
	void Testing::testStaffSkillGeneration(
		int& tests_passed,
		int& tests_failed,
		int& scenario_simulations)
	{
		// Create a fresh facility with no upgrades or departments.
		Facility testFacility;

		// Staff specialization IDs.
		const int specializations[] =
		{
			1, // Researcher
			2, // Technician
			3, // Containment Specialist
			4, // Security Officer
			5, // Medical Officer
			6  // Mission Specialist
		};

		const std::string specializationNames[] =
		{
			"Researcher",
			"Technician",
			"Containment Specialist",
			"Security Officer",
			"Medical Officer",
			"Mission Specialist"
		};

		std::cout << '\n';

		// Test 1,000 generated recruits for each specialization.
		constexpr int SIMULATION_COUNT = 1000;

		for (int i = 0; i < 6; i++)
		{
			bool testPassed = true;

			for (int roll = 0; roll < SIMULATION_COUNT; roll++)
			{
				int skill = StaffSkillGenerator::generateSkill(
					testFacility,
					specializations[i]
				);

				// Count this skill-generation simulation.
				scenario_simulations++;

				// A fresh facility should produce skills from 3 to 8.
				if (skill < 3 || skill > 8)
				{
					testPassed = false;
					break;
				}

			}

			if (testPassed)
			{
				tests_passed++;

				std::cout << Helper::EMERALD << "[PASS] " << Helper::CYAN
					<< specializationNames[i] << Helper::RESET
					<< " baseline skill generation\n";
			}
			else
			{
				tests_failed++;

				std::cout << Helper::SCARLET << "[FAIL] " << Helper::CYAN
					<< specializationNames[i] << Helper::RESET
					<< " baseline skill generation\n";
			}
		}
	}


	// ============================================================
	//                    MISSION OUTCOME TESTS
	// ============================================================

	void testMissionOutcomes(
		int& tests_passed,
		int& tests_failed,
		int& scenario_simulations)
	{		
		std::cout << "\n======================" << Helper::TANGERINE << " MISSION OUTCOME TESTS " << Helper::RESET << "======\n";
		std::cout << "\n====================" << Helper::ELECTRIC_BLUE << " 20,000 SIMULATED TESTS! " << Helper::RESET << "======\n";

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

		int successCount = 0;
		int partialSuccessCount = 0;
		int failureCount = 0;
		int criticalIncidentCount = 0;

		const int simulationCount = 10000;
		scenario_simulations += simulationCount * 2;

		// Test outcome distribution without Mission Specialist proficiency.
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
		recordTestResult(
			successCount > 0 &&
			partialSuccessCount > 0 &&
			failureCount > 0 &&
			criticalIncidentCount > 0,
			"All Four Mission Outcomes Possible",
			tests_passed,
			tests_failed
		);

		// Verify the approximate probability distribution.
		recordTestResult(
			successCount >= 2000 && successCount <= 3000,
			"Mission Success Probability Distribution",
			tests_passed,
			tests_failed
		);

		recordTestResult(
			partialSuccessCount >= 4000 && partialSuccessCount <= 5000,
			"Partial Success Probability Distribution",
			tests_passed,
			tests_failed
		);

		recordTestResult(
			failureCount >= 1700 && failureCount <= 2700,
			"Mission Failure Probability Distribution",
			tests_passed,
			tests_failed
		);

		recordTestResult(
			criticalIncidentCount >= 400 && criticalIncidentCount <= 1200,
			"Critical Incident Probability Distribution",
			tests_passed,
			tests_failed
		);

		// Test the effect of maximum Mission Specialist proficiency.
		int improvedSuccessCount = 0;

		for (int i = 0; i < simulationCount; i++)
		{
			testMission.calculateOutcome(100);

			if (testMission.getOutcome() == MissionOutcome::Success)
			{
				improvedSuccessCount++;
			}
		}

		recordTestResult(
			improvedSuccessCount >= 3500 &&
			improvedSuccessCount <= 4500,
			"Mission Specialist Proficiency Success Bonus",
			tests_passed,
			tests_failed
		);
	}

	

	// ============================================================
	//                     RUN ALL TESTS IN MAIN
	// ============================================================

	// Run all automated tests and display the summary.
	TestResults runAllTests()
	{
		TestResults results;

		int& tests_passed = results.tests_passed;
		int& tests_failed = results.tests_failed;

		// Facility system tests
		testAnomalyMaintenance(tests_passed, tests_failed);
		testAnomalyStabilityDecay(tests_passed, tests_failed);
		testAnomalyRegistration(tests_passed, tests_failed);
		testAnomalyCatalog(tests_passed, tests_failed);
		testResearchSystem(tests_passed, tests_failed);
		testStaffRoster(tests_passed, tests_failed);

		// Staff specialization tests
		testResearcher(tests_passed, tests_failed);
		testTechnician(tests_passed, tests_failed);
		testContainmentSpecialist(tests_passed, tests_failed);
		testSecurityOfficer(tests_passed, tests_failed);
		testMedicalOfficer(tests_passed, tests_failed);
		testMissionSpecialist(tests_passed, tests_failed);

		// Staff skill bonus and randomization tests
		testStaffSkillGeneration(tests_passed, tests_failed, results.scenario_simulations);

		// Mission success outcome tests
		testMissionOutcomes(
			tests_passed,
			tests_failed,
			results.scenario_simulations
		);

		// Department construction tests
		testDepartmentConstruction(
			tests_passed,
			tests_failed
		);

		return results;
	}
}