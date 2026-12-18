
// ======================== Includes ==========================

// Project dependencies.
#include "Anomaly.h"
#include "AnomalyDatabase.h"
#include "AnomalyDiscovery.h"
#include "AX000Message.h"
#include "AX000MessageDatabase.h"
#include "CommunicationSchedule.h"
#include "ContainmentSpecialist.h"
#include "DiscoveryTypes.h"
#include "Engineer.h"
#include "Facility.h"
#include "FieldOps.h"
#include "Game.h"
#include "Helper.h"
#include "MedicalOfficer.h"
#include "Mission.h"
#include "MissionDatabase.h"
#include "MissionSpecialist.h"
#include "Researcher.h"
#include "SecretConsole.h"
#include "SecurityOfficer.h"
#include "Staff.h"
#include "StaffSkillGenerator.h"
#include "Tech.h"
#include "Technician.h"
#include "TechDatabase.h"
#include "Testing.h"
#include "TestingUtilities.h"

// Standard library dependencies.
#include <algorithm>
#include <iostream>
#include <memory>
#include <sstream>
#include <streambuf>
#include <string>
#include <type_traits>
#include <unordered_set>
#include <utility>
#include <vector>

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
			facility.getCredits() == 300;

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
		const int specializations[] =
		{
			StaffSkillGenerator::RESEARCHER,
			StaffSkillGenerator::TECHNICIAN,
			StaffSkillGenerator::CONTAINMENT_SPECIALIST,
			StaffSkillGenerator::SECURITY_OFFICER,
			StaffSkillGenerator::MEDICAL_OFFICER,
			StaffSkillGenerator::MISSION_SPECIALIST,
			StaffSkillGenerator::ENGINEER
		};

		const std::string specializationNames[] =
		{
			"Researcher",
			"Technician",
			"Containment Specialist",
			"Security Officer",
			"Medical Officer",
			"Mission Specialist",
			"Engineer"
		};

		// Define the number of available specializations.
		constexpr int SPECIALIZATION_COUNT = 7;

		// Define the number of simulations per specialization.
		constexpr int SIMULATION_COUNT = 1000;

		// Define the expected baseline skill boundaries.
		constexpr int EXPECTED_MINIMUM_SKILL = 3;
		constexpr int EXPECTED_MAXIMUM_SKILL = 8;

		// ================= Baseline Skill Generation ============

		// Test each staff specialization.
		for (int i = 0; i < SPECIALIZATION_COUNT; i++)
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
				if (skill < EXPECTED_MINIMUM_SKILL ||
					skill > EXPECTED_MAXIMUM_SKILL)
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

		// ================= Exhaustive Upgrade Bonus Tests ==========

		// Define the maximum supported facility upgrade level.
		constexpr int MAX_UPGRADE_LEVEL = 3;

		// Define the expected recruitment bonus per upgrade level.
		//
		// Column order:
		// Power Infrastructure
		// Containment Systems
		// Structural Infrastructure
		// Research Laboratories
		//
		// Row order matches the specialization array.
		constexpr int EXPECTED_UPGRADE_BONUSES[7][4] =
		{
			{ 0, 0, 1, 2 }, // Researcher
			{ 2, 0, 1, 0 }, // Technician
			{ 0, 2, 1, 0 }, // Containment Specialist
			{ 0, 0, 1, 0 }, // Security Officer
			{ 0, 0, 1, 0 }, // Medical Officer
			{ 0, 0, 1, 0 }, // Mission Specialist
			{ 1, 0, 1, 1 }  // Engineer
		};

		// Test every upgrade configuration for each specialization.
		for (int i = 0; i < SPECIALIZATION_COUNT; i++)
		{
			bool testPassed = true;

			for (int power = 0; power <= MAX_UPGRADE_LEVEL; power++)
			{
				for (int containment = 0;
					containment <= MAX_UPGRADE_LEVEL;
					containment++)
				{
					for (int structural = 0;
						structural <= MAX_UPGRADE_LEVEL;
						structural++)
					{
						for (int research = 0;
							research <= MAX_UPGRADE_LEVEL;
							research++)
						{
							// Calculate the independently expected bonus.
							int expectedBonus =
								power * EXPECTED_UPGRADE_BONUSES[i][0] +
								containment * EXPECTED_UPGRADE_BONUSES[i][1] +
								structural * EXPECTED_UPGRADE_BONUSES[i][2] +
								research * EXPECTED_UPGRADE_BONUSES[i][3];

							// Retrieve the actual recruitment bonus.
							int actualBonus =
								StaffSkillGenerator::calculateUpgradeBonus(
									specializations[i],
									power,
									containment,
									structural,
									research
								);

							// Record the deterministic evaluation.
							results.deterministic_checks++;

							// Verify the calculated recruitment bonus.
							if (actualBonus != expectedBonus)
							{
								testPassed = false;
							}
						}
					}
				}
			}

			// Record the exhaustive specialization test result.
			TestingUtilities::recordTestResult(
				testPassed,
				specializationNames[i] +
				" Exhaustive Upgrade Bonuses",
				results
			);
		}

		// ================= Exhaustive Department Bonus Tests =======

		// Define the number of available facility departments.
		constexpr int DEPARTMENT_COUNT = 10;

		// Define the number of possible department configurations.
		constexpr int DEPARTMENT_CONFIGURATIONS =
			1 << DEPARTMENT_COUNT;

		// Define the expected recruitment bonuses for each department.
		//
		// Column order:
		// 0 - Operations Center
		// 1 - Research Laboratory
		// 2 - Engineering Workshop
		// 3 - Personnel Quarters
		// 4 - Medical Wing
		// 5 - Secure Storage
		// 6 - Containment Monitoring
		// 7 - Intelligence Division
		// 8 - Advanced Development
		// 9 - Facility Expansion
		//
		// Row order matches the specialization array.
		constexpr int EXPECTED_DEPARTMENT_BONUSES[7][10] =
		{
			{ 0, 3, 0, 1, 0, 0, 0, 0, 2, 1 }, // Researcher
			{ 0, 0, 3, 1, 0, 0, 0, 0, 2, 1 }, // Technician
			{ 0, 0, 0, 1, 0, 0, 3, 0, 2, 1 }, // Containment Specialist
			{ 0, 0, 0, 1, 0, 3, 0, 2, 2, 1 }, // Security Officer
			{ 0, 0, 0, 1, 3, 0, 0, 0, 2, 1 }, // Medical Officer
			{ 3, 0, 0, 1, 0, 0, 0, 3, 2, 1 }, // Mission Specialist
			{ 0, 2, 3, 1, 0, 0, 0, 0, 2, 1 }  // Engineer
		};

		// Test every department configuration for each specialization.
		for (int i = 0; i < SPECIALIZATION_COUNT; i++)
		{
			bool testPassed = true;

			for (int configuration = 0;
				configuration < DEPARTMENT_CONFIGURATIONS;
				configuration++)
			{
				// Store the completion state of each department.
				bool departments[DEPARTMENT_COUNT] = {};

				// Initialize the independently expected bonus.
				int expectedBonus = 0;

				// Decode the department configuration.
				for (int department = 0;
					department < DEPARTMENT_COUNT;
					department++)
				{
					// Determine whether the department is completed.
					departments[department] =
						(configuration & (1 << department)) != 0;

					// Apply the expected bonus for completed departments.
					if (departments[department])
					{
						expectedBonus +=
							EXPECTED_DEPARTMENT_BONUSES[i][department];
					}
				}

				// Retrieve the actual recruitment bonus.
				int actualBonus =
					StaffSkillGenerator::calculateDepartmentBonus(
						specializations[i],
						departments[0],
						departments[1],
						departments[2],
						departments[3],
						departments[4],
						departments[5],
						departments[6],
						departments[7],
						departments[8],
						departments[9]
					);

				// Record the deterministic evaluation.
				results.deterministic_checks++;

				// Verify the calculated recruitment bonus.
				if (actualBonus != expectedBonus)
				{
					testPassed = false;
				}
			}

			// Record the exhaustive specialization test result.
			TestingUtilities::recordTestResult(
				testPassed,
				specializationNames[i] +
				" Exhaustive Department Bonuses",
				results
			);
		}

		// ================= Skill Configuration Tests ===============

		// Verify the configured recruitment skill rules.
		TestingUtilities::recordTestResult(
			StaffSkillGenerator::BASE_SKILL == 5,
			"Recruitment Base Skill Configuration",
			results
		);

		TestingUtilities::recordTestResult(
			StaffSkillGenerator::MIN_RANDOM_VARIATION == -2,
			"Minimum Random Talent Configuration",
			results
		);

		TestingUtilities::recordTestResult(
			StaffSkillGenerator::MAX_RANDOM_VARIATION == 3,
			"Maximum Random Talent Configuration",
			results
		);

		TestingUtilities::recordTestResult(
			StaffSkillGenerator::MIN_SKILL == 1,
			"Minimum Recruitment Skill Configuration",
			results
		);

		TestingUtilities::recordTestResult(
			StaffSkillGenerator::MAX_SKILL == 20,
			"Maximum Recruitment Skill Configuration",
			results
		);

		// ================= Skill Boundary Tests ====================

		// Define an individual skill generation test scenario.
		struct SkillBoundaryScenario
		{
			std::string testName;
			int totalBonus;
			int expectedMinimum;
			int expectedMaximum;
		};

		// Define the expected skill ranges independently of
		// the production skill generation constants.
		const SkillBoundaryScenario skillScenarios[] =
		{
			{
				"Minimum Skill Clamping",
				-20, 1, 1
			},
			{
				"Partial Minimum Skill Clamping",
				-4, 1, 4
			},
			{
				"Baseline Random Talent Boundaries",
				0, 3, 8
			},
			{
				"Moderate Recruitment Bonus Boundaries",
				5, 8, 13
			},
			{
				"High Recruitment Bonus Boundaries",
				10, 13, 18
			},
			{
				"Partial Maximum Skill Clamping",
				15, 18, 20
			},
			{
				"Maximum Skill Clamping",
				17, 20, 20
			},
			{
				"Excessive Recruitment Bonus Clamping",
				100, 20, 20
			}
		};

		// Verify randomized skill generation for each scenario.
		for (const SkillBoundaryScenario& scenario : skillScenarios)
		{
			bool testPassed = true;

			for (int roll = 0; roll < SIMULATION_COUNT; roll++)
			{
				// Generate a skill using the specified recruitment bonus.
				int skill = StaffSkillGenerator::finalizeSkill(
					scenario.totalBonus
				);

				// Record the completed simulation.
				results.scenario_simulations++;

				// Verify the independently expected skill boundaries.
				if (skill < scenario.expectedMinimum ||
					skill > scenario.expectedMaximum)
				{
					testPassed = false;
				}
			}

			// Record the skill boundary test result.
			TestingUtilities::recordTestResult(
				testPassed,
				scenario.testName,
				results
			);
		}

		// ================= Facility Integration Tests ==============

		// Define an individual facility recruitment scenario.
		struct FacilityRecruitmentScenario
		{
			std::string scenarioName;
			std::vector<int> upgradeLevels;
			std::vector<bool> completedDepartments;
			int expectedBonuses[7];
		};

		// Define independent facility development configurations.
		//
		// Upgrade order:
		// Power, Containment, Structural, Research,
		// Advanced Upgrade 1-4.
		//
		// Expected bonus order:
		// Researcher, Technician, Containment Specialist,
		// Security Officer, Medical Officer, Mission Specialist,
		// Engineer.
		const FacilityRecruitmentScenario facilityScenarios[] =
		{
			{
				"Power Infrastructure Development",
				{ 2, 0, 0, 0, 0, 0, 0, 0 },
				std::vector<bool>(10, false),
				{ 0, 4, 0, 0, 0, 0, 2 }
			},
			{
				"Containment Systems Development",
				{ 0, 2, 0, 0, 0, 0, 0, 0 },
				std::vector<bool>(10, false),
				{ 0, 0, 4, 0, 0, 0, 0 }
			},
			{
				"Structural Infrastructure Development",
				{ 0, 0, 2, 0, 0, 0, 0, 0 },
				std::vector<bool>(10, false),
				{ 2, 2, 2, 2, 2, 2, 2 }
			},
			{
				"Research Laboratories Development",
				{ 0, 0, 0, 2, 0, 0, 0, 0 },
				std::vector<bool>(10, false),
				{ 4, 0, 0, 0, 0, 0, 2 }
			},
			{
				"Advanced Upgrade Recruitment Isolation",
				{ 0, 0, 0, 0, 3, 3, 3, 3 },
				std::vector<bool>(10, false),
				{ 0, 0, 0, 0, 0, 0, 0 }
			},
			{
				"Department Development",
				std::vector<int>(8, 0),
				{
					true, true, true, true, true,
					true, true, true, true, true
				},
				{ 7, 7, 7, 9, 7, 10, 9 }
			},
			{
				"Combined Facility Development",
				{ 2, 1, 1, 2, 0, 0, 0, 0 },
				{
					true, true, true, true, false,
					false, false, false, false, false
				},
				{ 9, 9, 4, 2, 2, 5, 11 }
			},
			{
				"Maximum Facility Development",
				{ 3, 3, 3, 3, 3, 3, 3, 3 },
				std::vector<bool>(10, true),
				{ 16, 16, 16, 12, 10, 13, 18 }
			}
		};

		// Verify recruitment against restored facility development.
		for (const FacilityRecruitmentScenario& scenario :
			facilityScenarios)
		{
			// Create an independent facility for each scenario.
			Facility integrationFacility;

			// Restore the completed facility upgrade levels.
			bool upgradesRestored =
				integrationFacility.restoreFacilityUpgrades(
					scenario.upgradeLevels,
					{}
				);

			// Restore the completed facility departments.
			bool departmentsRestored =
				integrationFacility.restoreFacilityDepartments(
					scenario.completedDepartments,
					{}
				);

			// Verify that the integration scenario was initialized.
			bool restorationSuccessful =
				upgradesRestored && departmentsRestored;

			TestingUtilities::recordTestResult(
				restorationSuccessful,
				scenario.scenarioName + " State Restoration",
				results
			);

			// Prevent invalid configurations from producing
			// misleading recruitment test results.
			if (!restorationSuccessful)
			{
				continue;
			}

			// Test recruitment for every staff specialization.
			for (int i = 0; i < SPECIALIZATION_COUNT; i++)
			{
				bool testPassed = true;

				// Calculate the independently expected skill range.
				int expectedMinimum = std::clamp(
					3 + scenario.expectedBonuses[i],
					1,
					20
				);

				int expectedMaximum = std::clamp(
					8 + scenario.expectedBonuses[i],
					1,
					20
				);

				// Verify randomized recruitment skill generation.
				for (int roll = 0; roll < SIMULATION_COUNT; roll++)
				{
					int skill = StaffSkillGenerator::generateSkill(
						integrationFacility,
						specializations[i]
					);

					// Record the completed simulation.
					results.scenario_simulations++;

					// Verify the expected recruitment skill range.
					if (skill < expectedMinimum ||
						skill > expectedMaximum)
					{
						testPassed = false;
					}
				}

				// Record the specialization integration result.
				TestingUtilities::recordTestResult(
					testPassed,
					scenario.scenarioName + " - " +
					specializationNames[i],
					results
				);
			}
		}

		// ================= Active Construction Isolation Tests =====

		// Create an independent facility for construction testing.
		Facility constructionFacility;

		// Establish sufficient resources for simultaneous construction.
		bool resourcesRestored =
			constructionFacility.restoreResources(
				1,      // Current day
				100,    // Power
				10000,  // Credits
				100,    // Facility stability
				0       // Research points
			);

		// Create the five personnel required for both projects.
		bool personnelHired = true;

		for (int i = 0; i < 5; i++)
		{
			auto researcher = std::make_unique<Researcher>(
				"Construction Researcher " + std::to_string(i + 1),
				200,
				5,
				true
			);

			if (!constructionFacility.hireStaff(std::move(researcher)))
			{
				personnelHired = false;
			}
		}

		// Verify the controlled construction environment.
		bool constructionSetupSuccessful =
			resourcesRestored && personnelHired;

		TestingUtilities::recordTestResult(
			constructionSetupSuccessful,
			"Recruitment Construction Test Setup",
			results
		);

		// Prevent invalid setup from producing misleading results.
		if (constructionSetupSuccessful)
		{
			// Verify recruitment skill ranges for all specializations.
			auto verifyRecruitmentStage =
				[&](const std::string& stageName,
					int expectedPowerLevel,
					bool expectedQuartersBuilt,
					const int(&expectedBonuses)[7])
				{
					// Verify the completed development state.
					bool correctDevelopmentState =
						constructionFacility.getUpgradeLevel(0) ==
						expectedPowerLevel &&
						constructionFacility.isDepartmentBuilt(3) ==
						expectedQuartersBuilt;

					TestingUtilities::recordTestResult(
						correctDevelopmentState,
						stageName + " Development State",
						results
					);

					// Verify recruitment for every specialization.
					for (int i = 0; i < SPECIALIZATION_COUNT; i++)
					{
						bool testPassed = correctDevelopmentState;

						// Calculate independently expected boundaries.
						int expectedMinimum = std::clamp(
							3 + expectedBonuses[i],
							1,
							20
						);

						int expectedMaximum = std::clamp(
							8 + expectedBonuses[i],
							1,
							20
						);

						// Verify randomized recruitment skill generation.
						for (int roll = 0;
							roll < SIMULATION_COUNT;
							roll++)
						{
							int skill =
								StaffSkillGenerator::generateSkill(
									constructionFacility,
									specializations[i]
								);

							results.scenario_simulations++;

							if (skill < expectedMinimum ||
								skill > expectedMaximum)
							{
								testPassed = false;
							}
						}

						TestingUtilities::recordTestResult(
							testPassed,
							stageName + " - " +
							specializationNames[i],
							results
						);
					}
				};

			// Advance construction without displaying gameplay output.
			auto advanceConstructionDays = [&](int days)
				{
					TestingUtilities::ScopedOutputCapture capture;

					for (int day = 0; day < days; day++)
					{
						constructionFacility.advanceDay();
					}
				};

			// Define independent expected recruitment bonuses.
			//
			// Order:
			// Researcher, Technician, Containment Specialist,
			// Security Officer, Medical Officer, Mission Specialist,
			// Engineer.

			constexpr int BASELINE_BONUSES[7] =
			{
				0, 0, 0, 0, 0, 0, 0
			};

			constexpr int POWER_LEVEL_ONE_BONUSES[7] =
			{
				0, 2, 0, 0, 0, 0, 1
			};

			constexpr int POWER_ONE_QUARTERS_BONUSES[7] =
			{
				1, 3, 1, 1, 1, 1, 2
			};

			constexpr int POWER_TWO_QUARTERS_BONUSES[7] =
			{
				1, 5, 1, 1, 1, 1, 3
			};

			// ================= Baseline Recruitment =================

			verifyRecruitmentStage(
				"Construction Baseline",
				0,
				false,
				BASELINE_BONUSES
			);

			// ================= Simultaneous Construction ===========

			// Initiate both construction projects.
			bool powerStarted = false;
			bool quartersStarted = false;

			{
				TestingUtilities::ScopedOutputCapture capture;

				powerStarted =
					constructionFacility.startFacilityUpgrade(0) ==
					UpgradeStartResult::Success;

				quartersStarted =
					constructionFacility.startDepartmentConstruction(3);
			}

			TestingUtilities::recordTestResult(
				powerStarted && quartersStarted,
				"Simultaneous Recruitment Construction Started",
				results
			);

			if (powerStarted && quartersStarted)
			{
				// Neither project should provide recruitment bonuses.
				verifyRecruitmentStage(
					"Simultaneous Construction Active",
					0,
					false,
					BASELINE_BONUSES
				);

				// Advance two days. Both projects remain incomplete.
				advanceConstructionDays(2);

				verifyRecruitmentStage(
					"Simultaneous Construction In Progress",
					0,
					false,
					BASELINE_BONUSES
				);

				// Complete Power Infrastructure Level 1.
				advanceConstructionDays(1);

				// Personnel Quarters should remain incomplete.
				verifyRecruitmentStage(
					"Power Level One Completed",
					1,
					false,
					POWER_LEVEL_ONE_BONUSES
				);

				// Complete Personnel Quarters.
				advanceConstructionDays(2);

				verifyRecruitmentStage(
					"Personnel Quarters Completed",
					1,
					true,
					POWER_ONE_QUARTERS_BONUSES
				);

				// ================= Subsequent Upgrade ===============

				// Initiate Power Infrastructure Level 2.
				bool secondUpgradeStarted = false;

				{
					TestingUtilities::ScopedOutputCapture capture;

					secondUpgradeStarted =
						constructionFacility.startFacilityUpgrade(0) ==
						UpgradeStartResult::Success;
				}

				TestingUtilities::recordTestResult(
					secondUpgradeStarted,
					"Power Level Two Construction Started",
					results
				);

				if (secondUpgradeStarted)
				{
					// Preserve completed recruitment bonuses while
					// the subsequent upgrade remains incomplete.
					verifyRecruitmentStage(
						"Power Level Two Construction Active",
						1,
						true,
						POWER_ONE_QUARTERS_BONUSES
					);

					// Advance two days without completing the upgrade.
					advanceConstructionDays(2);

					verifyRecruitmentStage(
						"Power Level Two Construction In Progress",
						1,
						true,
						POWER_ONE_QUARTERS_BONUSES
					);

					// Complete Power Infrastructure Level 2.
					advanceConstructionDays(1);

					verifyRecruitmentStage(
						"Power Level Two Completed",
						2,
						true,
						POWER_TWO_QUARTERS_BONUSES
					);
				}
			}
		}
	}

	// ============================================================
	//              DAILY OPERATIONS LIFECYCLE TESTS
	// ============================================================

	// Verify the consolidated daily operations record lifecycle.
	void testDailyOperationsLifecycle(TestResults& results)
	{
		TestingUtilities::displayTestSuiteHeader(
			"DAILY OPERATIONS LIFECYCLE TESTS"
		);

		Facility facility;
		Facility independent_facility;

		// --------------------------------------------------
		// INITIAL REPORT STATE
		// Verify that a newly created Facility has no
		// available or finalized daily operations report.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"INITIAL REPORT STATE"
		);

		const DailyOperationsRecord& record =
			facility.getDailyOperationsRecord();

		TestingUtilities::recordTestResult(
			record.operationalDay == 0 &&
			!record.reportAvailable &&
			!record.reportFinalized &&
			!record.saveAttempted &&
			!record.saveSuccessful,
			"Initial Daily Operations Report State",
			results
		);

		// --------------------------------------------------
		// PREMATURE FINALIZATION
		// Verify that a report cannot be finalized before
		// an operational day has been initialized.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"PREMATURE FINALIZATION"
		);

		facility.finalizeDailyOperationsRecord(true);

		TestingUtilities::recordTestResult(
			!record.reportAvailable &&
			!record.reportFinalized &&
			!record.saveAttempted,
			"Premature Report Finalization Rejected",
			results
		);

		// --------------------------------------------------
		// OPENING RESOURCE BALANCES
		// Verify that advancing the day captures all four
		// resource balances before daily processing begins.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"OPENING RESOURCE BALANCES"
		);

		const int opening_day = facility.getCurrentDay();
		const int opening_credits = facility.getCredits();
		const int opening_power = facility.getPower();
		const int opening_stability =
			facility.getFacilityStability();
		const int opening_research =
			facility.getResearchPoints();

		// Advance the facility without displaying gameplay output.
		{
			TestingUtilities::ScopedOutputCapture capture;

			facility.advanceDay();
		}

		TestingUtilities::recordTestResult(
			record.openingResources.credits == opening_credits &&
			record.openingResources.power == opening_power &&
			record.openingResources.facilityStability ==
			opening_stability &&
			record.openingResources.researchPoints ==
			opening_research,
			"Daily Operations Opening Resource Balances",
			results
		);

		TestingUtilities::displayNumericDiagnostic(
			"Opening Credits",
			record.openingResources.credits
		);

		TestingUtilities::displayNumericDiagnostic(
			"Opening Power",
			record.openingResources.power
		);

		TestingUtilities::displayNumericDiagnostic(
			"Opening Facility Stability",
			record.openingResources.facilityStability
		);

		TestingUtilities::displayNumericDiagnostic(
			"Opening Research Points",
			record.openingResources.researchPoints
		);

		// --------------------------------------------------
		// OPERATIONAL DAY IDENTIFICATION
		// Verify that the report identifies the correct day
		// and remains unavailable until finalization.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"OPERATIONAL DAY IDENTIFICATION"
		);

		TestingUtilities::recordTestResult(
			record.operationalDay == opening_day + 1 &&
			record.operationalDay == facility.getCurrentDay() &&
			!record.reportAvailable &&
			!record.reportFinalized &&
			!record.saveAttempted,
			"Daily Operations Day Identification",
			results
		);

		// --------------------------------------------------
		// CLOSING RESOURCE BALANCES
		// Verify that closing balances include resource
		// changes generated by external daily systems.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"CLOSING RESOURCE BALANCES"
		);

		// Simulate resource changes from external daily systems.
		facility.adjustCredits(125);
		facility.adjustPower(7);
		facility.adjustFacilityStability(-2);
		facility.addResearchPoints(15);

		facility.captureDailyOperationsClosingState();

		TestingUtilities::recordTestResult(
			record.closingResources.credits ==
			facility.getCredits() &&
			record.closingResources.power ==
			facility.getPower() &&
			record.closingResources.facilityStability ==
			facility.getFacilityStability() &&
			record.closingResources.researchPoints ==
			facility.getResearchPoints() &&
			!record.reportAvailable &&
			!record.reportFinalized,
			"Daily Operations Closing Resource Balances",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Credits",
			record.openingResources.credits,
			record.closingResources.credits
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Power",
			record.openingResources.power,
			record.closingResources.power
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Facility Stability",
			record.openingResources.facilityStability,
			record.closingResources.facilityStability
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Research Points",
			record.openingResources.researchPoints,
			record.closingResources.researchPoints
		);

		// --------------------------------------------------
		// CLOSING OPERATIONAL TOTALS
		// Verify that the report captures accurate registry,
		// construction, technology, and mission totals.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"CLOSING OPERATIONAL TOTALS"
		);

		TestingUtilities::recordTestResult(
			record.registeredAnomalies ==
			static_cast<int>(facility.getAnomalies().size()) &&
			record.registeredPersonnel ==
			facility.getStaffCount() &&
			record.activeUpgradeProjects == 0 &&
			record.activeDepartmentProjects == 0 &&
			record.activeTechnologyProjects == 0 &&
			record.activeMissions == 0 &&
			record.unlockedTechnologies == 0,
			"Daily Operations Closing Registry Totals",
			results
		);

		// --------------------------------------------------
		// SUCCESSFUL FINALIZATION
		// Verify that successful save finalization makes
		// the completed operations report available.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"SUCCESSFUL FINALIZATION"
		);

		facility.finalizeDailyOperationsRecord(true);

		TestingUtilities::recordTestResult(
			record.reportAvailable &&
			record.reportFinalized &&
			record.saveAttempted &&
			record.saveSuccessful,
			"Successful Daily Operations Finalization",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Report Available",
			record.reportAvailable
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Report Finalized",
			record.reportFinalized
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Save Attempted",
			record.saveAttempted
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Save Successful",
			record.saveSuccessful
		);

		// --------------------------------------------------
		// REPEATED FINALIZATION
		// Verify that repeated finalization cannot overwrite
		// the original successful continuity result.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"REPEATED FINALIZATION"
		);

		// Attempt to overwrite the original successful result.
		facility.finalizeDailyOperationsRecord(false);

		TestingUtilities::recordTestResult(
			record.reportAvailable &&
			record.reportFinalized &&
			record.saveAttempted &&
			record.saveSuccessful,
			"Repeated Report Finalization Rejected",
			results
		);

		// --------------------------------------------------
		// READ-ONLY REPORT ACCESS
		// Verify that retrieving the operations report does
		// not modify the operational day or resource balances.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"READ-ONLY REPORT ACCESS"
		);

		const int day_before_access =
			facility.getCurrentDay();

		const int credits_before_access =
			facility.getCredits();

		const int power_before_access =
			facility.getPower();

		const int stability_before_access =
			facility.getFacilityStability();

		const int research_before_access =
			facility.getResearchPoints();

		const DailyOperationsRecord& retrieved_record =
			facility.getDailyOperationsRecord();

		TestingUtilities::recordTestResult(
			&retrieved_record == &record &&
			facility.getCurrentDay() == day_before_access &&
			facility.getCredits() == credits_before_access &&
			facility.getPower() == power_before_access &&
			facility.getFacilityStability() ==
			stability_before_access &&
			facility.getResearchPoints() ==
			research_before_access,
			"Read-Only Daily Operations Record Access",
			results
		);

		// --------------------------------------------------
		// CONSECUTIVE DAY RESET
		// Verify that advancing another day resets the report
		// and captures the new opening resource balances.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"CONSECUTIVE DAY RESET"
		);

		const int previous_day = record.operationalDay;

		{
			TestingUtilities::ScopedOutputCapture capture;

			facility.advanceDay();
		}

		TestingUtilities::recordTestResult(
			record.operationalDay == previous_day + 1 &&
			!record.reportAvailable &&
			!record.reportFinalized &&
			!record.saveAttempted &&
			!record.saveSuccessful &&
			record.openingResources.credits ==
			credits_before_access &&
			record.openingResources.power ==
			power_before_access &&
			record.openingResources.facilityStability ==
			stability_before_access &&
			record.openingResources.researchPoints ==
			research_before_access &&
			record.closingResources.credits == 0 &&
			record.closingResources.power == 0 &&
			record.closingResources.facilityStability == 0 &&
			record.closingResources.researchPoints == 0,
			"Consecutive Daily Operations Record Reset",
			results
		);

		// --------------------------------------------------
		// FAILED SAVE FINALIZATION
		// Verify that an unsuccessful save does not prevent
		// access to the completed operations report.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"FAILED SAVE FINALIZATION"
		);

		facility.captureDailyOperationsClosingState();

		// Simulate an unsuccessful automatic save.
		facility.finalizeDailyOperationsRecord(false);

		TestingUtilities::recordTestResult(
			record.reportAvailable &&
			record.reportFinalized &&
			record.saveAttempted &&
			!record.saveSuccessful,
			"Failed Save Preserves Completed Operations Report",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Report Available",
			record.reportAvailable
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Report Finalized",
			record.reportFinalized
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Save Attempted",
			record.saveAttempted
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Save Successful",
			record.saveSuccessful
		);

		// --------------------------------------------------
		// FACILITY INSTANCE ISOLATION
		// Verify that independent Facility instances maintain
		// separate daily operations records.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"FACILITY INSTANCE ISOLATION"
		);

		const DailyOperationsRecord& independent_record =
			independent_facility.getDailyOperationsRecord();

		TestingUtilities::recordTestResult(
			&independent_record != &record &&
			independent_record.operationalDay == 0 &&
			!independent_record.reportAvailable &&
			!independent_record.reportFinalized &&
			!independent_record.saveAttempted &&
			record.reportAvailable &&
			record.reportFinalized,
			"Daily Operations Facility Instance Isolation",
			results
		);

		// --------------------------------------------------
// RECORDING BOUNDARY PROTECTION
// Verify that operational resource snapshots cannot
// be captured or finalized outside valid boundaries.
// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"RECORDING BOUNDARY PROTECTION"
		);

		Facility boundary_facility;

		const DailyOperationsRecord& boundary_record =
			boundary_facility.getDailyOperationsRecord();

		// Attempt closing-state capture before initialization.
		boundary_facility.captureDailyOperationsClosingState();

		TestingUtilities::recordTestResult(
			boundary_record.operationalDay == 0 &&
			boundary_record.closingResources.credits == 0 &&
			boundary_record.closingResources.power == 0 &&
			boundary_record.closingResources.facilityStability == 0 &&
			boundary_record.closingResources.researchPoints == 0 &&
			boundary_record.registeredAnomalies == 0 &&
			boundary_record.resourceTransactions.empty() &&
			!boundary_record.reportAvailable &&
			!boundary_record.reportFinalized,
			"Closing Capture Before Initialization Rejected",
			results
		);

		// Initialize an operational day.
		{
			TestingUtilities::ScopedOutputCapture capture;

			boundary_facility.advanceDay();
		}

		// Attempt finalization before closing resource recording.
		boundary_facility.finalizeDailyOperationsRecord(true);

		TestingUtilities::recordTestResult(
			!boundary_record.reportAvailable &&
			!boundary_record.reportFinalized &&
			!boundary_record.saveAttempted &&
			!boundary_record.saveSuccessful,
			"Finalization During Active Recording Rejected",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Report Finalized",
			boundary_record.reportFinalized
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Save Attempted",
			boundary_record.saveAttempted
		);

		// Capture the transaction count before another mutation.
		const std::size_t transactions_before_mutation =
			boundary_record.resourceTransactions.size();

		const int credits_before_mutation =
			boundary_facility.getCredits();

		// Verify that rejected finalization does not stop recording.
		boundary_facility.adjustCredits(
			100,
			"Recording Boundary Test"
		);

		const bool transaction_recorded =
			boundary_record.resourceTransactions.size() ==
			transactions_before_mutation + 1;

		TestingUtilities::recordTestResult(
			transaction_recorded&&
			boundary_record.resourceTransactions.back().source ==
			"Recording Boundary Test" &&
			boundary_record.resourceTransactions.back().previousAmount ==
			credits_before_mutation &&
			boundary_record.resourceTransactions.back().actualChange ==
			100 &&
			boundary_record.resourceTransactions.back().currentAmount ==
			credits_before_mutation + 100,
			"Recording Continues After Rejected Finalization",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Additional Transaction Recorded",
			transaction_recorded
		);

		// Close the operational recording normally.
		boundary_facility.captureDailyOperationsClosingState();

		// Preserve the original closing resource snapshot.
		const DailyResourceBalance original_closing =
			boundary_record.closingResources;

		const std::size_t original_transaction_count =
			boundary_record.resourceTransactions.size();

		// --------------------------------------------------
		// POST-CLOSING RESOURCE ISOLATION
		// Verify that manual resource changes cannot modify
		// the completed operational transaction ledger.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"POST-CLOSING RESOURCE ISOLATION"
		);

		// Simulate resource changes outside the operational day.
		boundary_facility.adjustCredits(-50);
		boundary_facility.adjustPower(5);
		boundary_facility.adjustFacilityStability(-3);
		boundary_facility.addResearchPoints(10);

		TestingUtilities::recordTestResult(
			boundary_record.resourceTransactions.size() ==
			original_transaction_count &&
			boundary_facility.getCredits() ==
			original_closing.credits - 50 &&
			boundary_facility.getPower() ==
			original_closing.power + 5 &&
			boundary_facility.getFacilityStability() ==
			original_closing.facilityStability - 3 &&
			boundary_facility.getResearchPoints() ==
			original_closing.researchPoints + 10,
			"Manual Resource Mutations Excluded After Closing",
			results
		);

		TestingUtilities::displayNumericDiagnostic(
			"Original Transaction Count",
			static_cast<int>(original_transaction_count)
		);

		TestingUtilities::displayNumericDiagnostic(
			"Current Transaction Count",
			static_cast<int>(
				boundary_record.resourceTransactions.size())
		);

		// Define a reusable closing snapshot verification.
		const auto closingSnapshotPreserved = [&]()
			{
				return
					boundary_record.closingResources.credits ==
					original_closing.credits &&
					boundary_record.closingResources.power ==
					original_closing.power &&
					boundary_record.closingResources.facilityStability ==
					original_closing.facilityStability &&
					boundary_record.closingResources.researchPoints ==
					original_closing.researchPoints;
			};

		// Attempt to overwrite the original closing balances.
		boundary_facility.captureDailyOperationsClosingState();

		TestingUtilities::recordTestResult(
			closingSnapshotPreserved() &&
			boundary_record.resourceTransactions.size() ==
			original_transaction_count &&
			!boundary_record.reportFinalized,
			"Repeated Closing Resource Capture Rejected",
			results
		);

		TestingUtilities::displayNumericDiagnostic(
			"Recorded Closing Credits",
			boundary_record.closingResources.credits
		);

		TestingUtilities::displayNumericDiagnostic(
			"Current Facility Credits",
			boundary_facility.getCredits()
		);

		// --------------------------------------------------
		// FINALIZED SNAPSHOT PROTECTION
		// Verify that finalized reports preserve their
		// original balances, transactions, and save result.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"FINALIZED SNAPSHOT PROTECTION"
		);

		boundary_facility.finalizeDailyOperationsRecord(true);

		// Simulate another manual expenditure after finalization.
		boundary_facility.adjustCredits(-25);

		// Attempt to overwrite the finalized report.
		boundary_facility.captureDailyOperationsClosingState();
		boundary_facility.finalizeDailyOperationsRecord(false);

		TestingUtilities::recordTestResult(
			closingSnapshotPreserved() &&
			boundary_record.resourceTransactions.size() ==
			original_transaction_count &&
			boundary_record.reportAvailable &&
			boundary_record.reportFinalized &&
			boundary_record.saveAttempted &&
			boundary_record.saveSuccessful,
			"Finalized Operational Resource Snapshot Preserved",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Closing Snapshot Preserved",
			closingSnapshotPreserved()
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Original Save Result Preserved",
			boundary_record.saveSuccessful
		);
	}

	// ============================================================
	//              DAILY RESOURCE TRANSACTION TESTS
	// ============================================================

	// Verify resource transaction accuracy and lifecycle isolation.
	void testDailyResourceTransactions(TestResults& results)
	{
		TestingUtilities::displayTestSuiteHeader(
			"DAILY RESOURCE TRANSACTION TESTS"
		);

		Facility facility;
		Facility independent_facility;

		const DailyOperationsRecord& record =
			facility.getDailyOperationsRecord();

		// Verify the most recently recorded transaction.
		const auto verifyTransaction =
			[&record](
				const std::string& source,
				const std::string& resource_name,
				int previous_amount,
				int requested_change,
				int actual_change,
				int current_amount
				)
			{
				if (record.resourceTransactions.empty())
				{
					return false;
				}

				const DailyResourceTransaction& transaction =
					record.resourceTransactions.back();

				return transaction.source == source &&
					transaction.resourceName == resource_name &&
					transaction.previousAmount == previous_amount &&
					transaction.requestedChange == requested_change &&
					transaction.actualChange == actual_change &&
					transaction.currentAmount == current_amount;
			};

		// Display the most recently recorded resource transaction.
		const auto displayTransaction = [&record]()
			{
				if (record.resourceTransactions.empty())
				{
					return;
				}

				const DailyResourceTransaction& transaction =
					record.resourceTransactions.back();

				std::cout << "    Source: "
					<< transaction.source << '\n';

				TestingUtilities::displayTransitionDiagnostic(
					transaction.resourceName,
					transaction.previousAmount,
					transaction.currentAmount
				);

				TestingUtilities::displayNumericDiagnostic(
					"Requested Change",
					transaction.requestedChange
				);

				TestingUtilities::displayNumericDiagnostic(
					"Actual Change",
					transaction.actualChange
				);
			};

		// --------------------------------------------------
		// INITIAL RECORDING ISOLATION
		// Verify that manual resource adjustments are excluded
		// before daily transaction recording begins.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"INITIAL RECORDING ISOLATION"
		);

		facility.adjustPower(10, "Manual Power Adjustment");
		facility.adjustCredits(25, "Manual Credit Adjustment");
		facility.adjustFacilityStability(-5, "Manual Stability");
		facility.addResearchPoints(50, "Manual Research");

		TestingUtilities::recordTestResult(
			record.resourceTransactions.empty(),
			"Manual Transactions Excluded Before Daily Operations",
			results
		);

		displayTransaction();

		// --------------------------------------------------
		// DAILY RECORDING ACTIVATION
		// Verify that advancing the operational day activates
		// resource transaction recording.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"DAILY RECORDING ACTIVATION"
		);

		{
			TestingUtilities::ScopedOutputCapture capture;

			facility.advanceDay();
		}

		TestingUtilities::recordTestResult(
			!record.resourceTransactions.empty(),
			"Daily Resource Transaction Recording Activated",
			results
		);

		displayTransaction();

		// --------------------------------------------------
		// POSITIVE POWER ADJUSTMENT
		// Verify that power generation records the requested
		// change and resulting power balance.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"POSITIVE POWER ADJUSTMENT"
		);

		const auto initial_transaction_count =
			record.resourceTransactions.size();

		int previous_power = facility.getPower();

		facility.adjustPower(20, "Test Power Generation");

		TestingUtilities::recordTestResult(
			record.resourceTransactions.size() ==
			initial_transaction_count + 1 &&
			verifyTransaction(
				"Test Power Generation",
				"Power",
				previous_power,
				20,
				20,
				previous_power + 20
			),
			"Positive Power Transaction Accuracy",
			results
		);

		displayTransaction();

		// --------------------------------------------------
		// POWER MINIMUM BOUNDARY
		// Verify that power depletion records the actual loss
		// without reducing the resource balance below zero.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"POWER MINIMUM BOUNDARY"
		);

		previous_power = facility.getPower();

		facility.adjustPower(
			-(previous_power + 10),
			"Test Power Depletion"
		);

		TestingUtilities::recordTestResult(
			facility.getPower() == 0 &&
			verifyTransaction(
				"Test Power Depletion",
				"Power",
				previous_power,
				-(previous_power + 10),
				-previous_power,
				0
			),
			"Power Transaction Minimum Boundary",
			results
		);

		displayTransaction();

		// --------------------------------------------------
		// POSITIVE CREDIT ADJUSTMENT
		// Verify that credit awards are accurately attributed
		// and recorded in the resource transaction ledger.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"POSITIVE CREDIT ADJUSTMENT"
		);

		int previous_credits = facility.getCredits();

		facility.adjustCredits(250, "Test Credit Award");

		TestingUtilities::recordTestResult(
			verifyTransaction(
				"Test Credit Award",
				"Credits",
				previous_credits,
				250,
				250,
				previous_credits + 250
			),
			"Positive Credit Transaction Accuracy",
			results
		);

		displayTransaction();

		// --------------------------------------------------
		// CREDIT MINIMUM BOUNDARY
		// Verify that credit depletion records the actual
		// expenditure without producing a negative balance.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"CREDIT MINIMUM BOUNDARY"
		);

		previous_credits = facility.getCredits();

		facility.adjustCredits(
			-(previous_credits + 50),
			"Test Credit Depletion"
		);

		TestingUtilities::recordTestResult(
			facility.getCredits() == 0 &&
			verifyTransaction(
				"Test Credit Depletion",
				"Credits",
				previous_credits,
				-(previous_credits + 50),
				-previous_credits,
				0
			),
			"Credit Transaction Minimum Boundary",
			results
		);

		displayTransaction();

		// --------------------------------------------------
		// STABILITY MAXIMUM BOUNDARY
		// Verify that stability restoration records the actual
		// improvement when the maximum boundary is reached.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"STABILITY MAXIMUM BOUNDARY"
		);

		int previous_stability =
			facility.getFacilityStability();

		facility.adjustFacilityStability(
			110 - previous_stability,
			"Test Stability Restoration"
		);

		TestingUtilities::recordTestResult(
			facility.getFacilityStability() == 100 &&
			verifyTransaction(
				"Test Stability Restoration",
				"Facility Stability",
				previous_stability,
				110 - previous_stability,
				100 - previous_stability,
				100
			),
			"Stability Transaction Maximum Boundary",
			results
		);

		displayTransaction();

		// --------------------------------------------------
		// ZERO ACTUAL RESOURCE CHANGE
		// Verify that valid transactions remain recorded when
		// resource boundaries prevent an actual change.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"ZERO ACTUAL RESOURCE CHANGE"
		);

		const auto before_zero_actual =
			record.resourceTransactions.size();

		facility.adjustFacilityStability(
			10,
			"Test Stability At Maximum"
		);

		TestingUtilities::recordTestResult(
			record.resourceTransactions.size() ==
			before_zero_actual + 1 &&
			verifyTransaction(
				"Test Stability At Maximum",
				"Facility Stability",
				100,
				10,
				0,
				100
			),
			"Valid Zero Actual Change Transaction Preserved",
			results
		);

		displayTransaction();

		// --------------------------------------------------
		// STABILITY MINIMUM BOUNDARY
		// Verify that facility stability cannot fall below
		// zero and that the actual penalty is recorded.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"STABILITY MINIMUM BOUNDARY"
		);

		facility.adjustFacilityStability(
			-110,
			"Test Stability Depletion"
		);

		TestingUtilities::recordTestResult(
			facility.getFacilityStability() == 0 &&
			verifyTransaction(
				"Test Stability Depletion",
				"Facility Stability",
				100,
				-110,
				-100,
				0
			),
			"Stability Transaction Minimum Boundary",
			results
		);

		displayTransaction();

		// --------------------------------------------------
		// RESEARCH CONTRIBUTION
		// Verify that valid research generation produces
		// an accurately attributed resource transaction.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"RESEARCH CONTRIBUTION"
		);

		int previous_research =
			facility.getResearchPoints();

		facility.addResearchPoints(
			40,
			"Test Research Generation"
		);

		TestingUtilities::recordTestResult(
			verifyTransaction(
				"Test Research Generation",
				"Research Points",
				previous_research,
				40,
				40,
				previous_research + 40
			),
			"Research Contribution Transaction Accuracy",
			results
		);

		displayTransaction();

		// --------------------------------------------------
		// RESEARCH EXPENDITURE
		// Verify that successful research expenditures record
		// the correct deduction and remaining balance.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"RESEARCH EXPENDITURE"
		);

		previous_research =
			facility.getResearchPoints();

		const bool research_spent =
			facility.spendResearchPoints(
				25,
				"Test Research Expenditure"
			);

		TestingUtilities::recordTestResult(
			research_spent &&
			verifyTransaction(
				"Test Research Expenditure",
				"Research Points",
				previous_research,
				-25,
				-25,
				previous_research - 25
			),
			"Research Expenditure Transaction Accuracy",
			results
		);

		displayTransaction();

		// --------------------------------------------------
		// INVALID RESEARCH CONTRIBUTIONS
		// Verify that zero and negative contributions do not
		// modify the research balance or transaction ledger.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"INVALID RESEARCH CONTRIBUTIONS"
		);

		const auto before_invalid_research =
			record.resourceTransactions.size();

		previous_research =
			facility.getResearchPoints();

		facility.addResearchPoints(0, "Invalid Zero Research");
		facility.addResearchPoints(-10, "Invalid Negative Research");

		TestingUtilities::recordTestResult(
			record.resourceTransactions.size() ==
			before_invalid_research &&
			facility.getResearchPoints() == previous_research,
			"Invalid Research Contributions Excluded",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Research Points",
			previous_research,
			facility.getResearchPoints()
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Transaction Count",
			static_cast<int>(before_invalid_research),
			static_cast<int>(record.resourceTransactions.size())
		);

		// --------------------------------------------------
		// REJECTED RESEARCH EXPENDITURES
		// Verify that invalid and unaffordable expenditures
		// are rejected without recording transactions.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"REJECTED RESEARCH EXPENDITURES"
		);

		const bool zero_cost_accepted =
			facility.spendResearchPoints(
				0,
				"Invalid Zero Cost"
			);

		const bool negative_cost_accepted =
			facility.spendResearchPoints(
				-10,
				"Invalid Negative Cost"
			);

		const bool excessive_cost_accepted =
			facility.spendResearchPoints(
				previous_research + 1,
				"Insufficient Research"
			);

		TestingUtilities::recordTestResult(
			!zero_cost_accepted &&
			!negative_cost_accepted &&
			!excessive_cost_accepted &&
			record.resourceTransactions.size() ==
			before_invalid_research &&
			facility.getResearchPoints() == previous_research,
			"Rejected Research Expenditures Excluded",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Zero Cost Accepted",
			zero_cost_accepted
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Negative Cost Accepted",
			negative_cost_accepted
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Excessive Cost Accepted",
			excessive_cost_accepted
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Research Points",
			previous_research,
			facility.getResearchPoints()
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Transaction Count",
			static_cast<int>(before_invalid_research),
			static_cast<int>(record.resourceTransactions.size())
		);

		// --------------------------------------------------
		// CHRONOLOGICAL TRANSACTION ORDERING
		// Verify that resource transactions retain their
		// original execution order and source attribution.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"CHRONOLOGICAL TRANSACTION ORDERING"
		);

		const std::vector<std::string> expected_sources =
		{
			"Test Power Generation",
			"Test Power Depletion",
			"Test Credit Award",
			"Test Credit Depletion",
			"Test Stability Restoration",
			"Test Stability At Maximum",
			"Test Stability Depletion",
			"Test Research Generation",
			"Test Research Expenditure"
		};

		bool chronological_order_correct =
			record.resourceTransactions.size() ==
			initial_transaction_count + expected_sources.size();

		if (chronological_order_correct)
		{
			for (std::size_t i = 0;
				i < expected_sources.size();
				++i)
			{
				if (record.resourceTransactions[
					initial_transaction_count + i
				].source != expected_sources[i])
				{
					chronological_order_correct = false;
					break;
				}
			}
		}

		TestingUtilities::recordTestResult(
			chronological_order_correct,
			"Chronological Transaction Ordering",
			results
		);

		TestingUtilities::displayNumericDiagnostic(
			"Expected Transaction Count",
			static_cast<int>(
				initial_transaction_count + expected_sources.size()
				)
		);

		TestingUtilities::displayNumericDiagnostic(
			"Actual Transaction Count",
			static_cast<int>(record.resourceTransactions.size())
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Chronological Order Preserved",
			chronological_order_correct
		);

		// --------------------------------------------------
		// RESOURCE LEDGER RECONCILIATION
		// Verify transaction chain integrity and reconcile
		// opening balances against closing resource balances.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"RESOURCE LEDGER RECONCILIATION"
		);

		DailyResourceBalance reconciled =
			record.openingResources;

		bool transaction_chain_valid = true;

		for (const DailyResourceTransaction& transaction :
			record.resourceTransactions)
		{
			int* resource_balance = nullptr;

			if (transaction.resourceName == "Power")
			{
				resource_balance = &reconciled.power;
			}
			else if (transaction.resourceName == "Credits")
			{
				resource_balance = &reconciled.credits;
			}
			else if (transaction.resourceName ==
				"Facility Stability")
			{
				resource_balance = &reconciled.facilityStability;
			}
			else if (transaction.resourceName ==
				"Research Points")
			{
				resource_balance = &reconciled.researchPoints;
			}

			if (resource_balance == nullptr)
			{
				transaction_chain_valid = false;
				break;
			}

			if (*resource_balance != transaction.previousAmount ||
				transaction.previousAmount +
				transaction.actualChange !=
				transaction.currentAmount)
			{
				transaction_chain_valid = false;
				break;
			}

			*resource_balance += transaction.actualChange;
		}

		TestingUtilities::recordTestResult(
			transaction_chain_valid,
			"Resource Transaction Balance Chain Integrity",
			results
		);

		facility.captureDailyOperationsClosingState();

		TestingUtilities::recordTestResult(
			transaction_chain_valid &&
			reconciled.power == record.closingResources.power &&
			reconciled.credits == record.closingResources.credits &&
			reconciled.facilityStability ==
			record.closingResources.facilityStability &&
			reconciled.researchPoints ==
			record.closingResources.researchPoints,
			"Opening And Closing Resource Ledger Reconciliation",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Transaction Chain Valid",
			transaction_chain_valid
		);

		std::cout << "    Reconciled Balance -> Closing Balance\n";

		TestingUtilities::displayTransitionDiagnostic(
			"Credits",
			reconciled.credits,
			record.closingResources.credits
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Power",
			reconciled.power,
			record.closingResources.power
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Facility Stability",
			reconciled.facilityStability,
			record.closingResources.facilityStability
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Research Points",
			reconciled.researchPoints,
			record.closingResources.researchPoints
		);

		// --------------------------------------------------
		// CLOSING STATE PROTECTION
		// Verify that capturing the closing resource balances
		// prevents subsequent transactions from being recorded.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"CLOSING STATE PROTECTION"
		);

		const auto closing_transaction_count =
			record.resourceTransactions.size();

		facility.adjustPower(10, "Post Closing Power");
		facility.adjustCredits(100, "Post Closing Credits");
		facility.adjustFacilityStability(10, "Post Closing Stability");
		facility.addResearchPoints(10, "Post Closing Research");

		TestingUtilities::recordTestResult(
			record.resourceTransactions.size() ==
			closing_transaction_count &&
			!record.reportFinalized,
			"Transaction Recording Stops At Closing Capture",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Transaction Count",
			static_cast<int>(closing_transaction_count),
			static_cast<int>(record.resourceTransactions.size())
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Report Finalized",
			record.reportFinalized
		);

		// --------------------------------------------------
		// FINALIZED LEDGER PROTECTION
		// Verify that subsequent resource adjustments cannot
		// modify the finalized transaction ledger or balances.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"FINALIZED LEDGER PROTECTION"
		);

		facility.finalizeDailyOperationsRecord(true);

		facility.adjustPower(5, "Post Finalization Power");
		facility.adjustCredits(50, "Post Finalization Credits");
		facility.adjustFacilityStability(5, "Post Finalization Stability");
		facility.addResearchPoints(5, "Post Finalization Research");

		TestingUtilities::recordTestResult(
			record.reportFinalized &&
			record.resourceTransactions.size() ==
			closing_transaction_count &&
			record.closingResources.power == reconciled.power &&
			record.closingResources.credits == reconciled.credits &&
			record.closingResources.facilityStability ==
			reconciled.facilityStability &&
			record.closingResources.researchPoints ==
			reconciled.researchPoints,
			"Finalized Resource Ledger Protected",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Transaction Count",
			static_cast<int>(closing_transaction_count),
			static_cast<int>(record.resourceTransactions.size())
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Report Finalized",
			record.reportFinalized
		);

		// --------------------------------------------------
		// CONSECUTIVE DAY LEDGER RESET
		// Verify that advancing another day removes previous
		// transactions and initializes a new daily ledger.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"CONSECUTIVE DAY LEDGER RESET"
		);

		{
			TestingUtilities::ScopedOutputCapture capture;

			facility.advanceDay();
		}

		bool previous_transactions_removed = true;

		for (const DailyResourceTransaction& transaction :
			record.resourceTransactions)
		{
			if (std::find(
				expected_sources.begin(),
				expected_sources.end(),
				transaction.source
			) != expected_sources.end())
			{
				previous_transactions_removed = false;
				break;
			}
		}

		TestingUtilities::recordTestResult(
			previous_transactions_removed &&
			!record.resourceTransactions.empty() &&
			!record.reportFinalized,
			"Consecutive Day Transaction Ledger Reset",
			results
		);

		TestingUtilities::displayNumericDiagnostic(
			"Operational Day",
			record.operationalDay
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Previous Transactions Removed",
			previous_transactions_removed
		);

		TestingUtilities::displayNumericDiagnostic(
			"New Transaction Count",
			static_cast<int>(record.resourceTransactions.size())
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Report Finalized",
			record.reportFinalized
		);

		// --------------------------------------------------
		// FACILITY INSTANCE ISOLATION
		// Verify that independent Facility instances cannot
		// modify another Facility's resource transaction ledger.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"FACILITY INSTANCE ISOLATION"
		);

		const auto active_transaction_count =
			record.resourceTransactions.size();

		independent_facility.adjustCredits(
			500,
			"Independent Facility Credits"
		);

		TestingUtilities::recordTestResult(
			independent_facility.getDailyOperationsRecord()
			.resourceTransactions.empty() &&
			record.resourceTransactions.size() ==
			active_transaction_count,
			"Resource Transaction Facility Instance Isolation",
			results
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Active Facility Transaction Count",
			static_cast<int>(active_transaction_count),
			static_cast<int>(record.resourceTransactions.size())
		);

		TestingUtilities::displayNumericDiagnostic(
			"Independent Facility Transaction Count",
			static_cast<int>(
				independent_facility.getDailyOperationsRecord()
				.resourceTransactions.size()
				)
		);

		// Complete the operational lifecycle.
		facility.captureDailyOperationsClosingState();
		facility.finalizeDailyOperationsRecord(true);
	}

	// ============================================================
	//          DAILY RESOURCE ACCOUNTING BOUNDARY TESTS
	// ============================================================

	// Verify actual daily resource losses at resource boundaries.
	void testDailyResourceAccountingBoundaries(TestResults& results)
	{
		// Display the standardized test suite heading.
		TestingUtilities::displayTestSuiteHeader(
			"DAILY RESOURCE ACCOUNTING BOUNDARY TESTS"
		);

		// --------------------------------------------------
		// OPS-001: DAILY POWER CONSUMPTION
		// Verify that daily power consumption cannot exceed
		// the available power balance and that actual losses
		// are accurately recorded in the resource ledger.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"OPS-001: DAILY POWER CONSUMPTION"
		);

		const std::vector<int> power_cases =
		{
			100, 25, 10, 6, 1, 0
		};

		for (int opening_power : power_cases)
		{
			Facility facility;

			// Configure the opening power balance.
			facility.adjustPower(
				opening_power - facility.getPower()
			);

			const int expected_consumption =
				(std::min)(opening_power, 10);

			const int expected_closing_power =
				opening_power - expected_consumption;

			// Execute the normal daily facility operations.
			{
				TestingUtilities::ScopedOutputCapture capture;

				facility.advanceDay();
			}

			const DailyOperationsRecord& record =
				facility.getDailyOperationsRecord();

			// Locate the daily power consumption transaction.
			int matching_transactions = 0;
			bool transaction_correct = false;

			for (const DailyResourceTransaction& transaction :
				record.resourceTransactions)
			{
				if (transaction.source ==
					"Daily Facility Power Consumption")
				{
					matching_transactions++;

					transaction_correct =
						transaction.resourceName == "Power" &&
						transaction.previousAmount == opening_power &&
						transaction.requestedChange == -10 &&
						transaction.actualChange ==
						-expected_consumption &&
						transaction.currentAmount ==
						expected_closing_power;
				}
			}

			// Verify the resource balance, summary, and ledger.
			const bool test_passed =
				facility.getPower() == expected_closing_power &&
				record.resourceChanges.powerConsumed ==
				expected_consumption &&
				matching_transactions == 1 &&
				transaction_correct;

			TestingUtilities::recordTestResult(
				test_passed,
				"Daily Power Consumption - Opening Power " +
				std::to_string(opening_power),
				results
			);

			// Display the power consumption diagnostics.
			TestingUtilities::displayTransitionDiagnostic(
				"Power Balance",
				opening_power,
				facility.getPower()
			);

			TestingUtilities::displayNumericDiagnostic(
				"Requested Consumption",
				10
			);

			TestingUtilities::displayNumericDiagnostic(
				"Expected Consumption",
				expected_consumption
			);

			TestingUtilities::displayNumericDiagnostic(
				"Actual Consumption",
				record.resourceChanges.powerConsumed
			);

			TestingUtilities::displayNumericDiagnostic(
				"Matching Transactions",
				matching_transactions
			);

			TestingUtilities::displayBooleanDiagnostic(
				"Transaction Accurate",
				transaction_correct
			);

			std::cout << '\n';

			facility.captureDailyOperationsClosingState();
			facility.finalizeDailyOperationsRecord(true);
		}

		// --------------------------------------------------
		// OPS-002: CRITICAL ANOMALY STABILITY PENALTIES
		// Verify that individual critical anomaly penalties
		// respect the minimum facility stability boundary
		// and accurately record cumulative stability losses.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"OPS-002: CRITICAL ANOMALY STABILITY PENALTIES"
		);

		const std::vector<int> stability_cases =
		{
			100, 20, 10, 7, 5, 3, 1, 0
		};

		for (int opening_stability : stability_cases)
		{
			Facility facility;

			// Configure the opening facility stability.
			facility.adjustFacilityStability(
				opening_stability -
				facility.getFacilityStability()
			);

			// Configure both starter anomalies as critical.
			Anomaly* first_anomaly =
				facility.findAnomalyById(1);

			Anomaly* second_anomaly =
				facility.findAnomalyById(2);

			const bool setup_successful =
				first_anomaly != nullptr &&
				second_anomaly != nullptr;

			if (!setup_successful)
			{
				TestingUtilities::recordTestResult(
					false,
					"Critical Anomaly Penalties - Opening Stability " +
					std::to_string(opening_stability),
					results
				);



				continue;
			}

			// Ensure both anomalies remain critical after daily decay.
			first_anomaly->adjustStability(
				10 - first_anomaly->getStability()
			);

			second_anomaly->adjustStability(
				10 - second_anomaly->getStability()
			);

			// Capture the expected transaction sources.
			const std::string first_source =
				"Critical Anomaly Penalty | ID: " +
				std::to_string(first_anomaly->getAnomalyId()) +
				" | " +
				first_anomaly->getAnomalyName();

			const std::string second_source =
				"Critical Anomaly Penalty | ID: " +
				std::to_string(second_anomaly->getAnomalyId()) +
				" | " +
				second_anomaly->getAnomalyName();

			// Calculate the expected actual losses.
			const int first_penalty =
				(std::min)(opening_stability, 5);

			const int intermediate_stability =
				opening_stability - first_penalty;

			const int second_penalty =
				(std::min)(intermediate_stability, 5);

			const int expected_total_penalty =
				first_penalty + second_penalty;

			const int expected_closing_stability =
				opening_stability - expected_total_penalty;

			// Execute normal daily facility operations.
			{
				TestingUtilities::ScopedOutputCapture capture;

				facility.advanceDay();
			}

			const DailyOperationsRecord& record =
				facility.getDailyOperationsRecord();

			// Collect the individual critical anomaly transactions.
			std::vector<DailyResourceTransaction>
				penalty_transactions;

			for (const DailyResourceTransaction& transaction :
				record.resourceTransactions)
			{
				if (transaction.source.find(
					"Critical Anomaly Penalty | ID: "
				) == 0)
				{
					penalty_transactions.push_back(transaction);
				}
			}

			bool transactions_correct =
				penalty_transactions.size() == 2;

			if (transactions_correct)
			{
				const DailyResourceTransaction& first =
					penalty_transactions[0];

				const DailyResourceTransaction& second =
					penalty_transactions[1];

				transactions_correct =
					first.source == first_source &&
					first.resourceName == "Facility Stability" &&
					first.previousAmount == opening_stability &&
					first.requestedChange == -5 &&
					first.actualChange == -first_penalty &&
					first.currentAmount == intermediate_stability &&

					second.source == second_source &&
					second.resourceName == "Facility Stability" &&
					second.previousAmount == intermediate_stability &&
					second.requestedChange == -5 &&
					second.actualChange == -second_penalty &&
					second.currentAmount ==
					expected_closing_stability;
			}

			// Verify the resource balance, summary, and ledger.
			const bool test_passed =
				facility.getFacilityStability() ==
				expected_closing_stability &&
				record.resourceChanges.stabilityPenalties ==
				expected_total_penalty &&
				transactions_correct;

			TestingUtilities::recordTestResult(
				test_passed,
				"Critical Anomaly Penalties - Opening Stability " +
				std::to_string(opening_stability),
				results
			);

			// Display the facility stability diagnostics.
			TestingUtilities::displayTransitionDiagnostic(
				"Facility Stability",
				opening_stability,
				facility.getFacilityStability()
			);

			TestingUtilities::displayNumericDiagnostic(
				"Requested Total Penalty",
				10
			);

			TestingUtilities::displayNumericDiagnostic(
				"Expected Total Penalty",
				expected_total_penalty
			);

			TestingUtilities::displayNumericDiagnostic(
				"Actual Total Penalty",
				record.resourceChanges.stabilityPenalties
			);

			// Display each recorded critical anomaly penalty.
			for (const DailyResourceTransaction& transaction :
				penalty_transactions)
			{
				std::cout << "    Source: "
					<< transaction.source << '\n';

				TestingUtilities::displayTransitionDiagnostic(
					"Stability Balance",
					transaction.previousAmount,
					transaction.currentAmount
				);

				TestingUtilities::displayNumericDiagnostic(
					"Requested Change",
					transaction.requestedChange
				);

				TestingUtilities::displayNumericDiagnostic(
					"Actual Change",
					transaction.actualChange
				);
			}

			TestingUtilities::displayNumericDiagnostic(
				"Matching Transactions",
				static_cast<int>(penalty_transactions.size())
			);

			TestingUtilities::displayBooleanDiagnostic(
				"Transactions Accurate",
				transactions_correct
			);

			std::cout << '\n';

			facility.captureDailyOperationsClosingState();
			facility.finalizeDailyOperationsRecord(true);
		}
	}

	// ============================================================
	//              DAILY GOVERNMENT FUNDING TESTS
	// ============================================================

	// Verify government funding calculations and daily accounting.
	void Testing::testDailyGovernmentFunding(TestResults& results)
	{
		// Display the standardized test suite heading.
		TestingUtilities::displayTestSuiteHeader(
			"DAILY GOVERNMENT FUNDING TESTS"
		);

		// Initialize the master technology catalog.
		TechDatabase techDatabase;
		techDatabase.initializeCatalog();

		// Locate and validate an individual funding component.
		const auto hasComponent =
			[](
				const DailyFundingBreakdown& breakdown,
				const std::string& sourceType,
				int sourceID,
				int sourceValue,
				int fundingAmount
				)
			{
				int matchingComponents = 0;

				for (const DailyFundingComponent& component :
					breakdown.components)
				{
					if (component.sourceType == sourceType &&
						component.sourceId == sourceID &&
						component.sourceValue == sourceValue &&
						component.fundingAmount == fundingAmount &&
						!component.sourceName.empty())
					{
						matchingComponents++;
					}
				}

				return matchingComponents == 1;
			};

		// Verify that individual components reconcile with the total.
		const auto reconciles =
			[](const DailyFundingBreakdown& breakdown)
		{
			int total = 0;

			for (const DailyFundingComponent& component :
				breakdown.components)
			{
				total += component.fundingAmount;
			}

			return total == breakdown.totalFunding;
		};

		// Advance a facility day without displaying gameplay output.
		const auto advanceSilently =
			[](Facility& facility)
		{
			TestingUtilities::ScopedOutputCapture capture;

			facility.advanceDay();
		};

		// Verify that funding produces exactly one credit transaction.
		const auto verifyFundingTransaction =
			[](const Facility& facility,
				int openingCredits,
				int expectedFunding)
		{
			const DailyOperationsRecord& record =
				facility.getDailyOperationsRecord();

			int fundingTransactions = 0;
			bool validTransaction = false;

			for (const DailyResourceTransaction& transaction :
				record.resourceTransactions)
			{
				if (transaction.source != "Government Funding")
				{
					continue;
				}

				fundingTransactions++;

				validTransaction =
					transaction.resourceName == "Credits" &&
					transaction.previousAmount == openingCredits &&
					transaction.requestedChange == expectedFunding &&
					transaction.actualChange == expectedFunding &&
					transaction.currentAmount ==
					openingCredits + expectedFunding;
			}

			return fundingTransactions == 1 &&
				validTransaction &&
				record.resourceChanges.creditsReceived ==
				expectedFunding;
		};

		// Display individual government funding components
		// and reconcile them against the recorded total.
		const auto displayFundingBreakdown =
			[](const DailyFundingBreakdown& breakdown,
				int expectedFunding)
		{
			for (const DailyFundingComponent& component :
				breakdown.components)
			{
				std::cout << "    "
					<< component.sourceType
					<< " | "
					<< component.sourceName
					<< " | ID: "
					<< component.sourceId
					<< '\n';

				TestingUtilities::displayNumericDiagnostic(
					"Source Value",
					component.sourceValue
				);

				TestingUtilities::displayNumericDiagnostic(
					"Funding Contribution",
					component.fundingAmount
				);
			}

			TestingUtilities::displayNumericDiagnostic(
				"Funding Components",
				static_cast<int>(breakdown.components.size())
			);

			TestingUtilities::displayNumericDiagnostic(
				"Expected Funding",
				expectedFunding
			);

			TestingUtilities::displayNumericDiagnostic(
				"Actual Funding",
				breakdown.totalFunding
			);
		};

		// --------------------------------------------------
		// STARTER FACILITY FUNDING
		// Verify the individual funding contributions of
		// the initial anomaly registry.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"STARTER FACILITY FUNDING"
		);

		{
			Facility facility;

			const DailyFundingBreakdown breakdown =
				facility.calculateGovernmentFundingBreakdown();

			TestingUtilities::recordTestResult(
				breakdown.totalFunding == 55 &&
				facility.calculateGovernmentFunding() == 55 &&
				breakdown.components.size() == 2 &&
				reconciles(breakdown),
				"Starter facility funding reconciles to 55 credits",
				results
			);

			TestingUtilities::recordTestResult(
				hasComponent(breakdown, "Anomaly", 1, 45, 45) &&
				hasComponent(breakdown, "Anomaly", 2, 10, 10),
				"Starter anomaly funding components are accurate",
				results
			);

			displayFundingBreakdown(breakdown, 55);
		}

		// --------------------------------------------------
		// ZERO STABILITY FUNDING
		// Verify that zero-stability anomalies retain their
		// funding components and zero-value transactions.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"ZERO STABILITY FUNDING"
		);

		{
			Facility facility;

			Anomaly* first = facility.findAnomalyById(1);
			Anomaly* second = facility.findAnomalyById(2);

			const bool validAnomalies =
				first != nullptr && second != nullptr;

			if (validAnomalies)
			{
				first->adjustStability(-100);
				second->adjustStability(-100);
			}

			const DailyFundingBreakdown breakdown =
				facility.calculateGovernmentFundingBreakdown();

			TestingUtilities::recordTestResult(
				validAnomalies &&
				breakdown.totalFunding == 0 &&
				breakdown.components.size() == 2 &&
				hasComponent(breakdown, "Anomaly", 1, 0, 0) &&
				hasComponent(breakdown, "Anomaly", 2, 0, 0) &&
				reconciles(breakdown),
				"Zero-stability anomalies retain funding components",
				results
			);

			displayFundingBreakdown(breakdown, 0);

			const int openingCredits = facility.getCredits();

			advanceSilently(facility);

			TestingUtilities::recordTestResult(
				verifyFundingTransaction(
					facility,
					openingCredits,
					0
				) &&
				facility.getCredits() == openingCredits,
				"Zero funding produces one zero-value credit transaction",
				results
			);
		}

		// --------------------------------------------------
		// SECURE STORAGE FUNDING
		// Verify the additional daily funding generated
		// by the completed Secure Storage department.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"SECURE STORAGE FUNDING"
		);

		{
			Facility facility;

			std::vector<bool> departments(10, false);

			departments[0] = true;
			departments[5] = true;

			const bool restored =
				facility.restoreFacilityDepartments(
					departments,
					{}
				);

			const DailyFundingBreakdown breakdown =
				facility.calculateGovernmentFundingBreakdown();

			TestingUtilities::recordTestResult(
				restored &&
				breakdown.totalFunding == 105 &&
				breakdown.components.size() == 3 &&
				hasComponent(
					breakdown, "Department", 5, 1, 50
				) &&
				reconciles(breakdown),
				"Secure Storage contributes 50 daily credits",
				results
			);

			displayFundingBreakdown(breakdown, 105);
		}

		// --------------------------------------------------
		// FACILITY EXPANSION FUNDING
		// Verify that Facility Expansion and Secure Storage
		// provide their independent funding contributions.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"FACILITY EXPANSION FUNDING"
		);

		{
			Facility facility;

			// Facility Expansion requires every preceding department.
			const std::vector<bool> departments(10, true);

			const bool restored =
				facility.restoreFacilityDepartments(
					departments,
					{}
				);

			const DailyFundingBreakdown breakdown =
				facility.calculateGovernmentFundingBreakdown();

			TestingUtilities::recordTestResult(
				restored &&
				breakdown.totalFunding == 355 &&
				breakdown.components.size() == 4 &&
				hasComponent(
					breakdown, "Department", 5, 1, 50
				) &&
				hasComponent(
					breakdown, "Department", 9, 1, 250
				) &&
				reconciles(breakdown),
				"Facility Expansion and Secure Storage funding reconcile",
				results
			);

			displayFundingBreakdown(breakdown, 355);
		}

		// --------------------------------------------------
		// INSTITUTIONAL SUPPORT NETWORK
		// Verify funding contributions across all four
		// supported Institutional Support Network levels.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"INSTITUTIONAL SUPPORT NETWORK"
		);

		for (int level = 0; level <= 3; level++)
		{
			Facility facility;

			const std::vector<bool> departments(10, true);

			std::vector<int> upgradeLevels(8, 0);

			upgradeLevels[7] = level;

			const bool departmentsRestored =
				facility.restoreFacilityDepartments(
					departments,
					{}
				);

			const bool upgradesRestored =
				facility.restoreFacilityUpgrades(
					upgradeLevels,
					{}
				);

			const DailyFundingBreakdown breakdown =
				facility.calculateGovernmentFundingBreakdown();

			const int expectedFunding = 355 + level * 100;

			const bool validComponent =
				level == 0
				? breakdown.components.size() == 4
				: breakdown.components.size() == 5 &&
				hasComponent(
					breakdown,
					"Upgrade",
					7,
					level,
					level * 100
				);

			TestingUtilities::recordTestResult(
				departmentsRestored &&
				upgradesRestored &&
				breakdown.totalFunding == expectedFunding &&
				validComponent &&
				reconciles(breakdown),
				"Institutional Support Network funding at level " +
				std::to_string(level),
				results
			);

			displayFundingBreakdown(breakdown, expectedFunding);
		}

		// --------------------------------------------------
		// LOCKED TECHNOLOGY FUNDING
		// Verify that locked technologies do not contribute
		// to the government's daily funding allocation.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"LOCKED TECHNOLOGY FUNDING"
		);

		{
			Facility facility;

			facility.initializeTechnologies(techDatabase);

			const DailyFundingBreakdown breakdown =
				facility.calculateGovernmentFundingBreakdown();

			TestingUtilities::recordTestResult(
				facility.findTechById(31) != nullptr &&
				!facility.isTechUnlocked(31) &&
				breakdown.totalFunding == 55 &&
				breakdown.components.size() == 2 &&
				reconciles(breakdown),
				"Locked technologies provide no government funding",
				results
			);

			displayFundingBreakdown(breakdown, 55);
		}

		// --------------------------------------------------
		// UNLOCKED TECHNOLOGY FUNDING
		// Verify that unlocked funding technologies provide
		// their configured passive funding contributions.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"UNLOCKED TECHNOLOGY FUNDING"
		);

		{
			Facility facility;

			facility.initializeTechnologies(techDatabase);

			std::vector<bool> departments(10, false);

			departments[1] = true;
			departments[2] = true;

			const bool departmentsRestored =
				facility.restoreFacilityDepartments(
					departments,
					{}
				);

			const std::vector<SavedTechnologyState> savedTechnologies =
			{
				{ 31, 40, false, true,{} }
			};

			const bool technologiesRestored =
				facility.restoreTechnologies(savedTechnologies);

			const DailyFundingBreakdown breakdown =
				facility.calculateGovernmentFundingBreakdown();

			TestingUtilities::recordTestResult(
				departmentsRestored &&
				technologiesRestored &&
				facility.isTechUnlocked(31) &&
				breakdown.totalFunding == 75 &&
				breakdown.components.size() == 3 &&
				hasComponent(
					breakdown, "Technology", 31, 20, 20
				) &&
				reconciles(breakdown),
				"Unlocked AT031 contributes 20 daily credits",
				results
			);

			displayFundingBreakdown(breakdown, 75);
		}

		// --------------------------------------------------
		// COMBINED FUNDING SOURCES
		// Verify that all funding categories reconcile and
		// produce exactly one government funding deposit.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"COMBINED FUNDING SOURCES"
		);

		{
			Facility facility;

			facility.initializeTechnologies(techDatabase);

			const std::vector<bool> departments(10, true);

			std::vector<int> upgradeLevels(8, 0);

			upgradeLevels[7] = 3;

			const bool departmentsRestored =
				facility.restoreFacilityDepartments(
					departments,
					{}
				);

			const bool upgradesRestored =
				facility.restoreFacilityUpgrades(
					upgradeLevels,
					{}
				);

			const std::vector<SavedTechnologyState> savedTechnologies =
			{
				{ 31, 40, false, true,{} }
			};

			const bool technologiesRestored =
				facility.restoreTechnologies(savedTechnologies);

			const DailyFundingBreakdown breakdown =
				facility.calculateGovernmentFundingBreakdown();

			TestingUtilities::recordTestResult(
				departmentsRestored &&
				upgradesRestored &&
				technologiesRestored &&
				breakdown.totalFunding == 675 &&
				breakdown.components.size() == 6 &&
				hasComponent(breakdown, "Anomaly", 1, 45, 45) &&
				hasComponent(breakdown, "Anomaly", 2, 10, 10) &&
				hasComponent(breakdown, "Technology", 31, 20, 20) &&
				hasComponent(breakdown, "Department", 5, 1, 50) &&
				hasComponent(breakdown, "Department", 9, 1, 250) &&
				hasComponent(breakdown, "Upgrade", 7, 3, 300) &&
				reconciles(breakdown),
				"All government funding categories reconcile",
				results
			);

			displayFundingBreakdown(breakdown, 675);

			const int openingCredits = facility.getCredits();

			advanceSilently(facility);

			TestingUtilities::recordTestResult(
				verifyFundingTransaction(
					facility,
					openingCredits,
					675
				) &&
				facility.getCredits() == openingCredits + 675,
				"Combined funding is deposited exactly once",
				results
			);

			TestingUtilities::displayTransitionDiagnostic(
				"Credit Balance",
				openingCredits,
				facility.getCredits()
			);

			TestingUtilities::displayNumericDiagnostic(
				"Expected Deposit",
				675
			);

			TestingUtilities::displayNumericDiagnostic(
				"Actual Deposit",
				facility.getDailyOperationsRecord()
				.resourceChanges.creditsReceived
			);
		}

		// --------------------------------------------------
		// READ-ONLY FUNDING QUERIES
		// Verify that repeated funding calculations do not
		// modify facility resources or operational records.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"READ-ONLY FUNDING QUERIES"
		);

		{
			Facility facility;

			advanceSilently(facility);

			const int credits = facility.getCredits();
			const int power = facility.getPower();
			const int research = facility.getResearchPoints();
			const int stability = facility.getFacilityStability();
			const int day = facility.getCurrentDay();

			const DailyOperationsRecord& record =
				facility.getDailyOperationsRecord();

			const std::size_t transactionCount =
				record.resourceTransactions.size();

			const int recordedFunding =
				record.governmentFunding.totalFunding;

			bool consistentResults = true;

			for (int query = 0; query < 5; query++)
			{
				const DailyFundingBreakdown breakdown =
					facility.calculateGovernmentFundingBreakdown();

				if (breakdown.totalFunding !=
					facility.calculateGovernmentFunding())
				{
					consistentResults = false;
				}
			}

			TestingUtilities::recordTestResult(
				consistentResults &&
				facility.getCredits() == credits &&
				facility.getPower() == power &&
				facility.getResearchPoints() == research &&
				facility.getFacilityStability() == stability &&
				facility.getCurrentDay() == day &&
				record.resourceTransactions.size() ==
				transactionCount &&
				record.governmentFunding.totalFunding ==
				recordedFunding,
				"Funding queries do not modify facility state or records",
				results
			);

			TestingUtilities::displayBooleanDiagnostic(
				"Funding Queries Consistent",
				consistentResults
			);

			TestingUtilities::displayTransitionDiagnostic(
				"Transaction Count",
				static_cast<int>(transactionCount),
				static_cast<int>(
					record.resourceTransactions.size()
					)
			);

			TestingUtilities::displayTransitionDiagnostic(
				"Recorded Funding",
				recordedFunding,
				record.governmentFunding.totalFunding
			);
		}

		// --------------------------------------------------
		// FUNDING SNAPSHOT PRESERVATION
		// Verify that recorded funding preserves pre-decay
		// values and is recalculated on consecutive days.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"FUNDING SNAPSHOT PRESERVATION"
		);

		{
			Facility facility;

			const int openingCredits = facility.getCredits();

			advanceSilently(facility);

			const DailyOperationsRecord& record =
				facility.getDailyOperationsRecord();

			TestingUtilities::recordTestResult(
				record.governmentFunding.totalFunding == 55 &&
				hasComponent(
					record.governmentFunding,
					"Anomaly", 1, 45, 45
				) &&
				hasComponent(
					record.governmentFunding,
					"Anomaly", 2, 10, 10
				) &&
				facility.calculateGovernmentFunding() == 47,
				"Recorded funding preserves pre-decay anomaly stability",
				results
			);

			TestingUtilities::recordTestResult(
				verifyFundingTransaction(
					facility,
					openingCredits,
					55
				),
				"Starter funding transaction reconciles with snapshot",
				results
			);

			displayFundingBreakdown(
				record.governmentFunding,
				55
			);

			TestingUtilities::displayNumericDiagnostic(
				"Current Funding After Decay",
				facility.calculateGovernmentFunding()
			);

			facility.captureDailyOperationsClosingState();
			facility.finalizeDailyOperationsRecord(true);

			TestingUtilities::recordTestResult(
				record.reportFinalized &&
				record.governmentFunding.totalFunding == 55 &&
				record.closingResources.credits -
				record.openingResources.credits == 55,
				"Finalized report preserves funding reconciliation",
				results
			);

			// Capture the next day's opening credit balance.
			const int secondDayOpeningCredits =
				facility.getCredits();

			advanceSilently(facility);

			TestingUtilities::recordTestResult(
				record.governmentFunding.totalFunding == 47 &&
				record.governmentFunding.components.size() == 2 &&
				hasComponent(
					record.governmentFunding,
					"Anomaly", 1, 42, 42
				) &&
				hasComponent(
					record.governmentFunding,
					"Anomaly", 2, 5, 5
				) &&
				!record.reportFinalized &&
				verifyFundingTransaction(
					facility,
					secondDayOpeningCredits,
					47
				),
				"Consecutive days replace and recalculate funding records",
				results
			);

			TestingUtilities::displayNumericDiagnostic(
				"Operational Day",
				record.operationalDay
			);

			displayFundingBreakdown(
				record.governmentFunding,
				47
			);

			TestingUtilities::displayBooleanDiagnostic(
				"Report Finalized",
				record.reportFinalized
			);
		}
	}


	// ============================================================
	// DAILY RESOURCE SOURCE ATTRIBUTION TESTS
	// ============================================================

	// Verify individual production resource sources and reconcile
	// the complete operational resource transaction ledger.
	void Testing::testDailyResourceSourceAttribution(
		TestResults& results)
	{
		TestingUtilities::displayTestSuiteHeader(
			"DAILY RESOURCE SOURCE ATTRIBUTION TESTS"
		);

		// Initialize the production test facility.
		Facility facility;

		TechDatabase techDatabase;
		techDatabase.initializeCatalog();

		facility.initializeTechnologies(techDatabase);

		// --------------------------------------------------
		// PRODUCTION FIXTURE INITIALIZATION
		// Configure deterministic personnel, departments,
		// upgrades, and unlocked passive technologies.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"PRODUCTION FIXTURE INITIALIZATION"
		);

		// Create deterministic personnel.
		auto researcher = std::make_unique<Researcher>(
			"Attribution Researcher", 200, 7, true
		);

		auto technician = std::make_unique<Technician>(
			"Attribution Technician", 150, 8, true
		);

		auto security = std::make_unique<SecurityOfficer>(
			"Attribution Security Officer", 200, 6, true
		);

		// Preserve individual source identifiers.
		const int researcherID = researcher->getStaffId();
		const int technicianID = technician->getStaffId();
		const int securityID = security->getStaffId();

		// Construct the expected personnel source labels.
		const std::string researcherSource =
			"Researcher | ID: " +
			std::to_string(researcherID) +
			" | Attribution Researcher";

		const std::string technicianSource =
			"Technician | ID: " +
			std::to_string(technicianID) +
			" | Attribution Technician";

		const std::string securitySource =
			"Security Officer | ID: " +
			std::to_string(securityID) +
			" | Attribution Security Officer";

		// Hire personnel before operational recording begins.
		const bool researcherHired =
			facility.hireStaff(std::move(researcher));

		const bool technicianHired =
			facility.hireStaff(std::move(technician));

		const bool securityHired =
			facility.hireStaff(std::move(security));

		// Restore completed departments.
		const std::vector<bool> departments(10, true);

		const bool departmentsRestored =
			facility.restoreFacilityDepartments(
				departments,
				{}
			);

		// Restore advanced upgrade levels.
		std::vector<int> upgradeLevels(8, 0);

		upgradeLevels[4] = 2;
		upgradeLevels[5] = 2;
		upgradeLevels[6] = 2;

		const bool upgradesRestored =
			facility.restoreFacilityUpgrades(
				upgradeLevels,
				{}
			);

		// Restore individual passive technologies.
		const std::vector<SavedTechnologyState>
			savedTechnologies =
		{
			{ 7, 80, false, true,{} },
			{ 12, 60, false, true,{} },
			{ 30, 70, false, true,{} }
		};

		const bool technologiesRestored =
			facility.restoreTechnologies(
				savedTechnologies
			);

		// Provide sufficient capacity for stability restoration.
		facility.adjustFacilityStability(-50);

		const DailyOperationsRecord& record =
			facility.getDailyOperationsRecord();

		const bool fixtureValid =
			researcherHired &&
			technicianHired &&
			securityHired &&
			departmentsRestored &&
			upgradesRestored &&
			technologiesRestored &&
			facility.getStaffCount() == 3 &&
			facility.isTechUnlocked(7) &&
			facility.isTechUnlocked(12) &&
			facility.isTechUnlocked(30) &&
			record.resourceTransactions.empty();

		TestingUtilities::recordTestResult(
			fixtureValid,
			"Production Attribution Fixture Initialized",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Researcher Hired",
			researcherHired
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Technician Hired",
			technicianHired
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Security Officer Hired",
			securityHired
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Departments Restored",
			departmentsRestored
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Upgrades Restored",
			upgradesRestored
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Technologies Restored",
			technologiesRestored
		);

		// Execute actual production daily operations.
		{
			TestingUtilities::ScopedOutputCapture capture;

			facility.advanceDay();
		}

		// Locate exactly one matching production transaction.
		const auto verifySource =
			[&record](
				const std::string& source,
				const std::string& resource,
				int requested,
				int actual
				)
			{
				int matchingTransactions = 0;
				bool validTransaction = false;

				for (const DailyResourceTransaction& transaction :
					record.resourceTransactions)
				{
					if (transaction.source != source ||
						transaction.resourceName != resource)
					{
						continue;
					}

					matchingTransactions++;

					validTransaction =
						transaction.requestedChange == requested &&
						transaction.actualChange == actual &&
						transaction.previousAmount +
						transaction.actualChange ==
						transaction.currentAmount;
				}

				return matchingTransactions == 1 &&
					validTransaction;
			};

		// Display transactions belonging to a source category.
		const auto displaySources =
			[&record](const std::string& prefix)
			{
				for (const DailyResourceTransaction& transaction :
					record.resourceTransactions)
				{
					if (transaction.source.find(prefix) != 0)
					{
						continue;
					}

					std::cout << "    Source: "
						<< transaction.source << '\n';

					TestingUtilities::displayTransitionDiagnostic(
						transaction.resourceName,
						transaction.previousAmount,
						transaction.currentAmount
					);

					TestingUtilities::displayNumericDiagnostic(
						"Requested Change",
						transaction.requestedChange
					);

					TestingUtilities::displayNumericDiagnostic(
						"Actual Change",
						transaction.actualChange
					);
				}
			};

		// --------------------------------------------------
		// INDIVIDUAL PERSONNEL ATTRIBUTION
		// Verify that each personnel contribution retains
		// its individual identity and resource amount.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"INDIVIDUAL PERSONNEL ATTRIBUTION"
		);

		TestingUtilities::recordTestResult(
			fixtureValid &&
			verifySource(
				researcherSource,
				"Research Points", 7, 7
			) &&
			verifySource(
				technicianSource,
				"Power", 8, 8
			) &&
			verifySource(
				securitySource,
				"Facility Stability", 6, 6
			),
			"Individual Personnel Resource Attribution",
			results
		);

		displaySources("Researcher |");
		displaySources("Technician |");
		displaySources("Security Officer |");

		// --------------------------------------------------
		// INDIVIDUAL TECHNOLOGY ATTRIBUTION
		// Verify independent transactions for unlocked
		// technologies that provide passive resources.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"INDIVIDUAL TECHNOLOGY ATTRIBUTION"
		);

		TestingUtilities::recordTestResult(
			fixtureValid &&
			verifySource(
				"Technology | ID: 7 | Cardiac Reactor",
				"Power", 10, 10
			) &&
			verifySource(
				"Technology | ID: 12 | Living Map",
				"Facility Stability", 3, 3
			) &&
			verifySource(
				"Technology | ID: 30 | Viewing Casket",
				"Research Points", 5, 5
			),
			"Individual Technology Resource Attribution",
			results
		);

		displaySources("Technology |");

		// --------------------------------------------------
		// DEPARTMENT RESOURCE ATTRIBUTION
		// Verify that completed departments retain their
		// independent passive resource contributions.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"DEPARTMENT RESOURCE ATTRIBUTION"
		);

		TestingUtilities::recordTestResult(
			fixtureValid &&
			verifySource(
				"Department | ID: 1 | Research Laboratory",
				"Research Points", 5, 5
			) &&
			verifySource(
				"Department | ID: 9 | Facility Expansion",
				"Power", 20, 20
			) &&
			verifySource(
				"Department | ID: 9 | Facility Expansion",
				"Research Points", 10, 10
			),
			"Individual Department Resource Attribution",
			results
		);

		displaySources("Department |");

		// --------------------------------------------------
		// ADVANCED UPGRADE ATTRIBUTION
		// Verify individual passive resource contributions
		// from completed advanced facility upgrades.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"ADVANCED UPGRADE ATTRIBUTION"
		);

		TestingUtilities::recordTestResult(
			fixtureValid &&
			verifySource(
				"Upgrade | ID: 4 | Advanced Energy Network",
				"Power", 20, 20
			) &&
			verifySource(
				"Upgrade | ID: 5 | Reinforced Containment Network",
				"Facility Stability", 10, 10
			) &&
			verifySource(
				"Upgrade | ID: 6 | Autonomous Research Network",
				"Research Points", 10, 10
			),
			"Individual Advanced Upgrade Resource Attribution",
			results
		);

		displaySources("Upgrade |");

		// --------------------------------------------------
		// PRODUCTION SOURCE COMPLETENESS
		// Verify that every operational resource transaction
		// identifies its originating production system.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"PRODUCTION SOURCE COMPLETENESS"
		);

		int unspecifiedSources = 0;

		for (const DailyResourceTransaction& transaction :
			record.resourceTransactions)
		{
			if (transaction.source.empty() ||
				transaction.source == "Unspecified")
			{
				unspecifiedSources++;
			}
		}

		TestingUtilities::recordTestResult(
			fixtureValid &&
			!record.resourceTransactions.empty() &&
			unspecifiedSources == 0,
			"Production Resource Sources Fully Attributed",
			results
		);

		TestingUtilities::displayNumericDiagnostic(
			"Recorded Transactions",
			static_cast<int>(
				record.resourceTransactions.size()
				)
		);

		TestingUtilities::displayNumericDiagnostic(
			"Unspecified Sources",
			unspecifiedSources
		);

		// --------------------------------------------------
		// INTEGRATED RESOURCE LEDGER RECONCILIATION
		// Reconstruct resource balances using actual
		// production transactions in chronological order.
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"INTEGRATED RESOURCE LEDGER RECONCILIATION"
		);

		DailyResourceBalance reconciled =
			record.openingResources;

		bool transactionChainValid = true;

		for (const DailyResourceTransaction& transaction :
			record.resourceTransactions)
		{
			int* resourceBalance = nullptr;

			if (transaction.resourceName == "Credits")
			{
				resourceBalance = &reconciled.credits;
			}
			else if (transaction.resourceName == "Power")
			{
				resourceBalance = &reconciled.power;
			}
			else if (transaction.resourceName ==
				"Facility Stability")
			{
				resourceBalance =
					&reconciled.facilityStability;
			}
			else if (transaction.resourceName ==
				"Research Points")
			{
				resourceBalance =
					&reconciled.researchPoints;
			}

			if (resourceBalance == nullptr)
			{
				transactionChainValid = false;
				break;
			}

			if (*resourceBalance !=
				transaction.previousAmount ||
				transaction.previousAmount +
				transaction.actualChange !=
				transaction.currentAmount)
			{
				transactionChainValid = false;
				break;
			}

			*resourceBalance += transaction.actualChange;
		}

		TestingUtilities::recordTestResult(
			fixtureValid &&
			transactionChainValid,
			"Integrated Production Transaction Chain Integrity",
			results
		);

		// Capture the final operational resource balances.
		facility.captureDailyOperationsClosingState();

		TestingUtilities::recordTestResult(
			fixtureValid &&
			transactionChainValid &&
			reconciled.credits ==
			record.closingResources.credits &&
			reconciled.power ==
			record.closingResources.power &&
			reconciled.facilityStability ==
			record.closingResources.facilityStability &&
			reconciled.researchPoints ==
			record.closingResources.researchPoints,
			"Integrated Production Resource Reconciliation",
			results
		);

		TestingUtilities::displayBooleanDiagnostic(
			"Transaction Chain Valid",
			transactionChainValid
		);

		std::cout
			<< "    Reconciled Balance -> Closing Balance\n";

		TestingUtilities::displayTransitionDiagnostic(
			"Credits",
			reconciled.credits,
			record.closingResources.credits
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Power",
			reconciled.power,
			record.closingResources.power
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Facility Stability",
			reconciled.facilityStability,
			record.closingResources.facilityStability
		);

		TestingUtilities::displayTransitionDiagnostic(
			"Research Points",
			reconciled.researchPoints,
			record.closingResources.researchPoints
		);

		// Complete the operational lifecycle without saving.
		facility.finalizeDailyOperationsRecord(true);
	}


	// ================= Daily Anomaly Accounting =================

	// Verify individual anomaly accounting and reconciliation.
	void Testing::testDailyAnomalyAccounting(TestResults& results)
	{
		TestingUtilities::displayTestSuiteHeader("DAILY ANOMALY ACCOUNTING");

		// Retrieve an individual anomaly monitoring record.
		const auto findRecord = [](
			const Facility& facility,
			int anomalyID
			) -> const DailyAnomalyStability*
			{
				for (const DailyAnomalyStability& report :
					facility.getDailyOperationsRecord().anomalyStability)
				{
					if (report.anomalyId == anomalyID)
					{
						return &report;
					}
				}

				return nullptr;
			};

		// Advance the operational day without gameplay output.
		const auto advanceSilently = [](Facility& facility)
			{
				TestingUtilities::ScopedOutputCapture capture;
				facility.advanceDay();
			};

		// Display an individual anomaly's accounting information.
		const auto displayAnomaly = [](
			const DailyAnomalyStability& report
			)
			{
				std::cout << "    Anomaly: "
					<< report.anomalyName << "\n";

				TestingUtilities::displayNumericDiagnostic(
					"Base Decay", report.baseDecay);

				TestingUtilities::displayNumericDiagnostic(
					"Technology Reduction",
					report.technologyDecayReduction);

				TestingUtilities::displayNumericDiagnostic(
					"Department Reduction",
					report.departmentDecayReduction);

				TestingUtilities::displayTransitionDiagnostic(
					"Daily Decay",
					report.previousStability,
					report.stabilityAfterDecay);

				TestingUtilities::displayNumericDiagnostic(
					"Actual Restoration",
					report.stabilityRestored);

				TestingUtilities::displayNumericDiagnostic(
					"Other Stability Change",
					report.otherStabilityChange);

				TestingUtilities::displayNumericDiagnostic(
					"Facility Penalty",
					report.facilityPenaltyApplied);

				TestingUtilities::displayNumericDiagnostic(
					"Final Stability",
					report.finalStability);
			};

		// ---------------- BASE DECAY CLASSIFICATIONS ------------

		TestingUtilities::displayTestScenarioHeader(
			"Base Decay Classifications");

		{
			Facility facility;

			const std::vector<Anomaly> fixtures =
			{
				Anomaly(1, "Stable Fixture", "Test", 70),
				Anomaly(2, "Unstable Fixture", "Test", 31),
				Anomaly(3, "Critical Fixture", "Test", 30),
				Anomaly(4, "Minimum Fixture", "Test", 2),
				Anomaly(5, "Zero Fixture", "Test", 0)
			};

			const bool restored =
				facility.restoreAnomalies(fixtures);

			TestingUtilities::recordTestResult(
				restored,
				"Anomaly Accounting Fixture Initialization",
				results);

			if (restored)
			{
				advanceSilently(facility);

				struct DecayExpectation
				{
					int anomalyID;
					int opening;
					std::string openingStatus;
					int baseDecay;
					int actualDecay;
					int closing;
					std::string closingStatus;
				};

				const std::vector<DecayExpectation> expected =
				{
					{ 1, 70, "Stable",   1, 1, 69, "Unstable" },
					{ 2, 31, "Unstable", 3, 3, 28, "Critical" },
					{ 3, 30, "Critical", 5, 5, 25, "Critical" },
					{ 4, 2,  "Critical", 5, 2, 0,  "Critical" },
					{ 5, 0,  "Critical", 5, 0, 0,  "Critical" }
				};

				for (const DecayExpectation& test : expected)
				{
					const DailyAnomalyStability* report =
						findRecord(facility, test.anomalyID);

					const bool passed =
						report != nullptr &&
						report->previousStability == test.opening &&
						report->previousStatus == test.openingStatus &&
						report->baseDecay == test.baseDecay &&
						report->technologyDecayReduction == 0 &&
						report->departmentDecayReduction == 0 &&
						report->stabilityLost == test.actualDecay &&
						report->stabilityAfterDecay == test.closing &&
						report->currentStability == test.closing &&
						report->currentStatus == test.closingStatus;

					TestingUtilities::recordTestResult(
						passed,
						"Individual Decay Accounting | ID: " +
						std::to_string(test.anomalyID),
						results);

					if (report != nullptr)
					{
						displayAnomaly(*report);
					}
				}

				// Verify individual critical anomaly penalties.
				bool penaltiesValid = true;
				int totalPenalty = 0;

				for (const DailyAnomalyStability& report :
					facility.getDailyOperationsRecord().anomalyStability)
				{
					const int expectedPenalty =
						report.stabilityAfterDecay <= 30 ? 5 : 0;

					if (report.facilityPenaltyApplied != expectedPenalty)
					{
						penaltiesValid = false;
					}

					totalPenalty += report.facilityPenaltyApplied;
				}

				TestingUtilities::recordTestResult(
					penaltiesValid &&
					totalPenalty == 20 &&
					totalPenalty ==
					facility.getDailyOperationsRecord()
					.resourceChanges.stabilityPenalties,
					"Individual Critical Penalty Reconciliation",
					results);

				TestingUtilities::displayNumericDiagnostic(
					"Total Critical Penalties", totalPenalty);
			}
		}

		// ---------------- CONTAINMENT MITIGATION -----------------

		TestingUtilities::displayTestScenarioHeader(
			"Containment Technology and Department Mitigation");

		for (int scenario = 0; scenario < 4; scenario++)
		{
			Facility facility;

			const bool technologyEnabled =
				scenario == 1 || scenario == 3;

			const bool departmentEnabled =
				scenario == 2 || scenario == 3;

			const std::vector<Anomaly> fixtures =
			{
				Anomaly(1, "Stable Fixture", "Test", 80),
				Anomaly(2, "Unstable Fixture", "Test", 50),
				Anomaly(3, "Critical Fixture", "Test", 20)
			};

			bool fixtureValid =
				facility.restoreAnomalies(fixtures);

			// Restore department prerequisites.
			std::vector<bool> departments(10, false);

			departments[1] = true;
			departments[2] = true;
			departments[6] = departmentEnabled;

			fixtureValid =
				facility.restoreFacilityDepartments(
					departments, {}) && fixtureValid;

			// Initialize the technology catalog.
			TechDatabase database;
			database.initializeCatalog();

			facility.initializeTechnologies(database);

			if (technologyEnabled)
			{
				const std::vector<SavedTechnologyState> saved =
				{
					{ 17, 100, false, true,{} }
				};

				fixtureValid =
					facility.restoreTechnologies(saved) &&
					fixtureValid;

				fixtureValid =
					facility.isTechUnlocked(17) &&
					fixtureValid;
			}

			bool mitigationValid = fixtureValid;

			if (fixtureValid)
			{
				advanceSilently(facility);

				const int technologyReduction =
					technologyEnabled ? 1 : 0;

				const int departmentReduction =
					departmentEnabled ? 1 : 0;

				for (const DailyAnomalyStability& report :
					facility.getDailyOperationsRecord().anomalyStability)
				{
					int expectedDecay =
						report.baseDecay -
						technologyReduction -
						departmentReduction;

					if (expectedDecay < 0)
					{
						expectedDecay = 0;
					}

					if (report.technologyDecayReduction !=
						technologyReduction ||
						report.departmentDecayReduction !=
						departmentReduction ||
						report.stabilityLost != expectedDecay ||
						report.stabilityAfterDecay !=
						report.previousStability - expectedDecay)
					{
						mitigationValid = false;
					}

					displayAnomaly(report);
				}

				mitigationValid =
					mitigationValid &&
					facility.getDailyOperationsRecord()
					.anomalyStability.size() == 3;
			}

			TestingUtilities::recordTestResult(
				mitigationValid,
				"Containment Mitigation | Scenario: " +
				std::to_string(scenario + 1),
				results);
		}

		// ---------------- SPECIALIST RESTORATION -----------------

		TestingUtilities::displayTestScenarioHeader(
			"Specialist Restoration and Target Attribution");

		{
			Facility facility;

			const std::vector<Anomaly> fixtures =
			{
				Anomaly(1, "Restoration Fixture", "Test", 95)
			};

			bool fixtureValid =
				facility.restoreAnomalies(fixtures);

			auto firstSpecialist =
				std::make_unique<ContainmentSpecialist>(
					"First Specialist", 200, 3, true);

			auto secondSpecialist =
				std::make_unique<ContainmentSpecialist>(
					"Second Specialist", 200, 10, true);

			auto thirdSpecialist =
				std::make_unique<ContainmentSpecialist>(
					"Idle Specialist", 200, 5, true);

			const int firstID = firstSpecialist->getStaffId();
			const int secondID = secondSpecialist->getStaffId();
			const int thirdID = thirdSpecialist->getStaffId();

			fixtureValid =
				facility.hireStaff(std::move(firstSpecialist)) &&
				fixtureValid;

			fixtureValid =
				facility.hireStaff(std::move(secondSpecialist)) &&
				fixtureValid;

			fixtureValid =
				facility.hireStaff(std::move(thirdSpecialist)) &&
				fixtureValid;

			TestingUtilities::recordTestResult(
				fixtureValid,
				"Specialist Restoration Fixture Initialization",
				results);

			if (fixtureValid)
			{
				advanceSilently(facility);

				const DailyAnomalyStability* report =
					findRecord(facility, 1);

				TestingUtilities::recordTestResult(
					report != nullptr &&
					report->stabilityAfterDecay == 94 &&
					report->stabilityRestored == 6 &&
					facility.getDailyOperationsRecord()
					.resourceChanges.anomalyStabilityRestored == 6,
					"Multiple Specialist Restoration Accumulation",
					results);

				bool firstValid = false;
				bool secondValid = false;
				bool idleValid = false;

				for (const DailyStaffContribution& contribution :
					facility.getDailyOperationsRecord().staffContributions)
				{
					if (contribution.staffId == firstID)
					{
						firstValid =
							contribution.targetId == 1 &&
							contribution.targetName ==
							"Restoration Fixture" &&
							contribution.baseContribution == 3 &&
							contribution.actualContribution == 3 &&
							contribution.previousTargetValue == 94 &&
							contribution.currentTargetValue == 97;
					}

					if (contribution.staffId == secondID)
					{
						secondValid =
							contribution.targetId == 1 &&
							contribution.baseContribution == 10 &&
							contribution.actualContribution == 3 &&
							contribution.previousTargetValue == 97 &&
							contribution.currentTargetValue == 100;
					}

					if (contribution.staffId == thirdID)
					{
						idleValid =
							contribution.targetId == -1 &&
							contribution.actualContribution == 0 &&
							contribution.contributionAmount == 0 &&
							contribution.activityStatus ==
							"No Maintenance Required";
					}
				}

				TestingUtilities::recordTestResult(
					firstValid,
					"Specialist Target and Restoration Attribution",
					results);

				TestingUtilities::recordTestResult(
					secondValid,
					"Specialist Restoration Maximum Clamping",
					results);

				TestingUtilities::recordTestResult(
					idleValid,
					"Idle Specialist Activity Retention",
					results);

				if (report != nullptr)
				{
					displayAnomaly(*report);
				}

				facility.captureDailyOperationsClosingState();

				report = findRecord(facility, 1);

				TestingUtilities::recordTestResult(
					report != nullptr &&
					report->finalStability == 100 &&
					report->finalStatus == "Stable",
					"Specialist Restoration Closing State",
					results);
			}
		}

		// ---------------- RANDOM EVENT ACCOUNTING ----------------

		TestingUtilities::displayTestScenarioHeader(
			"Deterministic Random Event Accounting");

		{
			Facility facility;

			const std::vector<Anomaly> fixtures =
			{
				Anomaly(1, "Upper Boundary", "Test", 100),
				Anomaly(2, "Lower Boundary", "Test", 5)
			};

			const bool fixtureValid =
				facility.restoreAnomalies(fixtures);

			TestingUtilities::recordTestResult(
				fixtureValid,
				"Random Event Fixture Initialization",
				results);

			if (fixtureValid)
			{
				advanceSilently(facility);

				// Apply a deterministic event using production
				// stability mutation and event recording interfaces.
				const auto applyEvent = [&facility](
					int eventID,
					int requestedChange,
					const std::string& eventName
					)
					{
						DailyRandomEvent event{};

						event.eventId = eventID;
						event.eventName = eventName;
						event.eventDescription =
							"Deterministic accounting fixture.";

						event.beneficial = requestedChange > 0;
						event.consequences =
							"Individual anomaly stability changed.";

						for (int anomalyID : {1, 2})
						{
							Anomaly* anomaly =
								facility.findAnomalyById(anomalyID);

							if (anomaly == nullptr)
							{
								continue;
							}

							DailyRandomEventAnomalyChange change{};

							change.anomalyId = anomalyID;
							change.anomalyName =
								anomaly->getAnomalyName();

							change.previousStability =
								anomaly->getStability();

							change.requestedChange =
								requestedChange;

							anomaly->adjustStability(requestedChange);

							change.currentStability =
								anomaly->getStability();

							change.actualChange =
								change.currentStability -
								change.previousStability;

							event.anomalyChanges.push_back(change);
						}

						facility.recordDailyRandomEvent(event);
					};

				applyEvent(5, 10, "THE QUIET INTERVAL");

				const DailyAnomalyStability* upper =
					findRecord(facility, 1);

				const DailyAnomalyStability* lower =
					findRecord(facility, 2);

				TestingUtilities::recordTestResult(
					upper != nullptr &&
					lower != nullptr &&
					upper->otherStabilityChange == 1 &&
					lower->otherStabilityChange == 10,
					"Positive Event Actual Stability Attribution",
					results);

				// Repeat the positive event to verify zero-change
				// retention for an anomaly already at maximum.
				applyEvent(5, 10, "THE QUIET INTERVAL");

				const auto& positiveEvents =
					facility.getDailyOperationsRecord().randomEvents;

				TestingUtilities::recordTestResult(
					positiveEvents.size() == 2 &&
					positiveEvents.back().anomalyChanges.size() == 2 &&
					positiveEvents.back().anomalyChanges[0]
					.requestedChange == 10 &&
					positiveEvents.back().anomalyChanges[0]
					.actualChange == 0,
					"Zero Actual Event Change Retention",
					results);

				applyEvent(10, -10, "CONTAINMENT RESONANCE");

				upper = findRecord(facility, 1);
				lower = findRecord(facility, 2);

				TestingUtilities::recordTestResult(
					upper != nullptr &&
					lower != nullptr &&
					upper->otherStabilityChange == -9 &&
					lower->otherStabilityChange == 10,
					"Negative Event Signed Stability Attribution",
					results);

				// Verify emergency broadcast retention.
				const auto& record =
					facility.getDailyOperationsRecord();

				TestingUtilities::recordTestResult(
					record.randomEvents.size() == 3 &&
					record.randomEventMessages.size() == 3 &&
					record.randomEvents.back().eventId == 10 &&
					record.randomEvents.back().eventName ==
					"CONTAINMENT RESONANCE" &&
					!record.randomEvents.back().beneficial &&
					!record.randomEvents.back()
					.eventDescription.empty() &&
					!record.randomEvents.back().consequences.empty(),
					"Emergency Broadcast Information Retention",
					results);

				// Verify that an event change without an opening
				// monitoring record is retained independently.
				DailyRandomEvent additionalEvent{};

				additionalEvent.eventId = 5;
				additionalEvent.eventName =
					"Additional Anomaly Fixture";

				additionalEvent.beneficial = true;

				DailyRandomEventAnomalyChange additionalChange{};

				additionalChange.anomalyId = 99;
				additionalChange.anomalyName =
					"Unmonitored Anomaly Fixture";

				additionalChange.previousStability = 40;
				additionalChange.requestedChange = 10;
				additionalChange.actualChange = 10;
				additionalChange.currentStability = 50;

				additionalEvent.anomalyChanges.push_back(
					additionalChange);

				facility.recordDailyRandomEvent(additionalEvent);

				TestingUtilities::recordTestResult(
					findRecord(facility, 99) == nullptr &&
					record.anomalyStability.size() == 2 &&
					record.randomEvents.size() == 4 &&
					record.randomEvents.back()
					.anomalyChanges.size() == 1 &&
					record.randomEvents.back()
					.anomalyChanges[0].anomalyId == 99,
					"Unmonitored Event Anomaly Separation",
					results);

				// Capture final anomaly stability and reconcile
				// every opening-day anomaly.
				facility.captureDailyOperationsClosingState();

				bool reconciliationValid =
					record.anomalyStability.size() == 2;

				for (const DailyAnomalyStability& report :
					record.anomalyStability)
				{
					const Anomaly* anomaly =
						facility.findAnomalyById(report.anomalyId);

					const int expectedFinal =
						report.previousStability -
						report.stabilityLost +
						report.stabilityRestored +
						report.otherStabilityChange;

					if (anomaly == nullptr ||
						report.finalStability != expectedFinal ||
						report.finalStability !=
						anomaly->getStability() ||
						report.finalStatus != anomaly->getStatus())
					{
						reconciliationValid = false;
					}

					displayAnomaly(report);

					TestingUtilities::displayNumericDiagnostic(
						"Expected Final Stability", expectedFinal);
				}

				TestingUtilities::recordTestResult(
					reconciliationValid,
					"Individual Final Anomaly Reconciliation",
					results);

				// Verify that closing capture prevents further
				// event recording.
				const auto eventCount = record.randomEvents.size();

				facility.recordDailyRandomEvent(additionalEvent);

				TestingUtilities::recordTestResult(
					record.randomEvents.size() == eventCount,
					"Closing Anomaly Record Protection",
					results);

				facility.finalizeDailyOperationsRecord(true);

				facility.recordDailyRandomEvent(additionalEvent);

				TestingUtilities::recordTestResult(
					record.reportFinalized &&
					record.randomEvents.size() == eventCount,
					"Finalized Anomaly Record Protection",
					results);

				// Verify that the next operational day clears
				// previous event accounting.
				advanceSilently(facility);

				bool resetValid =
					record.randomEvents.empty() &&
					record.randomEventMessages.empty() &&
					!record.reportFinalized;

				for (const DailyAnomalyStability& report :
					record.anomalyStability)
				{
					if (report.otherStabilityChange != 0)
					{
						resetValid = false;
					}
				}

				TestingUtilities::recordTestResult(
					resetValid,
					"Next Day Anomaly Accounting Reset",
					results);
			}
		}
	}


	// ================= Narrative Communication Tests ============

	// Verify narrative registry integrity, transmission scheduling,
	// independent progression, and communication state restoration.
	void testNarrativeCommunications(TestResults& results)
	{
		TestingUtilities::displayTestSuiteHeader(
			"NARRATIVE COMMUNICATION SYSTEM"
		);

		// ================= Expected Narrative Configuration =====

		struct ExpectedTransmission
		{
			int messageID;
			const char* sender;
			const char* title;
			int earliestDay;
			int prerequisiteID;
			bool requiresAsphodel;
		};

		// Define independent expectations for the approved narrative.
		const ExpectedTransmission expected[] =
		{
			{ 1, "AX000", "An Unexpected Introduction", 2, 0, false },
			{ 2, "AX000", "Occupational Hazards", 5, 1, false },
			{ 3, "AX000", "A Familiar Face", 10, 2, false },
			{ 5, "AX000", "Unintended Behavior", 15, 3, false },
			{ 6, "AX000", "A Matter of Perspective", 20, 5, false },
			{ 7, "AX000", "Creative Differences", 25, 6, false },
			{ 8, "AX000", "An Interesting Contradiction", 30, 7, false },
			{ 9, "AX000", "Endings", 35, 8, false },

			{ 4, "AX008", "It Was in the Cards", 1, 0, true },
			{ 10, "AX008", "Seventy-Eight", 7, 4, true },
			{ 11, "AX008", "The Kindness of Silence", 12, 10, true },
			{ 12, "AX008", "The Reflection", 17, 11, true },
			{ 13, "AX008", "The Unchosen Path", 22, 12, true },
			{ 14, "AX008", "The Weight of Knowing", 27, 13, true },
			{ 15, "AX008", "The Unnamed", 32, 14, true },
			{ 16, "AX008", "What Remains", 40, 15, true }
		};

		// ================= Reusable Test Helpers =================

		// Determine whether a specific transmission was delivered.
		const auto isDelivered =
			[](SecretConsole& console, int messageID)
			{
				const AX000Message* message =
					console.messageDatabase.getMessageByID(messageID);

				return message != nullptr &&
					message->getIsDelivered();
			};

		// Determine whether a transmission is delivered and read.
		const auto isRead =
			[](SecretConsole& console, int messageID)
			{
				const AX000Message* message =
					console.messageDatabase.getMessageByID(messageID);

				return message != nullptr &&
					message->getIsDelivered() &&
					message->getHasBeenRead();
			};

		// Mark an available transmission as read.
		const auto readMessage =
			[](SecretConsole& console, int messageID)
			{
				AX000Message* message =
					console.messageDatabase.getMessageByID(messageID);

				if (message == nullptr ||
					!message->getIsDelivered())
				{
					return false;
				}

				message->markAsRead();

				return message->getHasBeenRead();
			};

		// Count delivered transmissions for a specific sender.
		const auto countDelivered =
			[](const SecretConsole& console,
				const std::string& sender)
			{
				int count = 0;

				for (const AX000Message& message :
					console.messageDatabase.getMessages())
				{
					if (message.getSenderID() == sender &&
						message.getIsDelivered())
					{
						count++;
					}
				}

				return count;
			};

		// ================= Registry Integrity ====================

		{
			SecretConsole console;

			const auto& messages =
				console.messageDatabase.getMessages();

			TestingUtilities::recordTestResult(
				messages.size() == 16,
				"Narrative Registry Contains Sixteen Transmissions",
				results
			);

			bool uniqueIDs = true;
			bool initialStatesValid = true;

			int applemanCount = 0;
			int asphodelCount = 0;

			for (const AX000Message& message : messages)
			{
				int matchingIDs = 0;

				for (const AX000Message& candidate : messages)
				{
					if (candidate.getMessageID() ==
						message.getMessageID())
					{
						matchingIDs++;
					}
				}

				if (matchingIDs != 1)
				{
					uniqueIDs = false;
				}

				if (message.getIsDelivered() ||
					message.getHasBeenRead())
				{
					initialStatesValid = false;
				}

				if (message.getSenderID() == "AX000")
				{
					applemanCount++;
				}
				else if (message.getSenderID() == "AX008")
				{
					asphodelCount++;
				}
			}

			TestingUtilities::recordTestResult(
				uniqueIDs,
				"Narrative Transmission IDs Are Unique",
				results
			);

			TestingUtilities::recordTestResult(
				applemanCount == 8 && asphodelCount == 8,
				"Narrative Sender Distribution",
				results
			);

			TestingUtilities::recordTestResult(
				initialStatesValid &&
				!console.hasBeenAccessed() &&
				!console.messageDatabase.hasUnreadMessages() &&
				console.messageDatabase.getUnreadMessageCount() == 0,
				"Initial Communication State",
				results
			);

			// Verify each approved transmission independently.
			for (const ExpectedTransmission& entry : expected)
			{
				const AX000Message* message =
					console.messageDatabase.getMessageByID(
						entry.messageID
					);

				TestingUtilities::recordTestResult(
					message != nullptr &&
					message->getSenderID() == entry.sender &&
					message->getMessageTitle() == entry.title &&
					!message->getMessageText().empty(),
					"Transmission Metadata: MSG-" +
					std::to_string(entry.messageID),
					results
				);
			}
		}

		// ================= Schedule Integrity ====================

		{
			bool scheduleValid = true;

			// Verify the production schedule against the
			// independently defined narrative expectations.
			const auto validateSchedule =
				[&](const auto& rules, bool requiresAsphodel)
				{
					int ruleCount = 0;

					for (const auto& rule : rules)
					{
						ruleCount++;

						int matchingEntries = 0;

						for (const ExpectedTransmission& entry :
							expected)
						{
							if (entry.messageID == rule.messageID &&
								entry.earliestDay == rule.earliestDay &&
								entry.prerequisiteID ==
								rule.prerequisiteMessageID &&
								entry.requiresAsphodel ==
								rule.requiresAsphodel &&
								rule.requiresAsphodel ==
								requiresAsphodel)
							{
								matchingEntries++;
							}
						}

						if (matchingEntries != 1)
						{
							scheduleValid = false;
						}

						int matchingRules = 0;

						for (const auto& candidate : rules)
						{
							if (candidate.messageID == rule.messageID)
							{
								matchingRules++;
							}
						}

						if (matchingRules != 1)
						{
							scheduleValid = false;
						}
					}

					if (ruleCount != 8)
					{
						scheduleValid = false;
					}
				};

			validateSchedule(
				CommunicationSchedule::applemanRules,
				false
			);

			validateSchedule(
				CommunicationSchedule::asphodelRules,
				true
			);

			TestingUtilities::recordTestResult(
				scheduleValid,
				"Narrative Schedule Configuration Integrity",
				results
			);
		}

		// ================= Terminal Access Prerequisite ==========

		{
			SecretConsole console;

			// Even late-game scheduling must not deliver messages
			// before the restricted terminal has been accessed.
			console.processDailyCommunications(40, true);

			TestingUtilities::recordTestResult(
				countDelivered(console, "AX000") == 0 &&
				countDelivered(console, "AX008") == 0 &&
				!console.messageDatabase.hasUnreadMessages(),
				"Undiscovered Terminal Prevents Delivery",
				results
			);

			console.restoreAccessState(true);

			console.processDailyCommunications(40, true);

			TestingUtilities::recordTestResult(
				console.hasBeenAccessed() &&
				isDelivered(console, 1) &&
				isDelivered(console, 4) &&
				console.messageDatabase.getUnreadMessageCount() == 2,
				"Terminal Access Enables Eligible Transmissions",
				results
			);
		}

		// ================= Delivery Boundaries ===================

		// Verify each transmission before and at its earliest day.
		for (const ExpectedTransmission& entry : expected)
		{
			SecretConsole console;

			console.restoreAccessState(true);

			bool prerequisitesRestored = true;

			// Restore all earlier messages from this sender as
			// delivered and read to isolate the date requirement.
			for (const ExpectedTransmission& previous : expected)
			{
				if (std::string(previous.sender) != entry.sender ||
					previous.earliestDay >= entry.earliestDay)
				{
					continue;
				}

				AX000Message* message =
					console.messageDatabase.getMessageByID(
						previous.messageID
					);

				if (message == nullptr ||
					!message->restoreMessageState(true, true))
				{
					prerequisitesRestored = false;
				}
			}

			console.processDailyCommunications(
				entry.earliestDay - 1,
				entry.requiresAsphodel
			);

			const bool prematureDeliveryPrevented =
				!isDelivered(console, entry.messageID);

			console.processDailyCommunications(
				entry.earliestDay,
				entry.requiresAsphodel
			);

			TestingUtilities::recordTestResult(
				prerequisitesRestored &&
				prematureDeliveryPrevented &&
				isDelivered(console, entry.messageID) &&
				!isRead(console, entry.messageID),
				"Delivery Date Boundary: MSG-" +
				std::to_string(entry.messageID),
				results
			);
		}

		// ================= Read Prerequisites ====================

		// Verify every transmission that depends on an earlier
		// message being delivered and read.
		for (const ExpectedTransmission& entry : expected)
		{
			if (entry.prerequisiteID == 0)
			{
				continue;
			}

			SecretConsole console;

			console.restoreAccessState(true);

			bool fixtureValid = true;

			// Restore earlier messages, leaving the immediate
			// prerequisite undelivered.
			for (const ExpectedTransmission& previous : expected)
			{
				if (std::string(previous.sender) != entry.sender ||
					previous.earliestDay >= entry.earliestDay ||
					previous.messageID == entry.prerequisiteID)
				{
					continue;
				}

				AX000Message* message =
					console.messageDatabase.getMessageByID(
						previous.messageID
					);

				if (message == nullptr ||
					!message->restoreMessageState(true, true))
				{
					fixtureValid = false;
				}
			}

			// Scheduling may deliver the prerequisite, but must
			// not deliver its dependent transmission.
			console.processDailyCommunications(
				entry.earliestDay,
				entry.requiresAsphodel
			);

			const bool missingPrerequisiteBlocked =
				!isDelivered(console, entry.messageID);

			// Explicitly establish a delivered but unread state.
			AX000Message* prerequisite =
				console.messageDatabase.getMessageByID(
					entry.prerequisiteID
				);

			if (prerequisite == nullptr ||
				!prerequisite->restoreMessageState(true, false))
			{
				fixtureValid = false;
			}

			console.processDailyCommunications(
				entry.earliestDay,
				entry.requiresAsphodel
			);

			const bool unreadPrerequisiteBlocked =
				!isDelivered(console, entry.messageID);

			const bool prerequisiteRead =
				readMessage(console, entry.prerequisiteID);

			console.processDailyCommunications(
				entry.earliestDay,
				entry.requiresAsphodel
			);

			TestingUtilities::recordTestResult(
				fixtureValid &&
				missingPrerequisiteBlocked &&
				unreadPrerequisiteBlocked &&
				prerequisiteRead &&
				isDelivered(console, entry.messageID),
				"Read Prerequisite: MSG-" +
				std::to_string(entry.messageID),
				results
			);
		}

		// ================= Asphodel Unlock Requirement ===========

		{
			SecretConsole console;

			console.restoreAccessState(true);

			console.processDailyCommunications(40, false);

			TestingUtilities::recordTestResult(
				isDelivered(console, 1) &&
				countDelivered(console, "AX008") == 0,
				"Asphodel Unlock Required for Initial Delivery",
				results
			);

			console.processDailyCommunications(40, true);

			TestingUtilities::recordTestResult(
				isDelivered(console, 4) &&
				countDelivered(console, "AX008") == 1,
				"Asphodel Unlock Enables Initial Transmission",
				results
			);
		}

		// Verify that every subsequent Asphodel transmission
		// also respects the unlock requirement.
		for (const ExpectedTransmission& entry : expected)
		{
			if (!entry.requiresAsphodel ||
				entry.prerequisiteID == 0)
			{
				continue;
			}

			SecretConsole console;

			console.restoreAccessState(true);

			bool fixtureValid = true;

			for (const ExpectedTransmission& previous : expected)
			{
				if (!previous.requiresAsphodel ||
					previous.earliestDay >= entry.earliestDay)
				{
					continue;
				}

				AX000Message* message =
					console.messageDatabase.getMessageByID(
						previous.messageID
					);

				if (message == nullptr ||
					!message->restoreMessageState(true, true))
				{
					fixtureValid = false;
				}
			}

			console.processDailyCommunications(
				entry.earliestDay,
				false
			);

			const bool lockedDeliveryPrevented =
				!isDelivered(console, entry.messageID);

			console.processDailyCommunications(
				entry.earliestDay,
				true
			);

			TestingUtilities::recordTestResult(
				fixtureValid &&
				lockedDeliveryPrevented &&
				isDelivered(console, entry.messageID),
				"Asphodel Authorization: MSG-" +
				std::to_string(entry.messageID),
				results
			);
		}

		// ================= Independent Narrative Progression =====

		{
			SecretConsole console;

			console.restoreAccessState(true);

			console.processDailyCommunications(7, true);

			const bool applemanRead =
				readMessage(console, 1);

			// Leave Asphodel's initial transmission unread.
			console.processDailyCommunications(8, true);

			TestingUtilities::recordTestResult(
				applemanRead &&
				isDelivered(console, 2) &&
				isDelivered(console, 4) &&
				!isRead(console, 4) &&
				!isDelivered(console, 10),
				"Appleman Progresses Independently of Asphodel",
				results
			);
		}

		{
			SecretConsole console;

			console.restoreAccessState(true);

			console.processDailyCommunications(7, true);

			const bool asphodelRead =
				readMessage(console, 4);

			// Leave Appleman's initial transmission unread.
			console.processDailyCommunications(8, true);

			TestingUtilities::recordTestResult(
				asphodelRead &&
				isDelivered(console, 10) &&
				isDelivered(console, 1) &&
				!isRead(console, 1) &&
				!isDelivered(console, 2),
				"Asphodel Progresses Independently of Appleman",
				results
			);
		}

		// ================= Duplicate Delivery Prevention =========

		{
			SecretConsole console;

			console.restoreAccessState(true);

			console.processDailyCommunications(40, true);

			const int initialUnreadCount =
				console.messageDatabase.getUnreadMessageCount();

			// Repeated processing must not duplicate deliveries.
			for (int attempt = 0; attempt < 5; attempt++)
			{
				console.processDailyCommunications(40, true);
			}

			TestingUtilities::recordTestResult(
				initialUnreadCount == 2 &&
				console.messageDatabase.getUnreadMessageCount() == 2 &&
				console.messageDatabase.getMessages().size() == 16 &&
				countDelivered(console, "AX000") == 1 &&
				countDelivered(console, "AX008") == 1,
				"Repeated Scheduling Prevents Duplicate Delivery",
				results
			);

			const bool firstRead = readMessage(console, 1);

			console.processDailyCommunications(40, true);

			TestingUtilities::recordTestResult(
				firstRead &&
				isRead(console, 1) &&
				isDelivered(console, 2) &&
				!isRead(console, 2) &&
				console.messageDatabase.getUnreadMessageCount() == 2,
				"Repeated Scheduling Preserves Archived State",
				results
			);

			// Attempt to insert a duplicate registry entry.
			console.messageDatabase.addMessage(
				AX000Message(
					1,
					"AX000",
					"Duplicate Test",
					"Duplicate transmission content."
				)
			);

			const AX000Message* original =
				console.messageDatabase.getMessageByID(1);

			TestingUtilities::recordTestResult(
				console.messageDatabase.getMessages().size() == 16 &&
				original != nullptr &&
				original->getMessageTitle() ==
				"An Unexpected Introduction" &&
				original->getHasBeenRead(),
				"Duplicate Registry Entry Rejected",
				results
			);
		}

		// ================= Complete Narrative Progression ========

		{
			SecretConsole console;

			console.restoreAccessState(true);

			bool progressionValid = true;

			// Simulate normal daily progression while reading
			// all available communications after delivery.
			for (int day = 1; day <= 40; day++)
			{
				console.processDailyCommunications(day, true);

				for (const ExpectedTransmission& entry : expected)
				{
					const bool expectedDelivery =
						day >= entry.earliestDay;

					if (isDelivered(console, entry.messageID) !=
						expectedDelivery)
					{
						progressionValid = false;
					}

					if (expectedDelivery &&
						!readMessage(console, entry.messageID))
					{
						progressionValid = false;
					}
				}
			}

			TestingUtilities::recordTestResult(
				progressionValid,
				"Complete Forty-Day Narrative Progression",
				results
			);

			TestingUtilities::recordTestResult(
				countDelivered(console, "AX000") == 8 &&
				isRead(console, 9),
				"Complete Appleman Narrative Sequence",
				results
			);

			TestingUtilities::recordTestResult(
				countDelivered(console, "AX008") == 8 &&
				isRead(console, 16),
				"Complete Asphodel Narrative Sequence",
				results
			);

			bool allArchived = true;

			for (const ExpectedTransmission& entry : expected)
			{
				if (!isRead(console, entry.messageID))
				{
					allArchived = false;
				}
			}

			TestingUtilities::recordTestResult(
				allArchived &&
				console.messageDatabase.getUnreadMessageCount() == 0 &&
				!console.messageDatabase.hasUnreadMessages(),
				"Complete Narrative Archive Integrity",
				results
			);

			// Further scheduling must preserve the completed archive.
			console.processDailyCommunications(100, true);

			bool archivePreserved = true;

			for (const ExpectedTransmission& entry : expected)
			{
				if (!isRead(console, entry.messageID))
				{
					archivePreserved = false;
				}
			}

			TestingUtilities::recordTestResult(
				archivePreserved &&
				console.messageDatabase.getMessages().size() == 16 &&
				console.messageDatabase.getUnreadMessageCount() == 0,
				"Completed Narrative Remains Stable",
				results
			);
		}

		// ================= Message State Restoration =============

		{
			AX000Message message(
				999,
				"TEST",
				"Restoration Test",
				"Communication state validation."
			);

			TestingUtilities::recordTestResult(
				message.restoreMessageState(false, false) &&
				!message.getIsDelivered() &&
				!message.getHasBeenRead(),
				"Restore Undelivered Transmission",
				results
			);

			TestingUtilities::recordTestResult(
				message.restoreMessageState(true, false) &&
				message.getIsDelivered() &&
				!message.getHasBeenRead(),
				"Restore Unread Transmission",
				results
			);

			TestingUtilities::recordTestResult(
				message.restoreMessageState(true, true) &&
				message.getIsDelivered() &&
				message.getHasBeenRead(),
				"Restore Archived Transmission",
				results
			);

			TestingUtilities::recordTestResult(
				!message.restoreMessageState(false, true) &&
				message.getIsDelivered() &&
				message.getHasBeenRead(),
				"Reject Invalid Communication Restoration State",
				results
			);
		}

		// ================= Instance Isolation ====================

		{
			SecretConsole firstConsole;
			SecretConsole secondConsole;

			firstConsole.restoreAccessState(true);

			firstConsole.processDailyCommunications(40, true);

			TestingUtilities::recordTestResult(
				firstConsole.hasBeenAccessed() &&
				firstConsole.messageDatabase.getUnreadMessageCount() == 2 &&
				!secondConsole.hasBeenAccessed() &&
				secondConsole.messageDatabase.getUnreadMessageCount() == 0 &&
				countDelivered(secondConsole, "AX000") == 0 &&
				countDelivered(secondConsole, "AX008") == 0,
				"Independent Communication Instance Isolation",
				results
			);
		}
	}


	// ================= Intelligence Mission Tests ==============

	// Verify mission catalog integrity, operational classification,
	// mission lifecycle, and persistent mission state restoration.
	void testIntelligenceMissions(TestResults& results)
	{
		TestingUtilities::displayTestSuiteHeader(
			"INTELLIGENCE MISSION SYSTEM"
		);

		MissionDatabase database;

		const auto& missions = database.getMissions();

		// ================= Catalog Integrity =====================

		TestingUtilities::recordTestResult(
			missions.size() == 200,
			"Complete Mission Catalog Contains 200 Missions",
			results
		);

		int standardCount = 0;
		int intelligenceCount = 0;

		bool uniqueIDs = true;
		bool classificationValid = true;
		bool configurationValid = true;
		bool initialStatesValid = true;
		bool discoveryConfigurationValid = true;

		// Track the occurrence of every expected mission ID.
		std::vector<int> idOccurrences(201, 0);

		for (const Mission& mission : missions)
		{
			const int missionID = mission.getMissionID();

			// Validate the mission ID before accessing the vector.
			if (missionID < 1 || missionID > 200)
			{
				uniqueIDs = false;
				classificationValid = false;
			}
			else
			{
				idOccurrences[missionID]++;

				const MissionType expectedType =
					missionID <= 100
					? MissionType::Standard
					: MissionType::Intelligence;

				if (mission.getMissionType() != expectedType)
				{
					classificationValid = false;
				}
			}

			// Count missions belonging to each classification.
			if (mission.getMissionType() == MissionType::Standard)
			{
				standardCount++;
			}
			else if (mission.getMissionType() ==
				MissionType::Intelligence)
			{
				intelligenceCount++;
			}
			else
			{
				classificationValid = false;
			}

			// Verify mission configuration boundaries.
			if (mission.getMissionName().empty() ||
				mission.getMissionDescription().empty() ||
				mission.getMissionLocation().empty() ||
				mission.getRequiredStaff() < 1 ||
				mission.getRequiredStaff() > 8 ||
				mission.getDuration() < 1 ||
				mission.getDifficulty() < 1 ||
				mission.getDifficulty() > 5 ||
				mission.getCreditReward() < 0 ||
				mission.getResearchReward() < 0)
			{
				configurationValid = false;
			}

			// Verify initial mission lifecycle states.
			if (mission.getIsActive() ||
				mission.getIsCompleted() ||
				mission.getRewardsProcessed() ||
				mission.getOutcome() != MissionOutcome::Pending ||
				mission.canProcessRewards())
			{
				initialStatesValid = false;
			}

			// Verify outcome-dependent discovery probabilities.
			const DiscoveryRewardConfig& discovery =
				mission.getDiscoveryReward();

			if (discovery.successChance < 0 ||
				discovery.successChance > 100 ||
				discovery.partialSuccessChance < 0 ||
				discovery.partialSuccessChance > 100 ||
				discovery.partialSuccessChance >
				discovery.successChance)
			{
				discoveryConfigurationValid = false;
			}
		}

		// Every mission ID must occur exactly once.
		for (int missionID = 1; missionID <= 200; missionID++)
		{
			if (idOccurrences[missionID] != 1)
			{
				uniqueIDs = false;
			}
		}

		TestingUtilities::recordTestResult(
			uniqueIDs,
			"All 200 Mission IDs Are Unique and Present",
			results
		);

		TestingUtilities::recordTestResult(
			standardCount == 100,
			"Standard Mission Catalog Contains 100 Missions",
			results
		);

		TestingUtilities::recordTestResult(
			intelligenceCount == 100,
			"Intelligence Mission Catalog Contains 100 Missions",
			results
		);

		TestingUtilities::recordTestResult(
			classificationValid,
			"Mission ID and Classification Consistency",
			results
		);

		TestingUtilities::recordTestResult(
			configurationValid,
			"Complete Mission Configuration Integrity",
			results
		);

		TestingUtilities::recordTestResult(
			initialStatesValid,
			"Complete Mission Initial State Integrity",
			results
		);

		TestingUtilities::recordTestResult(
			discoveryConfigurationValid,
			"Complete Mission Discovery Configuration Integrity",
			results
		);

		// ================= Mission Lookup ========================

		bool lookupValid = true;

		for (int missionID = 1; missionID <= 200; missionID++)
		{
			const Mission* mission =
				database.getMissionByID(missionID);

			if (mission == nullptr ||
				mission->getMissionID() != missionID)
			{
				lookupValid = false;
			}
		}

		TestingUtilities::recordTestResult(
			lookupValid,
			"Complete Mission Catalog Lookup Integrity",
			results
		);

		TestingUtilities::recordTestResult(
			database.getMissionByID(-1) == nullptr &&
			database.getMissionByID(0) == nullptr &&
			database.getMissionByID(201) == nullptr,
			"Invalid Mission IDs Rejected",
			results
		);

		// ================= Classification Boundaries =============

		const Mission* lastStandard =
			database.getMissionByID(100);

		const Mission* firstIntelligence =
			database.getMissionByID(101);

		TestingUtilities::recordTestResult(
			lastStandard != nullptr &&
			firstIntelligence != nullptr &&
			lastStandard->getMissionType() ==
			MissionType::Standard &&
			firstIntelligence->getMissionType() ==
			MissionType::Intelligence,
			"Standard and Intelligence Classification Boundary",
			results
		);

		// ================= Expanded Personnel Requirements =======

		const Mission* mission199 =
			database.getMissionByID(199);

		const Mission* mission200 =
			database.getMissionByID(200);

		TestingUtilities::recordTestResult(
			mission199 != nullptr &&
			mission199->getMissionType() ==
			MissionType::Intelligence &&
			mission199->getRequiredStaff() == 7,
			"Seven-Person Intelligence Mission Configuration",
			results
		);

		TestingUtilities::recordTestResult(
			mission200 != nullptr &&
			mission200->getMissionType() ==
			MissionType::Intelligence &&
			mission200->getRequiredStaff() == 8,
			"Eight-Person Intelligence Mission Configuration",
			results
		);

		// ================= Intelligence Mission Lifecycle ========

		// Test both classification boundaries and expanded
		// personnel requirements using independent mission copies.
		const int lifecycleMissionIDs[] =
		{
			100, 101, 199, 200
		};

		for (int missionID : lifecycleMissionIDs)
		{
			const Mission* original =
				database.getMissionByID(missionID);

			const std::string label =
				"Mission " + std::to_string(missionID) + ": ";

			TestingUtilities::recordTestResult(
				original != nullptr,
				label + "Lifecycle Fixture Available",
				results
			);

			if (original == nullptr)
			{
				continue;
			}

			// Copy the mission to preserve the original catalog.
			Mission mission = *original;

			const int duration = mission.getDuration();

			TestingUtilities::recordTestResult(
				mission.startMission() &&
				mission.getIsActive() &&
				!mission.getIsCompleted() &&
				mission.getDaysRemaining() == duration,
				label + "Successful Mission Deployment",
				results
			);

			TestingUtilities::recordTestResult(
				!mission.startMission() &&
				mission.getDaysRemaining() == duration,
				label + "Duplicate Deployment Rejected",
				results
			);

			bool progressionValid = true;

			// Advance the mission until its final operational day.
			for (int day = 1; day < duration; day++)
			{
				mission.advanceMission();

				if (!mission.getIsActive() ||
					mission.getIsCompleted() ||
					mission.getDaysRemaining() != duration - day)
				{
					progressionValid = false;
				}
			}

			TestingUtilities::recordTestResult(
				progressionValid,
				label + "Daily Progression Integrity",
				results
			);

			mission.advanceMission();

			TestingUtilities::recordTestResult(
				!mission.getIsActive() &&
				mission.getIsCompleted() &&
				mission.getDaysRemaining() == 0,
				label + "Mission Completion Integrity",
				results
			);

			TestingUtilities::recordTestResult(
				!mission.canProcessRewards(),
				label + "Pending Outcome Prevents Rewards",
				results
			);

			// Establish a deterministic successful outcome.
			mission.setOutcome(MissionOutcome::Success);

			TestingUtilities::recordTestResult(
				mission.canProcessRewards(),
				label + "Completed Mission Eligible for Rewards",
				results
			);

			TestingUtilities::recordTestResult(
				mission.markRewardsProcessed() &&
				mission.getRewardsProcessed() &&
				!mission.canProcessRewards(),
				label + "Reward Processing State Recorded",
				results
			);

			TestingUtilities::recordTestResult(
				!mission.markRewardsProcessed(),
				label + "Duplicate Reward Processing Rejected",
				results
			);

			TestingUtilities::recordTestResult(
				!mission.startMission(),
				label + "Completed Mission Cannot Be Redeployed",
				results
			);

			// Verify that completed missions cannot progress further.
			mission.advanceMission();

			TestingUtilities::recordTestResult(
				mission.getDaysRemaining() == 0 &&
				mission.getIsCompleted() &&
				mission.getRewardsProcessed() &&
				mission.getOutcome() == MissionOutcome::Success,
				label + "Completed Mission State Preserved",
				results
			);

			TestingUtilities::recordTestResult(
				!original->getIsActive() &&
				!original->getIsCompleted() &&
				!original->getRewardsProcessed(),
				label + "Original Catalog State Preserved",
				results
			);
		}

		// ================= Mission State Restoration =============

		const int restorationMissionIDs[] = { 199, 200 };

		for (int missionID : restorationMissionIDs)
		{
			const Mission* original =
				database.getMissionByID(missionID);

			if (original == nullptr)
			{
				TestingUtilities::recordTestResult(
					false,
					"Mission Restoration Fixture Missing",
					results
				);

				continue;
			}

			Mission restored = *original;

			const int remainingDays =
				restored.getDuration() - 1;

			const std::string label =
				"Mission " + std::to_string(missionID) + ": ";

			// Restore an active mission with partial progression.
			TestingUtilities::recordTestResult(
				restored.restoreMissionState(
					remainingDays,
					true,
					false,
					MissionOutcome::Pending,
					false
				) &&
				restored.getIsActive() &&
				!restored.getIsCompleted() &&
				restored.getDaysRemaining() == remainingDays &&
				restored.getOutcome() == MissionOutcome::Pending &&
				!restored.getRewardsProcessed(),
				label + "Active Mission Restoration",
				results
			);

			TestingUtilities::recordTestResult(
				restored.getMissionType() ==
				MissionType::Intelligence &&
				restored.getRequiredStaff() ==
				original->getRequiredStaff(),
				label + "Restoration Preserves Catalog Metadata",
				results
			);

			// Reject an impossible active and completed state.
			TestingUtilities::recordTestResult(
				!restored.restoreMissionState(
					remainingDays,
					true,
					true,
					MissionOutcome::Success,
					false
				),
				label + "Conflicting Lifecycle State Rejected",
				results
			);

			// Reject a remaining duration beyond the mission's limit.
			TestingUtilities::recordTestResult(
				!restored.restoreMissionState(
					restored.getDuration() + 1,
					true,
					false,
					MissionOutcome::Pending,
					false
				),
				label + "Invalid Remaining Duration Rejected",
				results
			);

			TestingUtilities::recordTestResult(
				restored.getIsActive() &&
				!restored.getIsCompleted() &&
				restored.getDaysRemaining() == remainingDays &&
				restored.getOutcome() == MissionOutcome::Pending &&
				!restored.getRewardsProcessed(),
				label + "Rejected Restoration Preserves State",
				results
			);

			// Restore a completed mission awaiting reward processing.
			TestingUtilities::recordTestResult(
				restored.restoreMissionState(
					0,
					false,
					true,
					MissionOutcome::Success,
					false
				) &&
				restored.getIsCompleted() &&
				restored.canProcessRewards(),
				label + "Unprocessed Completed Mission Restoration",
				results
			);

			// Restore a completed and fully processed mission.
			TestingUtilities::recordTestResult(
				restored.restoreMissionState(
					0,
					false,
					true,
					MissionOutcome::Success,
					true
				) &&
				restored.getIsCompleted() &&
				restored.getRewardsProcessed() &&
				!restored.canProcessRewards(),
				label + "Processed Mission Restoration",
				results
			);

			TestingUtilities::recordTestResult(
				!restored.markRewardsProcessed() &&
				!restored.startMission(),
				label + "Restored Mission Cannot Duplicate Rewards",
				results
			);
		}


		// ================= Discovery Pool Integration ===========

		{
			Facility facility;

			AnomalyDatabase anomalyDatabase;
			anomalyDatabase.initializeCatalog();

			AnomalyDiscovery discovery(
				anomalyDatabase,
				facility
			);

			const auto standard =
				discovery.getEligibleAnomalies(
					DiscoveryPool::Standard
				);

			const auto intelligence =
				discovery.getEligibleAnomalies(
					DiscoveryPool::Intelligence
				);

			const auto narrative =
				discovery.getEligibleAnomalies(
					DiscoveryPool::Narrative
				);

			TestingUtilities::recordTestResult(
				anomalyDatabase.validateDiscoveryPools(),
				"Master Discovery Pool Integrity",
				results
			);

			TestingUtilities::recordTestResult(
				!standard.empty(),
				"Standard Discovery Candidates Available",
				results
			);

			TestingUtilities::recordTestResult(
				!intelligence.empty(),
				"Intelligence Discovery Candidates Available",
				results
			);

			TestingUtilities::recordTestResult(
				!narrative.empty(),
				"Narrative Discovery Candidates Available",
				results
			);

			// Determine whether a candidate collection contains
			// a specific anomaly ID.
			const auto containsID =
				[](const std::vector<const Anomaly*>& candidates,
					int anomalyID)
				{
					for (const Anomaly* anomaly : candidates)
					{
						if (anomaly != nullptr &&
							anomaly->getAnomalyId() == anomalyID)
						{
							return true;
						}
					}

					return false;
				};

			bool standardIsolated = true;
			bool intelligenceIsolated = true;
			bool narrativeIsolated = true;

			for (const Anomaly* anomaly : standard)
			{
				if (anomaly == nullptr ||
					containsID(
						intelligence,
						anomaly->getAnomalyId()
					) ||
					containsID(
						narrative,
						anomaly->getAnomalyId()
					))
				{
					standardIsolated = false;
				}
			}

			for (const Anomaly* anomaly : intelligence)
			{
				if (anomaly == nullptr ||
					containsID(
						standard,
						anomaly->getAnomalyId()
					) ||
					containsID(
						narrative,
						anomaly->getAnomalyId()
					))
				{
					intelligenceIsolated = false;
				}
			}

			for (const Anomaly* anomaly : narrative)
			{
				if (anomaly == nullptr ||
					containsID(
						standard,
						anomaly->getAnomalyId()
					) ||
					containsID(
						intelligence,
						anomaly->getAnomalyId()
					))
				{
					narrativeIsolated = false;
				}
			}

			TestingUtilities::recordTestResult(
				standardIsolated,
				"Standard Discovery Pool Isolation",
				results
			);

			TestingUtilities::recordTestResult(
				intelligenceIsolated,
				"Intelligence Discovery Pool Isolation",
				results
			);

			TestingUtilities::recordTestResult(
				narrativeIsolated,
				"Narrative Discovery Pool Isolation",
				results
			);

			// Verify that eligible intelligence candidates belong
			// to the permanent intelligence discovery pool.
			bool membershipValid = true;

			for (const Anomaly* anomaly : intelligence)
			{
				if (anomaly == nullptr ||
					!containsID(
						anomalyDatabase.getIntelligenceDiscoveryPool(),
						anomaly->getAnomalyId()
					))
				{
					membershipValid = false;
				}
			}

			TestingUtilities::recordTestResult(
				membershipValid && !intelligence.empty(),
				"Intelligence Candidate Classification Integrity",
				results
			);

			// Verify that restricted anomalies are excluded.
			bool restrictedExcluded = true;

			const int restrictedIDs[] = { 0, 1, 2, 8 };

			for (int anomalyID : restrictedIDs)
			{
				if (containsID(standard, anomalyID) ||
					containsID(intelligence, anomalyID) ||
					containsID(narrative, anomalyID))
				{
					restrictedExcluded = false;
				}
			}

			TestingUtilities::recordTestResult(
				restrictedExcluded,
				"Restricted Anomalies Excluded from Discovery",
				results
			);

			// Verify acquisition and subsequent eligibility.
			const Anomaly* candidate =
				intelligence.empty()
				? nullptr
				: intelligence.front();

			const int initialAnomalyCount =
				static_cast<int>(facility.getAnomalies().size());

			const bool acquired =
				candidate != nullptr &&
				discovery.acquireAnomaly(*candidate, 65);

			TestingUtilities::recordTestResult(
				acquired&&
				static_cast<int>(
					facility.getAnomalies().size()
					) == initialAnomalyCount + 1,
				"Intelligence Anomaly Acquisition",
				results
			);

			const auto remaining =
				discovery.getEligibleAnomalies(
					DiscoveryPool::Intelligence
				);

			TestingUtilities::recordTestResult(
				acquired&&
				candidate != nullptr &&
				!containsID(
					remaining,
					candidate->getAnomalyId()
				) &&
				remaining.size() + 1 == intelligence.size(),
				"Collected Intelligence Anomaly Excluded",
				results
			);

			TestingUtilities::recordTestResult(
				acquired&&
				candidate != nullptr &&
				!discovery.acquireAnomaly(*candidate, 65) &&
				static_cast<int>(
					facility.getAnomalies().size()
					) == initialAnomalyCount + 1,
				"Duplicate Intelligence Acquisition Rejected",
				results
			);

			TestingUtilities::recordTestResult(
				discovery.getEligibleAnomalies(
					DiscoveryPool::Standard
				).size() == standard.size() &&
				discovery.getEligibleAnomalies(
					DiscoveryPool::Narrative
				).size() == narrative.size(),
				"Intelligence Acquisition Preserves Other Pools",
				results
			);
	    }

	    // ================= Personnel and Reward Integration =====

		{
			Facility facility;

			AnomalyDatabase anomalyDatabase;
			anomalyDatabase.initializeCatalog();

			AnomalyDiscovery discovery(
				anomalyDatabase,
				facility
			);

			FieldOperations operations(
				facility,
				discovery
			);

			// Establish sufficient resources for test recruitment.
			const bool resourcesRestored =
				facility.restoreResources(
					1,
					100,
					10000,
					100,
					0
				);

			// Restore completed departments and their prerequisites.
			std::vector<bool> departments(10, false);

			departments[0] = true; // Operations Center
			departments[3] = true; // Personnel Quarters
			departments[4] = true; // Medical Wing
			departments[5] = true; // Secure Storage
			departments[7] = true; // Intelligence Division

			const bool departmentsRestored =
				facility.restoreFacilityDepartments(
					departments,
					{}
				);

			TestingUtilities::recordTestResult(
				resourcesRestored&&
				departmentsRestored&&
				facility.isDepartmentBuilt(0) &&
				facility.isDepartmentBuilt(7),
				"Intelligence Integration Facility Initialized",
				results
			);

			// Recruit fifteen independent test personnel.
			bool recruitmentValid = true;

			for (int index = 1; index <= 15; index++)
			{
				if (!facility.hireStaff(
					std::make_unique<MissionSpecialist>(
						"INT Test Staff " +
						std::to_string(index),
						300,
						20,
						true
					)
				))
				{
					recruitmentValid = false;
				}
			}

			const auto roster = facility.getStaffRoster();

			TestingUtilities::recordTestResult(
				recruitmentValid&&
				roster.size() == 15,
				"Fifteen Intelligence Test Personnel Recruited",
				results
			);

			std::vector<int> sevenPersonTeam;
			std::vector<int> eightPersonTeam;

			bool rosterValid = roster.size() == 15;

			// Separate personnel into two independent teams.
			for (const Staff* staff : roster)
			{
				if (staff == nullptr)
				{
					rosterValid = false;
					continue;
				}

				if (sevenPersonTeam.size() < 7)
				{
					sevenPersonTeam.push_back(
						staff->getStaffId()
					);
				}
				else
				{
					eightPersonTeam.push_back(
						staff->getStaffId()
					);
				}
			}

			TestingUtilities::recordTestResult(
				rosterValid&&
				sevenPersonTeam.size() == 7 &&
				eightPersonTeam.size() == 8,
				"Independent Intelligence Teams Prepared",
				results
			);

			Mission* firstMission =
				operations.getMissionDatabase().getMissionByID(199);

			Mission* secondMission =
				operations.getMissionDatabase().getMissionByID(200);

			const bool fixturesAvailable =
				firstMission != nullptr &&
				secondMission != nullptr &&
				rosterValid &&
				sevenPersonTeam.size() == 7 &&
				eightPersonTeam.size() == 8;

			TestingUtilities::recordTestResult(
				fixturesAvailable,
				"Intelligence Integration Mission Fixtures",
				results
			);

			// Prevent invalid fixture access if setup failed.
			if (fixturesAvailable)
			{
				const bool firstRegistered =
					facility.registerMissionAssignment(199);

				const bool secondRegistered =
					facility.registerMissionAssignment(200);

				TestingUtilities::recordTestResult(
					firstRegistered && secondRegistered,
					"Concurrent Mission Assignment Registration",
					results
				);

				TestingUtilities::recordTestResult(
					!facility.registerMissionAssignment(199) &&
					!facility.registerMissionAssignment(200),
					"Duplicate Mission Assignment Rejected",
					results
				);

				bool firstAssignmentValid = true;
				bool secondAssignmentValid = true;

				for (int staffID : sevenPersonTeam)
				{
					if (!facility.assignStaffToMission(
						199,
						staffID
					))
					{
						firstAssignmentValid = false;
					}
				}

				for (int staffID : eightPersonTeam)
				{
					if (!facility.assignStaffToMission(
						200,
						staffID
					))
					{
						secondAssignmentValid = false;
					}
				}

				TestingUtilities::recordTestResult(
					firstAssignmentValid &&
					facility.getMissionAssignedStaffCount(199) == 7,
					"Seven-Person Mission Assignment",
					results
				);

				TestingUtilities::recordTestResult(
					secondAssignmentValid &&
					facility.getMissionAssignedStaffCount(200) == 8,
					"Eight-Person Mission Assignment",
					results
				);

				TestingUtilities::recordTestResult(
					!facility.assignStaffToMission(
						199,
						sevenPersonTeam.front()
					) &&
					facility.getMissionAssignedStaffCount(199) == 7,
					"Duplicate Personnel Assignment Rejected",
					results
				);

				TestingUtilities::recordTestResult(
					!facility.assignStaffToMission(
						200,
						sevenPersonTeam.front()
					) &&
					!facility.assignStaffToMission(
						199,
						eightPersonTeam.front()
					) &&
					facility.getMissionAssignedStaffCount(199) == 7 &&
					facility.getMissionAssignedStaffCount(200) == 8,
					"Cross-Mission Personnel Assignment Rejected",
					results
				);

				bool personnelUnavailable = true;

				for (const Staff* staff : roster)
				{
					if (staff == nullptr ||
						facility.isStaffAvailable(
							staff->getStaffId()
						) ||
						!facility.isStaffAssignedToMission(
							staff->getStaffId()
						))
					{
						personnelUnavailable = false;
					}
				}

				TestingUtilities::recordTestResult(
					personnelUnavailable,
					"All Fifteen Assigned Personnel Unavailable",
					results
				);

				// ================= Assignment Restoration =======

				const std::vector<MissionAssignment> assignments =
				{
					{ 199, sevenPersonTeam },
					{ 200, eightPersonTeam }
				};

				TestingUtilities::recordTestResult(
					facility.restoreMissionAssignments(assignments) &&
					facility.getMissionAssignedStaffCount(199) == 7 &&
					facility.getMissionAssignedStaffCount(200) == 8,
					"Concurrent Intelligence Assignment Restoration",
					results
				);

				auto invalidAssignments = assignments;

				invalidAssignments[1].assignedStaffIDs[0] =
					sevenPersonTeam.front();

				TestingUtilities::recordTestResult(
					!facility.restoreMissionAssignments(
						invalidAssignments
					) &&
					facility.getMissionAssignedStaffIDs(199) ==
					sevenPersonTeam &&
					facility.getMissionAssignedStaffIDs(200) ==
					eightPersonTeam,
					"Duplicate Restored Personnel Rejected",
					results
				);

				// ================= Mission Progression ==========

				const bool firstStarted =
					firstMission->startMission();

				const bool secondStarted =
					secondMission->startMission();

				TestingUtilities::recordTestResult(
					firstStarted &&
					secondStarted &&
					firstMission->getIsActive() &&
					secondMission->getIsActive(),
					"Concurrent Intelligence Mission Deployment",
					results
				);

				const int firstDuration =
					firstMission->getDuration();

				const int secondDuration =
					secondMission->getDuration();

				// Suppress normal mission progress output.
				{
					TestingUtilities::ScopedOutputCapture capture;

					operations.processMissionProgress();
				}

				TestingUtilities::recordTestResult(
					firstMission->getDaysRemaining() ==
					firstDuration - 1 &&
					secondMission->getDaysRemaining() ==
					secondDuration - 1,
					"Concurrent Intelligence Mission Progression",
					results
				);

				// Complete both missions with deterministic outcomes.
				while (firstMission->getIsActive() &&
					firstMission->getDaysRemaining() > 0)
				{
					firstMission->advanceMission();
				}

				while (secondMission->getIsActive() &&
					secondMission->getDaysRemaining() > 0)
				{
					secondMission->advanceMission();
				}

				firstMission->setOutcome(MissionOutcome::Success);
				secondMission->setOutcome(MissionOutcome::Success);

				TestingUtilities::recordTestResult(
					firstMission->getIsCompleted() &&
					secondMission->getIsCompleted() &&
					firstMission->canProcessRewards() &&
					secondMission->canProcessRewards(),
					"Both Intelligence Missions Eligible for Rewards",
					results
				);

				// ================= Reward Distribution ==========

				const int openingCredits =
					facility.getCredits();

				const int openingResearch =
					facility.getResearchPoints();

				const int expectedCredits =
					firstMission->getCreditReward() +
					secondMission->getCreditReward();

				const int expectedResearch =
					firstMission->getResearchReward() +
					secondMission->getResearchReward();

				const int openingAnomalies =
					static_cast<int>(
						facility.getAnomalies().size()
						);

				// Process actual rewards and personnel release.
				{
					TestingUtilities::ScopedOutputCapture capture;

					operations.processCompletedMissions();
				}

				TestingUtilities::recordTestResult(
					facility.getCredits() ==
					openingCredits + expectedCredits,
					"Concurrent Intelligence Credit Distribution",
					results
				);

				TestingUtilities::recordTestResult(
					facility.getResearchPoints() ==
					openingResearch + expectedResearch,
					"Concurrent Intelligence Research Distribution",
					results
				);

				TestingUtilities::recordTestResult(
					firstMission->getRewardsProcessed() &&
					secondMission->getRewardsProcessed() &&
					!firstMission->canProcessRewards() &&
					!secondMission->canProcessRewards(),
					"Intelligence Reward Processing Finalized",
					results
				);

				TestingUtilities::recordTestResult(
					!facility.hasMissionAssignment(199) &&
					!facility.hasMissionAssignment(200),
					"Completed Intelligence Assignments Removed",
					results
				);

				bool personnelReleased = true;

				for (const Staff* staff : roster)
				{
					if (staff == nullptr ||
						!facility.isStaffAvailable(
							staff->getStaffId()
						) ||
						facility.isStaffAssignedToMission(
							staff->getStaffId()
						))
					{
						personnelReleased = false;
					}
				}

				TestingUtilities::recordTestResult(
					personnelReleased,
					"All Fifteen Mission Personnel Released",
					results
				);

				// Both missions have a 100% success discovery chance.
				const auto& collected =
					facility.getAnomalies();

				TestingUtilities::recordTestResult(
					static_cast<int>(collected.size()) ==
					openingAnomalies + 2,
					"Two Guaranteed Intelligence Discoveries",
					results
				);

				bool discoveredClassificationValid =
					static_cast<int>(collected.size()) ==
					openingAnomalies + 2;

				for (int index = openingAnomalies;
					index < static_cast<int>(collected.size());
					index++)
				{
					bool intelligenceMember = false;

					for (const Anomaly* candidate :
						anomalyDatabase.getIntelligenceDiscoveryPool())
					{
						if (candidate != nullptr &&
							candidate->getAnomalyId() ==
							collected[index].getAnomalyId())
						{
							intelligenceMember = true;
							break;
						}
					}

					if (!intelligenceMember)
					{
						discoveredClassificationValid = false;
					}
				}

				TestingUtilities::recordTestResult(
					discoveredClassificationValid,
					"Actual Mission Discovery Pool Isolation",
					results
				);

				// ================= Duplicate Reward Prevention ===

				const int processedCredits =
					facility.getCredits();

				const int processedResearch =
					facility.getResearchPoints();

				const auto processedAnomalyCount =
					facility.getAnomalies().size();

				// Reprocess completed missions repeatedly.
				{
					TestingUtilities::ScopedOutputCapture capture;

					for (int attempt = 0; attempt < 5; attempt++)
					{
						operations.processCompletedMissions();
					}
				}

				TestingUtilities::recordTestResult(
					facility.getCredits() == processedCredits,
					"Duplicate Intelligence Credit Rewards Prevented",
					results
				);

				TestingUtilities::recordTestResult(
					facility.getResearchPoints() == processedResearch,
					"Duplicate Intelligence Research Rewards Prevented",
					results
				);

				TestingUtilities::recordTestResult(
					facility.getAnomalies().size() ==
					processedAnomalyCount,
					"Duplicate Intelligence Discoveries Prevented",
					results
				);

				TestingUtilities::recordTestResult(
					!facility.hasMissionAssignment(199) &&
					!facility.hasMissionAssignment(200) &&
					firstMission->getRewardsProcessed() &&
					secondMission->getRewardsProcessed(),
					"Repeated Reward Processing Preserves Final State",
					results
				);
			}
		}

	}

	// ============================================================
// TECHNOLOGY SYSTEM TESTS
// ============================================================

	void testTechnologySystem(TestResults& results)
	{
		// --------------------------------------------------
		// MASTER TECHNOLOGY CATALOG
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"MASTER TECHNOLOGY CATALOG"
		);

		TechDatabase database;

		database.initializeCatalog();

		const int originalCatalogSize =
			database.getCatalogSize();

		database.initializeCatalog();

		TestingUtilities::recordTestResult(
			originalCatalogSize == 5 &&
			database.getCatalogSize() == originalCatalogSize,
			"Technology Catalog Initialization Is Idempotent",
			results
		);

		// Define the expected master technology specifications.
		struct ExpectedTechnology
		{
			int id;
			std::string name;
			int researchCost;
			int developmentRequired;
			TechEffect effect;
			int effectAmount;
		};

		const std::vector<ExpectedTechnology> expectedTechnologies =
		{
			{
				7, "Cardiac Reactor", 100, 80,
				TechEffect::POWER_GENERATION, 10
			},
			{
				12, "Living Map", 75, 60,
				TechEffect::FACILITY_STABILITY, 3
			},
			{
				17, "Wardstone", 125, 100,
				TechEffect::CONTAINMENT_ENHANCEMENT, 1
			},
			{
				30, "Viewing Casket", 80, 70,
				TechEffect::RESEARCH_GENERATION, 5
			},
			{
				31, "Slow, steady Connection", 50, 40,
				TechEffect::FUNDING_ENHANCEMENT, 20
			}
		};

		// Verify each master technology definition.
		for (const ExpectedTechnology& expected :
			expectedTechnologies)
		{
			const Tech* technology =
				database.getTechById(expected.id);

			TestingUtilities::recordTestResult(
				technology != nullptr &&
				technology->getTechID() == expected.id &&
				technology->getTechName() == expected.name &&
				!technology->getTechDescription().empty() &&
				technology->getResearchCost() ==
				expected.researchCost &&
				technology->getDevelopmentRequired() ==
				expected.developmentRequired &&
				technology->getEffectType() == expected.effect &&
				technology->getEffectAmount() ==
				expected.effectAmount &&
				technology->getDevelopmentProgress() == 0 &&
				!technology->getIsUnderDevelopment() &&
				!technology->getIsUnlocked(),
				"Master Technology Verified: " + expected.name,
				results
			);
		}

		TestingUtilities::recordTestResult(
			database.getTechById(-1) == nullptr &&
			database.getTechById(9999) == nullptr &&
			!database.containsTech(9999),
			"Invalid Technology Catalog Lookups Rejected",
			results
		);

		// --------------------------------------------------
		// TECHNOLOGY DEVELOPMENT LIFECYCLE
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"TECHNOLOGY DEVELOPMENT LIFECYCLE"
		);

		Tech invalidSpecification(
			998,
			"Invalid Specification",
			"Technology validation fixture.",
			-100,
			0,
			TechEffect::POWER_GENERATION,
			-10
		);

		TestingUtilities::recordTestResult(
			invalidSpecification.getResearchCost() == 0 &&
			invalidSpecification.getDevelopmentRequired() == 1 &&
			invalidSpecification.getEffectAmount() == 0,
			"Invalid Technology Specifications Clamped",
			results
		);

		Tech technology(
			999,
			"Development Fixture",
			"Technology lifecycle test fixture.",
			100,
			80,
			TechEffect::POWER_GENERATION,
			10
		);

		Engineer engineer(
			"Technology Test Engineer",
			300,
			16,
			true
		);

		// Reject development contributions before authorization.
		technology.advanceDevelopment(16);

		const int unauthorizedContribution =
			engineer.developTech(technology);

		TestingUtilities::recordTestResult(
			unauthorizedContribution == 0 &&
			technology.getDevelopmentProgress() == 0 &&
			!technology.getIsUnderDevelopment(),
			"Unauthorized Development Contributions Rejected",
			results
		);

		TestingUtilities::recordTestResult(
			technology.startDevelopment() &&
			technology.getIsUnderDevelopment() &&
			!technology.getIsUnlocked(),
			"Technology Development Successfully Initiated",
			results
		);

		TestingUtilities::recordTestResult(
			!technology.startDevelopment(),
			"Duplicate Technology Development Rejected",
			results
		);

		technology.advanceDevelopment(0);
		technology.advanceDevelopment(-20);

		TestingUtilities::recordTestResult(
			technology.getDevelopmentProgress() == 0,
			"Nonpositive Development Contributions Rejected",
			results
		);

		const int engineerContribution =
			engineer.developTech(technology);

		TestingUtilities::recordTestResult(
			engineerContribution == 16 &&
			technology.getDevelopmentProgress() == 16 &&
			technology.getIsUnderDevelopment(),
			"Engineer Contribution Matches Skill Level",
			results
		);

		// Leave only four development points remaining.
		technology.advanceDevelopment(60);

		const int finalContribution =
			engineer.developTech(technology);

		TestingUtilities::recordTestResult(
			finalContribution == 4 &&
			technology.getDevelopmentProgress() == 80 &&
			technology.getIsUnlocked() &&
			!technology.getIsUnderDevelopment(),
			"Final Engineer Contribution Clamped to Requirement",
			results
		);

		technology.advanceDevelopment(100);

		const int completedContribution =
			engineer.developTech(technology);

		TestingUtilities::recordTestResult(
			!technology.startDevelopment() &&
			completedContribution == 0 &&
			technology.getDevelopmentProgress() == 80 &&
			technology.getIsUnlocked(),
			"Completed Technology Protected Against Redevelopment",
			results
		);

		// --------------------------------------------------
		// TECHNOLOGY STATE VALIDATION
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"TECHNOLOGY STATE VALIDATION"
		);

		TestingUtilities::recordTestResult(
			technology.restoreDevelopmentState(40, true, false) &&
			technology.getDevelopmentProgress() == 40 &&
			technology.getIsUnderDevelopment() &&
			!technology.getIsUnlocked(),
			"Active Technology State Successfully Restored",
			results
		);

		struct InvalidTechnologyState
		{
			std::string description;
			int progress;
			bool active;
			bool unlocked;
		};

		const std::vector<InvalidTechnologyState> invalidStates =
		{
			{ "Negative Development Progress", -1, true, false },
			{ "Excessive Development Progress", 81, true, false },
			{ "Conflicting Development Flags", 80, true, true },
			{ "Incomplete Unlocked Technology", 40, false, true },
			{ "Completed Active Technology", 80, true, false },
			{ "Unauthorized Stored Progress", 40, false, false }
		};

		// Verify that rejected restoration attempts preserve
		// the previously valid development state.
		for (const InvalidTechnologyState& state : invalidStates)
		{
			const bool restorationAccepted =
				technology.restoreDevelopmentState(
					state.progress,
					state.active,
					state.unlocked
				);

			TestingUtilities::recordTestResult(
				!restorationAccepted &&
				technology.getDevelopmentProgress() == 40 &&
				technology.getIsUnderDevelopment() &&
				!technology.getIsUnlocked(),
				state.description + " Rejected",
				results
			);
		}

		TestingUtilities::recordTestResult(
			technology.restoreDevelopmentState(80, false, true) &&
			technology.getDevelopmentProgress() == 80 &&
			!technology.getIsUnderDevelopment() &&
			technology.getIsUnlocked(),
			"Unlocked Technology State Successfully Restored",
			results
		);

		TestingUtilities::recordTestResult(
			technology.restoreDevelopmentState(0, false, false) &&
			technology.getDevelopmentProgress() == 0 &&
			!technology.getIsUnderDevelopment() &&
			!technology.getIsUnlocked(),
			"Undeveloped Technology State Successfully Restored",
			results
		);

		// --------------------------------------------------
		// FACILITY TECHNOLOGY INTEGRATION
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"FACILITY TECHNOLOGY INTEGRATION"
		);

		Facility facility;
		Facility independentFacility;

		facility.initializeTechnologies(database);
		independentFacility.initializeTechnologies(database);

		// Define a reusable technology state verification.
		const auto hasTechnologyState =
			[](const Facility& target,
				int id,
				int progress,
				bool active,
				bool unlocked)
			{
				const Tech* tech = target.findTechById(id);

				return tech != nullptr &&
					tech->getDevelopmentProgress() == progress &&
					tech->getIsUnderDevelopment() == active &&
					tech->getIsUnlocked() == unlocked;
			};

		const bool resourcesRestored =
			facility.restoreResources(
				1,
				100,
				1500,
				100,
				0
			);

		auto firstEngineer = std::make_unique<Engineer>(
			"First Engineer", 300, 16, true
		);

		auto secondEngineer = std::make_unique<Engineer>(
			"Second Engineer", 300, 16, true
		);

		auto thirdEngineer = std::make_unique<Engineer>(
			"Third Engineer", 300, 16, true
		);

		auto researcher = std::make_unique<Researcher>(
			"Technology Test Researcher", 200, 7, true
		);

		const int firstID = firstEngineer->getStaffId();
		const int secondID = secondEngineer->getStaffId();
		const int thirdID = thirdEngineer->getStaffId();
		const int researcherID = researcher->getStaffId();

		const bool firstHired =
			facility.hireStaff(std::move(firstEngineer));

		const bool secondHired =
			facility.hireStaff(std::move(secondEngineer));

		const bool thirdHired =
			facility.hireStaff(std::move(thirdEngineer));

		const bool researcherHired =
			facility.hireStaff(std::move(researcher));

		TestingUtilities::recordTestResult(
			resourcesRestored &&
			firstHired &&
			secondHired &&
			thirdHired &&
			researcherHired &&
			facility.getTechnologies().size() == 5 &&
			facility.getStaffCount() == 4,
			"Technology Integration Fixture Initialized",
			results
		);

		TestingUtilities::recordTestResult(
			facility.startTechDevelopment(
				9999, { firstID }
			) == TechStartResult::InvalidTechnology,
			"Invalid Technology Development Request Rejected",
			results
		);

		TestingUtilities::recordTestResult(
			facility.startTechDevelopment(
				12, { firstID }
			) == TechStartResult::PrerequisitesNotMet,
			"Engineering Workshop Prerequisite Enforced",
			results
		);

		// Restore the Research Laboratory and Engineering Workshop.
		std::vector<bool> departments(10, false);

		departments[1] = true;
		departments[2] = true;

		TestingUtilities::recordTestResult(
			facility.restoreFacilityDepartments(
				departments, {}
			) &&
			facility.isDepartmentBuilt(1) &&
			facility.isDepartmentBuilt(2),
			"Technology Development Prerequisites Established",
			results
		);

		TestingUtilities::recordTestResult(
			facility.startTechDevelopment(
				12, { firstID }
			) == TechStartResult::InsufficientResearch,
			"Insufficient Research Points Rejected",
			results
		);

		facility.addResearchPoints(500);

		TestingUtilities::recordTestResult(
			facility.startTechDevelopment(
				12, {}
			) == TechStartResult::InsufficientEngineers,
			"Empty Engineer Assignment Rejected",
			results
		);

		TestingUtilities::recordTestResult(
			facility.startTechDevelopment(
				12, { researcherID }
			) == TechStartResult::InvalidEngineer &&
			facility.startTechDevelopment(
				12, { 999999 }
			) == TechStartResult::InvalidEngineer,
			"Invalid Personnel Specialization Rejected",
			results
		);

		TestingUtilities::recordTestResult(
			facility.startTechDevelopment(
				12, { firstID, firstID }
			) == TechStartResult::AssignmentFailed,
			"Duplicate Engineer Selection Rejected",
			results
		);

		// Verify conflicting facility assignments are rejected.
		const bool upgradeAssignment =
			facility.assignStaffToUpgrade(firstID);

		const TechStartResult conflictingAssignment =
			facility.startTechDevelopment(
				12, { firstID }
			);

		const bool upgradeReleased =
			facility.unassignStaffFromUpgrade(firstID);

		TestingUtilities::recordTestResult(
			upgradeAssignment &&
			conflictingAssignment ==
			TechStartResult::AssignmentFailed &&
			upgradeReleased,
			"Engineer Assigned to Construction Cannot Develop",
			results
		);

		TestingUtilities::recordTestResult(
			facility.getResearchPoints() == 500 &&
			facility.getTechAssignedStaffIDs(12).empty() &&
			facility.isStaffAvailable(firstID) &&
			hasTechnologyState(facility, 12, 0, false, false),
			"Rejected Development Requests Preserve Facility State",
			results
		);

		// --------------------------------------------------
		// SIMULTANEOUS TECHNOLOGY DEVELOPMENT
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"SIMULTANEOUS TECHNOLOGY DEVELOPMENT"
		);

		TestingUtilities::recordTestResult(
			facility.startTechDevelopment(
				12, { firstID, secondID }
			) == TechStartResult::Success &&
			facility.getResearchPoints() == 425 &&
			hasTechnologyState(facility, 12, 0, true, false),
			"Living Map Development Initiated",
			results
		);

		TestingUtilities::recordTestResult(
			facility.startTechDevelopment(
				31, { thirdID }
			) == TechStartResult::Success &&
			facility.getResearchPoints() == 375 &&
			hasTechnologyState(facility, 31, 0, true, false),
			"Simultaneous Technology Development Initiated",
			results
		);

		const TechStartResult duplicateProject =
			facility.startTechDevelopment(
				12, { thirdID }
			);

		const TechStartResult duplicateAssignment =
			facility.startTechDevelopment(
				7, { firstID }
			);

		TestingUtilities::recordTestResult(
			duplicateProject ==
			TechStartResult::DevelopmentAlreadyActive &&
			duplicateAssignment ==
			TechStartResult::AssignmentFailed &&
			facility.getResearchPoints() == 375,
			"Duplicate Projects and Engineer Assignments Rejected",
			results
		);

		facility.initializeTechnologies(database);

		TestingUtilities::recordTestResult(
			hasTechnologyState(facility, 12, 0, true, false) &&
			hasTechnologyState(facility, 31, 0, true, false) &&
			facility.getTechAssignedStaffIDs(12).size() == 2 &&
			facility.getTechAssignedStaffIDs(31).size() == 1,
			"Registry Reinitialization Preserves Active Development",
			results
		);

		TestingUtilities::recordTestResult(
			!facility.isStaffAvailable(firstID) &&
			!facility.isStaffAvailable(secondID) &&
			!facility.isStaffAvailable(thirdID) &&
			facility.getTechEffectBonus(
				TechEffect::FACILITY_STABILITY) == 0 &&
			facility.getTechEffectBonus(
				TechEffect::FUNDING_ENHANCEMENT) == 0,
			"Active Projects Reserve Personnel Without Passive Benefits",
			results
		);

		facility.processTechDevelopment();

		TestingUtilities::recordTestResult(
			hasTechnologyState(facility, 12, 32, true, false) &&
			hasTechnologyState(facility, 31, 16, true, false),
			"Independent Projects Receive Correct Engineer Contributions",
			results
		);

		// --------------------------------------------------
		// ADVANCED DEVELOPMENT AND PERSONNEL RELEASE
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"ADVANCED DEVELOPMENT AND PERSONNEL RELEASE"
		);

		// Establish the Advanced Development Division and
		// its remaining department prerequisite.
		departments[6] = true;
		departments[8] = true;

		TestingUtilities::recordTestResult(
			facility.restoreFacilityDepartments(
				departments, {}
			) &&
			facility.isDepartmentBuilt(8),
			"Advanced Development Division Established",
			results
		);

		facility.processTechDevelopment();

		TestingUtilities::recordTestResult(
			hasTechnologyState(facility, 12, 60, false, true) &&
			hasTechnologyState(facility, 31, 35, true, false),
			"Advanced Development Bonus Applied Correctly",
			results
		);

		TestingUtilities::recordTestResult(
			facility.getTechAssignedStaffIDs(12).empty() &&
			facility.isStaffAvailable(firstID) &&
			facility.isStaffAvailable(secondID) &&
			!facility.isStaffAvailable(thirdID) &&
			facility.getTechEffectBonus(
				TechEffect::FACILITY_STABILITY) == 3,
			"Completed Project Releases Only Its Assigned Engineers",
			results
		);

		facility.processTechDevelopment();

		TestingUtilities::recordTestResult(
			hasTechnologyState(facility, 31, 40, false, true) &&
			facility.getTechAssignedStaffIDs(31).empty() &&
			facility.isStaffAvailable(thirdID) &&
			facility.getTechEffectBonus(
				TechEffect::FUNDING_ENHANCEMENT) == 20,
			"Remaining Project Completes and Releases Personnel",
			results
		);

		TestingUtilities::recordTestResult(
			facility.startTechDevelopment(
				12, { firstID }
			) == TechStartResult::AlreadyUnlocked &&
			facility.getResearchPoints() == 375,
			"Unlocked Technology Cannot Charge Research Again",
			results
		);

		const Tech* masterTechnology =
			database.getTechById(12);

		TestingUtilities::recordTestResult(
			masterTechnology != nullptr &&
			masterTechnology->getDevelopmentProgress() == 0 &&
			!masterTechnology->getIsUnlocked() &&
			hasTechnologyState(
				independentFacility, 12, 0, false, false
			) &&
			hasTechnologyState(
				independentFacility, 31, 0, false, false
			),
			"Facility Development Preserves Master Catalog Independence",
			results
		);

		// --------------------------------------------------
		// TECHNOLOGY PERSISTENCE AND RESTORATION
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"TECHNOLOGY PERSISTENCE AND RESTORATION"
		);

		Facility restoredFacility;

		restoredFacility.initializeTechnologies(database);

		std::vector<bool> restoredDepartments(10, false);

		restoredDepartments[1] = true;
		restoredDepartments[2] = true;

		const bool restoredResources =
			restoredFacility.restoreResources(
				1, 100, 1500, 100, 500
			);

		const bool restoredPrerequisites =
			restoredFacility.restoreFacilityDepartments(
				restoredDepartments, {}
			);

		auto restoredEngineer = std::make_unique<Engineer>(
			"Restored Engineer", 300, 16, true
		);

		auto restoredResearcher = std::make_unique<Researcher>(
			"Restored Researcher", 200, 7, true
		);

		const int restoredEngineerID =
			restoredEngineer->getStaffId();

		const int restoredResearcherID =
			restoredResearcher->getStaffId();

		const bool restoredEngineerHired =
			restoredFacility.hireStaff(
				std::move(restoredEngineer)
			);

		const bool restoredResearcherHired =
			restoredFacility.hireStaff(
				std::move(restoredResearcher)
			);

		TestingUtilities::recordTestResult(
			restoredResources &&
			restoredPrerequisites &&
			restoredEngineerHired &&
			restoredResearcherHired,
			"Technology Restoration Fixture Initialized",
			results
		);

		// Restore one active and one unlocked technology.
		const std::vector<SavedTechnologyState> validStates =
		{
			{ 7, 70, true, false,{ restoredEngineerID } },
			{ 31, 40, false, true,{} }
		};

		TestingUtilities::recordTestResult(
			restoredFacility.restoreTechnologies(validStates) &&
			hasTechnologyState(
				restoredFacility, 7, 70, true, false
			) &&
			hasTechnologyState(
				restoredFacility, 31, 40, false, true
			) &&
			restoredFacility.getTechAssignedStaffIDs(7) ==
			std::vector<int>{ restoredEngineerID } &&
			!restoredFacility.isStaffAvailable(
				restoredEngineerID
			) &&
			restoredFacility.getResearchPoints() == 500,
			"Mixed Technology States and Assignments Restored",
			results
		);

		// --------------------------------------------------
		// INVALID TECHNOLOGY RESTORATION PROTECTION
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"INVALID TECHNOLOGY RESTORATION PROTECTION"
		);

		struct InvalidRestoration
		{
			std::string description;
			std::vector<SavedTechnologyState> states;
		};

		const std::vector<InvalidRestoration> invalidRestorations =
		{
			{
				"Unknown Technology Identifier",
				{
					{ 12, 60, false, true,{} },
					{ 9999, 0, false, false,{} }
				}
			},
			{
				"Duplicate Technology Records",
				{
					{ 12, 0, false, false,{} },
					{ 12, 0, false, false,{} }
				}
			},
			{
				"Invalid Saved Development Progress",
				{
					{ 7, 81, true, false,
						{ restoredEngineerID } }
				}
			},
			{
				"Active Technology Without Engineers",
				{
					{ 7, 40, true, false,{} }
				}
			},
			{
				"Unlocked Technology With Assigned Personnel",
				{
					{ 7, 80, false, true,
						{ restoredEngineerID } }
				}
			},
			{
				"Unregistered Assigned Engineer",
				{
					{ 7, 40, true, false,{ 999999 } }
				}
			},
			{
				"Incorrect Assigned Personnel Specialization",
				{
					{ 7, 40, true, false,
						{ restoredResearcherID } }
				}
			},
			{
				"Duplicate Personnel Within a Technology Project",
				{
					{ 7, 40, true, false,
						{
							restoredEngineerID,
							restoredEngineerID
						}
					}
				}
			},
			{
				"Duplicate Personnel Across Technology Projects",
				{
					{ 7, 40, true, false,
						{ restoredEngineerID } },
					{ 12, 20, true, false,
						{ restoredEngineerID } }
				}
			}
		};

		// Verify that every invalid restoration is rejected
		// without partially changing the existing registry.
		for (const InvalidRestoration& invalid :
			invalidRestorations)
		{
			const bool restorationAccepted =
				restoredFacility.restoreTechnologies(
					invalid.states
				);

			TestingUtilities::recordTestResult(
				!restorationAccepted &&
				hasTechnologyState(
					restoredFacility, 7, 70, true, false
				) &&
				hasTechnologyState(
					restoredFacility, 31, 40, false, true
				) &&
				hasTechnologyState(
					restoredFacility, 12, 0, false, false
				) &&
				restoredFacility.getTechAssignedStaffIDs(7) ==
				std::vector<int>{ restoredEngineerID } &&
				!restoredFacility.isStaffAvailable(
					restoredEngineerID
				) &&
				restoredFacility.getResearchPoints() == 500,
				invalid.description + " Rejected Atomically",
				results
			);
		}

		// --------------------------------------------------
		// DAILY TECHNOLOGY BENEFIT ACTIVATION
		// --------------------------------------------------

		TestingUtilities::displayTestScenarioHeader(
			"DAILY TECHNOLOGY BENEFIT ACTIVATION"
		);

		// Identify Cardiac Reactor resource transactions.
		const auto getReactorContribution = [&]()
			{
				int contribution = 0;

				for (const DailyResourceTransaction& transaction :
					restoredFacility.getDailyOperationsRecord()
					.resourceTransactions)
				{
					if (transaction.source ==
						"Technology | ID: 7 | Cardiac Reactor")
					{
						contribution += transaction.actualChange;
					}
				}

				return contribution;
			};

		// Complete the restored technology during daily processing.
		{
			TestingUtilities::ScopedOutputCapture capture;

			restoredFacility.advanceDay();
		}

		restoredFacility.captureDailyOperationsClosingState();
		restoredFacility.finalizeDailyOperationsRecord(true);

		TestingUtilities::recordTestResult(
			hasTechnologyState(
				restoredFacility, 7, 80, false, true
			) &&
			restoredFacility.isStaffAvailable(
				restoredEngineerID
			) &&
			restoredFacility.getTechAssignedStaffIDs(7).empty() &&
			getReactorContribution() == 0,
			"Restored Technology Completes Without Premature Benefits",
			results
		);

		// Verify that the completed technology contributes
		// during the following operational day.
		{
			TestingUtilities::ScopedOutputCapture capture;

			restoredFacility.advanceDay();
		}

		restoredFacility.captureDailyOperationsClosingState();
		restoredFacility.finalizeDailyOperationsRecord(true);

		TestingUtilities::recordTestResult(
			restoredFacility.isTechUnlocked(7) &&
			restoredFacility.getTechEffectBonus(
				TechEffect::POWER_GENERATION) == 10 &&
			getReactorContribution() == 10 &&
			restoredFacility.isStaffAvailable(
				restoredEngineerID
			),
			"Unlocked Technology Benefits Begin the Following Day",
			results
		);

		TestingUtilities::displayNumericDiagnostic(
			"Cardiac Reactor Daily Power Contribution",
			getReactorContribution()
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
		TestingUtilities::executeTestSuite(testResearchSystem, results);
		TestingUtilities::executeTestSuite(testStaffRoster, results);
		TestingUtilities::executeTestSuite(testDailyOperationsLifecycle, results);
		TestingUtilities::executeTestSuite(testDailyResourceTransactions, results);
		TestingUtilities::executeTestSuite(testDailyResourceAccountingBoundaries, results);
		TestingUtilities::executeTestSuite(testDailyGovernmentFunding, results);
		TestingUtilities::executeTestSuite(testDailyResourceSourceAttribution, results);
		TestingUtilities::executeTestSuite(testDailyAnomalyAccounting, results);

		// ================= Narrative System Tests =================

		TestingUtilities::executeTestSuite(testNarrativeCommunications, results);

		// ================= Intelligence Mission Tests ==============

		TestingUtilities::executeTestSuite(testIntelligenceMissions, results);
		TestingUtilities::executeTestSuite(testTechnologySystem, results);

		// ================= Staff Specialization Tests ============

		TestingUtilities::executeTestSuite(testResearcher, results);
		TestingUtilities::executeTestSuite(testTechnician, results);
		TestingUtilities::executeTestSuite(testContainmentSpecialist, results);
		TestingUtilities::executeTestSuite(testSecurityOfficer, results);
		TestingUtilities::executeTestSuite(testMedicalOfficer, results);
		TestingUtilities::executeTestSuite(testMissionSpecialist, results);

		// ================= Staff Generation Tests ================

		TestingUtilities::executeTestSuite(testStaffSkillGeneration, results);

		// ================= Department Construction Tests =========

		TestingUtilities::executeTestSuite(testDepartmentConstruction, results);
		TestingUtilities::executeTestSuite(testDepartmentStartResults, results);

		// Return the accumulated test results.
		return results;
	}
}