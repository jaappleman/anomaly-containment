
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
#include <utility>
#include <algorithm>
#include <iostream>
#include <memory>
#include <sstream>
#include <cstdio>
#include <io.h>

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
	//                    HELPER FUNCTION TESTS
	// ============================================================

	void testHelperFunctions(int& tests_passed, int& tests_failed, TestResults& results)
	{
		std::cout << "\n======================" << Helper::TANGERINE << " HELPER FUNCTION TESTS " << Helper::RESET << "======\n";

		// ============================================================
		// IS PRIME TESTS
		// ============================================================

		std::cout << Helper::CYAN << "\n--- IsPrime Tests ---\n" << Helper::RESET;

		if (Helper::IsPrime(2) &&
			Helper::IsPrime(3) &&
			Helper::IsPrime(7) &&
			!Helper::IsPrime(9) &&
			!Helper::IsPrime(0) &&
			!Helper::IsPrime(1) &&
			!Helper::IsPrime(-5))
		{
			std::cout << Helper::EMERALD << "[PASS] IsPrime tests\n" << Helper::RESET;
			tests_passed++;
		}
		else
		{
			std::cout << Helper::SCARLET << "[FAIL] IsPrime tests\n" << Helper::RESET;
			tests_failed++;
		}

		// ============================================================
		// IS EVEN TESTS
		// ============================================================

		std::cout << Helper::CYAN << "\n--- IsEven Tests ---\n" << Helper::RESET;

		int evenValue = 8;
		int oddValue = 7;
		int zeroValue = 0;
		int negativeEven = -4;
		int negativeOdd = -3;

		if (Helper::IsEven(&evenValue) &&
			!Helper::IsEven(&oddValue) &&
			Helper::IsEven(&zeroValue) &&
			Helper::IsEven(&negativeEven) &&
			!Helper::IsEven(&negativeOdd) &&
			!Helper::IsEven(nullptr))
		{
			std::cout << Helper::EMERALD << "[PASS] IsEven tests\n" << Helper::RESET;
			tests_passed++;
		}
		else
		{
			std::cout << Helper::SCARLET << "[FAIL] IsEven tests\n" << Helper::RESET;
			tests_failed++;
		}

		// ============================================================
		// VALIDATE RANGE TESTS
		// ============================================================

		std::cout << Helper::CYAN << "\n--- ValidateRange Tests ---\n" << Helper::RESET;

		if (Helper::ValidateRange(5, 1, 10) &&
			Helper::ValidateRange(1, 1, 10) &&
			Helper::ValidateRange(10, 1, 10) &&
			!Helper::ValidateRange(0, 1, 10) &&
			!Helper::ValidateRange(11, 1, 10) &&
			Helper::ValidateRange(-5, -10, 0) &&
			!Helper::ValidateRange(5, 10, 1))
		{
			std::cout << Helper::EMERALD << "[PASS] ValidateRange tests\n" << Helper::RESET;
			tests_passed++;
		}
		else
		{
			std::cout << Helper::SCARLET << "[FAIL] ValidateRange tests\n" << Helper::RESET;
			tests_failed++;
		}

		// ============================================================
		// BUBBLE SORT TESTS
		// ============================================================

		std::cout << Helper::CYAN << "\n--- BubbleSort Tests ---\n" << Helper::RESET;

		int unsortedArray[] = { 5, 2, 8, 1, 3 };
		int sortedArray[] = { 1, 2, 3, 4 };
		int reverseArray[] = { 5, 4, 3, 2, 1 };
		int duplicateArray[] = { 4, 2, 4, 1, 2 };
		int singleArray[] = { 42 };
		int emptyArray[] = { 9, 7, 5 };

		Helper::BubbleSort(unsortedArray, 5);
		Helper::BubbleSort(sortedArray, 4);
		Helper::BubbleSort(reverseArray, 5);
		Helper::BubbleSort(duplicateArray, 5);
		Helper::BubbleSort(singleArray, 1);
		Helper::BubbleSort(emptyArray, 0);
		Helper::BubbleSort(nullptr, 5);

		if (unsortedArray[0] == 1 && unsortedArray[1] == 2 &&
			unsortedArray[2] == 3 && unsortedArray[3] == 5 &&
			unsortedArray[4] == 8 &&

			sortedArray[0] == 1 && sortedArray[1] == 2 &&
			sortedArray[2] == 3 && sortedArray[3] == 4 &&

			reverseArray[0] == 1 && reverseArray[1] == 2 &&
			reverseArray[2] == 3 && reverseArray[3] == 4 &&
			reverseArray[4] == 5 &&

			duplicateArray[0] == 1 && duplicateArray[1] == 2 &&
			duplicateArray[2] == 2 && duplicateArray[3] == 4 &&
			duplicateArray[4] == 4 &&

			singleArray[0] == 42 &&

			emptyArray[0] == 9 && emptyArray[1] == 7 &&
			emptyArray[2] == 5)
		{
			std::cout << Helper::EMERALD << "[PASS] BubbleSort tests\n" << Helper::RESET;
			tests_passed++;
		}
		else
		{
			std::cout << Helper::SCARLET << "[FAIL] BubbleSort tests\n" << Helper::RESET;
			tests_failed++;
		}

		// ============================================================
		// GET MAX VALUE TESTS
		// ============================================================

		std::cout << Helper::CYAN << "\n--- GetMaxValue Tests ---\n" << Helper::RESET;

		int maxValue1 = 4;
		int maxValue2 = 9;

		int maxValue3 = -8;
		int maxValue4 = -3;

		int maxValue5 = -12;
		int maxValue6 = 7;

		int maxValue7 = 5;
		int maxValue8 = 5;

		if (Helper::GetMaxValue(&maxValue1, &maxValue2) == 9 &&
			Helper::GetMaxValue(&maxValue3, &maxValue4) == -3 &&
			Helper::GetMaxValue(&maxValue5, &maxValue6) == 7 &&
			Helper::GetMaxValue(&maxValue7, &maxValue8) == 5 &&
			Helper::GetMaxValue(nullptr, &maxValue2) == 0 &&
			Helper::GetMaxValue(&maxValue1, nullptr) == 0)
		{
			std::cout << Helper::EMERALD << "[PASS] GetMaxValue tests\n" << Helper::RESET;
			tests_passed++;
		}
		else
		{
			std::cout << Helper::SCARLET << "[FAIL] GetMaxValue tests\n" << Helper::RESET;
			tests_failed++;
		}

		// ============================================================
		// GET MIN VALUE TESTS
		// ============================================================

		std::cout << Helper::CYAN << "\n--- GetMinValue Tests ---\n" << Helper::RESET;

		int minValue1 = 4;
		int minValue2 = 9;

		int minValue3 = -8;
		int minValue4 = -3;

		int minValue5 = -12;
		int minValue6 = 7;

		int minValue7 = 5;
		int minValue8 = 5;

		if (Helper::GetMinValue(&minValue1, &minValue2) == 4 &&
			Helper::GetMinValue(&minValue3, &minValue4) == -8 &&
			Helper::GetMinValue(&minValue5, &minValue6) == -12 &&
			Helper::GetMinValue(&minValue7, &minValue8) == 5 &&
			Helper::GetMinValue(nullptr, &minValue2) == 0 &&
			Helper::GetMinValue(&minValue1, nullptr) == 0)
		{
			std::cout << Helper::EMERALD << "[PASS] GetMinValue tests\n" << Helper::RESET;
			tests_passed++;
		}
		else
		{
			std::cout << Helper::SCARLET << "[FAIL] GetMinValue tests\n" << Helper::RESET;
			tests_failed++;
		}

		// ============================================================
		// INTEGER SWAP TESTS
		// ============================================================

		std::cout << Helper::CYAN << "\n--- IntegerSwap Tests ---\n" << Helper::RESET;

		int swapValue1 = 10;
		int swapValue2 = 25;

		int swapValue3 = -5;
		int swapValue4 = 12;

		int swapValue5 = 7;
		int swapValue6 = 7;

		Helper::IntegerSwap(&swapValue1, &swapValue2);
		Helper::IntegerSwap(&swapValue3, &swapValue4);
		Helper::IntegerSwap(&swapValue5, &swapValue6);

		// Null pointer safety checks
		int nullSwapValue = 100;

		Helper::IntegerSwap(&nullSwapValue, nullptr);
		Helper::IntegerSwap(nullptr, &nullSwapValue);
		Helper::IntegerSwap(nullptr, nullptr);

		if (swapValue1 == 25 && swapValue2 == 10 &&
			swapValue3 == 12 && swapValue4 == -5 &&
			swapValue5 == 7 && swapValue6 == 7 &&
			nullSwapValue == 100)
		{
			std::cout << Helper::EMERALD << "[PASS] IntegerSwap tests\n" << Helper::RESET;
			tests_passed++;
		}
		else
		{
			std::cout << Helper::SCARLET << "[FAIL] IntegerSwap tests\n" << Helper::RESET;
			tests_failed++;
		}

		// ============================================================
		// CLAMP INTEGER TESTS
		// ============================================================

		std::cout << Helper::CYAN << "\n--- ClampInteger Tests ---\n" << Helper::RESET;

		int clampValue1 = 5;
		int clampValue2 = 150;
		int clampValue3 = 50;
		int clampValue4 = 10;
		int clampValue5 = 100;
		int clampValue6 = -15;

		Helper::ClampInteger(&clampValue1, 10, 100);
		Helper::ClampInteger(&clampValue2, 10, 100);
		Helper::ClampInteger(&clampValue3, 10, 100);
		Helper::ClampInteger(&clampValue4, 10, 100);
		Helper::ClampInteger(&clampValue5, 10, 100);
		Helper::ClampInteger(&clampValue6, -10, 0);

		if (clampValue1 == 10 &&
			clampValue2 == 100 &&
			clampValue3 == 50 &&
			clampValue4 == 10 &&
			clampValue5 == 100 &&
			clampValue6 == -10)
		{
			std::cout << Helper::EMERALD << "[PASS] ClampInteger tests\n" << Helper::RESET;
			tests_passed++;
		}
		else
		{
			std::cout << Helper::SCARLET << "[FAIL] ClampInteger tests\n" << Helper::RESET;
			tests_failed++;
		}

		// ============================================================
		// INTEGER VALIDATION TESTS
		// ============================================================

		std::cout << Helper::CYAN << "\n--- IntegerValidation Tests ---\n" << Helper::RESET;

		char validInteger[] = "42";
		char negativeInteger[] = "-15";
		char zeroInteger[] = "0";
		char trailingText[] = "123 abc";
		char invalidText[] = "hello";
		char emptyInput[] = "";
		char decimalInput[] = "42.5";

		if (Helper::IntegerValidation(validInteger) &&
			Helper::IntegerValidation(negativeInteger) &&
			Helper::IntegerValidation(zeroInteger) &&
			!Helper::IntegerValidation(trailingText) &&
			!Helper::IntegerValidation(invalidText) &&
			!Helper::IntegerValidation(emptyInput) &&
			!Helper::IntegerValidation(decimalInput) &&
			!Helper::IntegerValidation(nullptr))
		{
			std::cout << Helper::EMERALD << "\n[PASS] IntegerValidation tests\n" << Helper::RESET;
			tests_passed++;
		}
		else
		{
			std::cout << Helper::SCARLET << "\n[FAIL] IntegerValidation tests\n" << Helper::RESET;
			tests_failed++;
		}

		// ============================================================
		// POSITIVE INTEGER TESTS
		// ============================================================

		std::cout << Helper::CYAN << "\n--- isPositiveInteger Tests ---\n" << Helper::RESET;

		char positiveValue[] = "42";
		char smallestPositive[] = "1";
		char largePositive[] = "999";
		char positiveZeroValue[] = "0";
		char negativeValue[] = "-15";
		char invalidPositive[] = "hello";
		char emptyPositive[] = "";
		char trailingPositive[] = "42 abc";

		if (Helper::isPositiveInteger(positiveValue) &&
			Helper::isPositiveInteger(smallestPositive) &&
			Helper::isPositiveInteger(largePositive) &&
			!Helper::isPositiveInteger(positiveZeroValue) &&
			!Helper::isPositiveInteger(negativeValue) &&
			!Helper::isPositiveInteger(invalidPositive) &&
			!Helper::isPositiveInteger(emptyPositive) &&
			!Helper::isPositiveInteger(trailingPositive) &&
			!Helper::isPositiveInteger(nullptr))
		{
			std::cout << Helper::EMERALD << "\n[PASS] isPositiveInteger tests\n" << Helper::RESET;
			tests_passed++;
		}
		else
		{
			std::cout << Helper::SCARLET << "\n[FAIL] isPositiveInteger tests\n" << Helper::RESET;
			tests_failed++;
		}

		// ============================================================
		// USER INPUT BOOL TESTS
		// ============================================================

		std::cout << Helper::CYAN << "\n--- UserInputBool Tests ---\n" << Helper::RESET;

		bool boolTest1 = false;
		bool boolTest2 = true;
		bool boolTest3 = false;
		bool boolTest4 = true;

		// Preserve the original input stream.
		std::streambuf* originalInput = std::cin.rdbuf();

		// Test true.
		{
			std::istringstream simulatedInput("true");
			std::cin.rdbuf(simulatedInput.rdbuf());

			Helper::UserInputBool(&boolTest1);
		}

		// Test 1.
		{
			std::istringstream simulatedInput("1");
			std::cin.rdbuf(simulatedInput.rdbuf());

			Helper::UserInputBool(&boolTest2);
		}

		// Test false.
		{
			std::istringstream simulatedInput("false");
			std::cin.rdbuf(simulatedInput.rdbuf());
			Helper::UserInputBool(&boolTest3);
		}

		// Test 0.
		{
			std::istringstream simulatedInput("0");
			std::cin.rdbuf(simulatedInput.rdbuf());

			Helper::UserInputBool(&boolTest4);
		}

		// Restore original input stream.
		std::cin.rdbuf(originalInput);
		std::cin.clear();

		Helper::UserInputBool(nullptr);

		if (boolTest1 &&
			boolTest2 &&
			!boolTest3 &&
			!boolTest4)
		{
			std::cout << Helper::EMERALD << "[PASS] UserInputBool tests\n" << Helper::RESET;
			tests_passed++;
		}
		else
		{
			std::cout << Helper::SCARLET << "[FAIL] UserInputBool tests\n" << Helper::RESET;
			tests_failed++;
		}

		// ============================================================
		// USER INPUT CHAR TESTS
		// ============================================================

		std::cout << Helper::CYAN << "\n--- UserInputChar Tests ---\n" << Helper::RESET;

		char charTest1 = '\0';
		char charTest2 = '\0';
		char charTest3 = '\0';

		// Preserve the original input stream.
		std::streambuf* originalCharInput = std::cin.rdbuf();

		// Test lowercase character.
		{
			std::istringstream simulatedInput("a");
			std::cin.rdbuf(simulatedInput.rdbuf());

			Helper::UserInputChar(&charTest1);
		}

		// Test uppercase character.
		{
			std::istringstream simulatedInput("Z");
			std::cin.rdbuf(simulatedInput.rdbuf());

			Helper::UserInputChar(&charTest2);
		}

		// Test invalid input followed by a valid character.
		{
			std::istringstream simulatedInput("hello\n7");
			std::cin.rdbuf(simulatedInput.rdbuf());

			Helper::UserInputChar(&charTest3);
		}

		// Restore original input stream.
		std::cin.rdbuf(originalCharInput);
		std::cin.clear();

		// Test null pointer handling.
		Helper::UserInputChar(nullptr);

		if (charTest1 == 'a' &&
			charTest2 == 'Z' &&
			charTest3 == '7')
		{
			std::cout << Helper::EMERALD << "[PASS] UserInputChar tests\n" << Helper::RESET;
			tests_passed++;
		}
		else
		{
			std::cout << Helper::SCARLET << "[FAIL] UserInputChar tests\n" << Helper::RESET;
			tests_failed++;
		}

		// ============================================================
		// RANDOM NUMBER GENERATOR TESTS
		// ============================================================

		std::cout << Helper::CYAN << "\n--- RandomNumberGenerator Tests ---\n" << Helper::RESET;

		bool randomTestsPassed = true;

		// Default range: 1-100
		for (int i = 0; i < 8000; i++)
		{
			int randomValue = Helper::RandomNumberGenerator();
			results.scenario_simulations++;

			if (randomValue < 1 || randomValue > 100)
			{
				randomTestsPassed = false;
				break;
			}
		}

		// Custom range: 50-75
		for (int i = 0; i < 8000; i++)
		{
			int randomValue = Helper::RandomNumberGenerator(50, 75);
			results.scenario_simulations++;

			if (randomValue < 50 || randomValue > 75)
			{
				randomTestsPassed = false;
				break;
			}
		}

		// Negative range: -20 to 20
		for (int i = 0; i < 8000; i++)
		{
			int randomValue = Helper::RandomNumberGenerator(-20, 20);
			results.scenario_simulations++;

			if (randomValue < -20 || randomValue > 20)
			{
				randomTestsPassed = false;
				break;
			}
		}

		// Equal range: 10-10
		for (int i = 0; i < 600; i++)
		{
			results.scenario_simulations++;

			if (Helper::RandomNumberGenerator(10, 10) != 10)
			{
				randomTestsPassed = false;
				break;
			}
		}

		results.scenario_simulations++;

		if (Helper::RandomNumberGenerator(20, 10) != 0)
		{
			randomTestsPassed = false;
		}


		if (randomTestsPassed)
		{
			std::cout << Helper::EMERALD << "[PASS] RandomNumberGenerator tests\n" << Helper::RESET;
			tests_passed++;
		}
		else
		{
			std::cout << Helper::SCARLET << "[FAIL] RandomNumberGenerator tests\n" << Helper::RESET;
			tests_failed++;
		}

		std::cout << Helper::CYAN << "\n--- SafeDivide Tests ---\n" << Helper::RESET;

		if (Helper::SafeDivide(10, 2) == 5 &&
			Helper::SafeDivide(9, 2) == 4 &&
			Helper::SafeDivide(-10, 2) == -5 &&
			Helper::SafeDivide(10, -2) == -5 &&
			Helper::SafeDivide(-10, -2) == 5 &&
			Helper::SafeDivide(0, 5) == 0 &&
			Helper::SafeDivide(100, 0) == 0)
		{
			std::cout << Helper::EMERALD << "[PASS] SafeDivide tests\n" << Helper::RESET;
			tests_passed++;
		}
		else
		{
			std::cout << Helper::SCARLET << "[FAIL] SafeDivide tests\n" << Helper::RESET;
			tests_failed++;
		}

		std::cout << Helper::CYAN << "\n--- VectorSum Tests ---\n" << Helper::RESET;

		std::vector<int> sumVector1 = { 1, 2, 3, 4, 5 };
		std::vector<int> sumVector2 = { -1, -2, -3, -4, -5 };
		std::vector<int> sumVector3 = { -10, 20, -5, 15 };
		std::vector<int> sumVector4 = {};
		std::vector<int> sumVector5 = { 100 };
		std::vector<int> sumVector6 = { 5, 5, 5, 5 };

		if (Helper::VectorSum(&sumVector1) == 15 &&
			Helper::VectorSum(&sumVector2) == -15 &&
			Helper::VectorSum(&sumVector3) == 20 &&
			Helper::VectorSum(&sumVector4) == 0 &&
			Helper::VectorSum(&sumVector5) == 100 &&
			Helper::VectorSum(&sumVector6) == 20 &&
			Helper::VectorSum(nullptr) == 0)
		{
			std::cout << Helper::EMERALD << "[PASS] VectorSum tests\n" << Helper::RESET;
			tests_passed++;
		}
		else
		{
			std::cout << Helper::SCARLET << "[FAIL] VectorSum tests\n" << Helper::RESET;
			tests_failed++;
		}

		std::cout << Helper::CYAN << "\n--- PrintIntegerHex Tests ---\n" << Helper::RESET;

		int hexValue1 = 42;
		int hexValue2 = 255;
		int hexValue3 = 0;
		int hexValue4 = -1;

		std::ostringstream hexOutput;
		std::streambuf* originalCoutBuffer = std::cout.rdbuf();

		std::cout.rdbuf(hexOutput.rdbuf());

		Helper::PrintIntegerHex(&hexValue1);
		Helper::PrintIntegerHex(&hexValue2);
		Helper::PrintIntegerHex(&hexValue3);
		Helper::PrintIntegerHex(&hexValue4);
		Helper::PrintIntegerHex(nullptr);

		std::cout.rdbuf(originalCoutBuffer);

		std::string expectedHexOutput =
			"Hexadecimal: 0x2a\n"
			"Hexadecimal: 0xff\n"
			"Hexadecimal: 0x0\n"
			"Hexadecimal: 0xffffffff\n"
			"Invalid integer pointer.\n";

		if (hexOutput.str() == expectedHexOutput)
		{
			std::cout << Helper::EMERALD << "[PASS] PrintIntegerHex tests\n" << Helper::RESET;
			tests_passed++;
		}
		else
		{
			std::cout << Helper::SCARLET << "[FAIL] PrintIntegerHex tests\n" << Helper::RESET;
			tests_failed++;
		}

		std::cout << Helper::CYAN << "\n--- PrintIntegerBinary Tests ---\n" << Helper::RESET;

		int binaryValue1 = 0;
		int binaryValue2 = 1;
		int binaryValue3 = 5;
		int binaryValue4 = -1;

		FILE* tempOutput = nullptr;

		if (tmpfile_s(&tempOutput) != 0)
		{
			tempOutput = nullptr;
		}
		int originalStdout = _dup(_fileno(stdout));

		bool binaryTestsPassed = false;

		if (tempOutput != nullptr && originalStdout != -1)
		{
			fflush(stdout);

			_dup2(_fileno(tempOutput), _fileno(stdout));

			Helper::PrintIntegerBinary(&binaryValue1);
			printf("\n");
			Helper::PrintIntegerBinary(&binaryValue2);
			printf("\n");
			Helper::PrintIntegerBinary(&binaryValue3);
			printf("\n");
			Helper::PrintIntegerBinary(&binaryValue4);
			printf("\n");
			Helper::PrintIntegerBinary(nullptr);

			fflush(stdout);

			_dup2(originalStdout, _fileno(stdout));
			_close(originalStdout);

			rewind(tempOutput);

			char binaryOutput[256] = {};
			fread(binaryOutput, 1, sizeof(binaryOutput) - 1, tempOutput);

			std::string expectedBinaryOutput =
				"00000000000000000000000000000000\n"
				"00000000000000000000000000000001\n"
				"00000000000000000000000000000101\n"
				"11111111111111111111111111111111\n"
				"Error: Null pointer passed.\n";

			binaryTestsPassed = (std::string(binaryOutput) == expectedBinaryOutput);

			fclose(tempOutput);
		}

		if (binaryTestsPassed)
		{
			std::cout << Helper::EMERALD << "[PASS] PrintIntegerBinary tests\n" << Helper::RESET;
			tests_passed++;
		}
		else
		{
			std::cout << Helper::SCARLET << "[FAIL] PrintIntegerBinary tests\n" << Helper::RESET;
			tests_failed++;
		}

		std::cout << Helper::CYAN << "\n--- PrintIntegerOct Tests ---\n" << Helper::RESET;

		int octValue1 = 8;
		int octValue2 = 64;
		int octValue3 = 0;
		int octValue4 = 511;
		int octValue5 = 10;

		std::ostringstream octOutput;
		std::streambuf* originalOctBuffer = std::cout.rdbuf();

		std::cout.rdbuf(octOutput.rdbuf());

		Helper::PrintIntegerOct(&octValue1);
		Helper::PrintIntegerOct(&octValue2);
		Helper::PrintIntegerOct(&octValue3);
		Helper::PrintIntegerOct(&octValue4);
		Helper::PrintIntegerOct(&octValue5);
		Helper::PrintIntegerOct(nullptr);

		std::cout.rdbuf(originalOctBuffer);

		std::string expectedOctOutput =
			"Octal: 10\n"
			"Octal: 100\n"
			"Octal: 0\n"
			"Octal: 777\n"
			"Octal: 12\n"
			"Invalid integer pointer.\n";

		if (octOutput.str() == expectedOctOutput)
		{
			std::cout << Helper::EMERALD << "[PASS] PrintIntegerOct tests\n" << Helper::RESET;
			tests_passed++;
		}
		else
		{
			std::cout << Helper::SCARLET << "[FAIL] PrintIntegerOct tests\n" << Helper::RESET;
			tests_failed++;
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
		testAnomalyRegistration(tests_passed, tests_failed);
		testAnomalyCatalog(tests_passed, tests_failed);
		testResearchSystem(tests_passed, tests_failed);
		testStaffRoster(tests_passed, tests_failed);

		// Helper system tests
		testHelperFunctions(tests_passed, tests_failed, results);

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

		return results;
	}
}