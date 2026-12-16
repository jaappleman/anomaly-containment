
#include "Facility.h"

#include "Staff.h"
#include "Helper.h"
#include "Anomaly.h"
#include "FacilityProject.h"
#include "FacilityDepartmentProject.h"

#include <algorithm>
#include <iostream>
#include <vector>
#include <memory>

// ============================================================
// Facility.cpp
// Purpose: Implements core facility functionality, including
//          resource management, status displays, and anomaly
//          lookup.
// ============================================================

// ===================== Constructor ==========================

Facility::Facility()
    : power(100),
    credits(1500),
    facilityStability(100),
    researchPoints(0),
    currentDay(1),
    facilityUpgradeLevels(8, 0),
    facilityDepartmentsBuilt(10, false)
{
    // Initialize starter anomalies.
    anomalies.emplace_back(
        1,
        "The Whispering Archive",
        "A shifting archive containing records that rewrite themselves.",
        45
    );

    anomalies.emplace_back(
        2,
        "The Forgotten Signal",
        "A repeating signal originating from an unknown source.",
        10
    );
}

// =================== Display Functions ======================


// Display current facility statistics.
void Facility::displayStatus() const
{
    // Position the facility status panel on the right.
    Helper::MoveCursor(60, 0);

    std::cout << Helper::CYAN
        << "============================= FACILITY STATUS ===="
        << Helper::RESET << '\n';

    Helper::MoveCursor(60, 2);
    std::cout << "Current Day: " << currentDay;

    Helper::MoveCursor(60, 3);
    std::cout << "Power: " << power;

    Helper::MoveCursor(60, 4);
    std::cout << "Credits: " << credits;

    Helper::MoveCursor(60, 5);
    std::cout << "Government Funding: "
        << calculateGovernmentFunding()
        << " credits/day";

    Helper::MoveCursor(60, 6);
    std::cout << "Research Points: " << researchPoints;

    Helper::MoveCursor(60, 7);
    std::cout << "Facility Stability: " << facilityStability << "%";

    Helper::MoveCursor(60, 8);
    std::cout << "Registered Anomalies: " << anomalies.size();

    Helper::MoveCursor(60, 9);
    std::cout << "Registered Staff: " << staffRoster.size();

    Helper::MoveCursor(60, 11);
    std::cout << Helper::CYAN << "==================================================" << Helper::RESET;
}


// Display a page of registered anomalies in designation order.
void Facility::displayAnomalies(short startRow, int page) const
{
    constexpr int anomaliesPerPage = 10;

    // Position the anomaly registry in the right panel.
    Helper::MoveCursor(60, startRow);

    std::cout << "=============================="
        << Helper::CYAN << " ANOMALY STATUS "
        << Helper::RESET << "====\n\n";

    // Handle an empty anomaly registry.
    if (anomalies.empty())
    {
        Helper::MoveCursor(60, startRow + 2);

        std::cout << "No registered anomalies.\n";

        return;
    }

    // Ensure the requested page is valid.
    if (page < 0 || page >= getAnomalyPageCount())
    {
        return;
    }

    // Create a temporary collection of non-owning anomaly pointers.
    std::vector<const Anomaly*> sortedAnomalies;

    sortedAnomalies.reserve(anomalies.size());

    // Store the address of each registered anomaly.
    for (const Anomaly& anomaly : anomalies)
    {
        sortedAnomalies.push_back(&anomaly);
    }

    // Sort the display collection by ascending anomaly ID.
    std::sort(
        sortedAnomalies.begin(),
        sortedAnomalies.end(),
        [](const Anomaly* first, const Anomaly* second)
        {
            return first->getAnomalyId() <
                second->getAnomalyId();
        }
    );

    // Calculate the range of anomalies on the current page.
    const int startIndex = page * anomaliesPerPage;

    const int anomalyCount =
        static_cast<int>(sortedAnomalies.size());

    // Display the sorted anomalies belonging to the current page.
    for (int i = startIndex;
        i < anomalyCount && i < startIndex + anomaliesPerPage;
        ++i)
    {
        sortedAnomalies[i]->displayInfo();
    }
}

// Retrieve the total number of anomaly registry pages.
int Facility::getAnomalyPageCount() const
{
    constexpr int anomaliesPerPage = 10;

    const int anomalyCount = static_cast<int>(anomalies.size());

    // Ensure an empty registry still has one display page.
    if (anomalyCount == 0)
    {
        return 1;
    }

    // Calculate the page count using rounded-up integer division.
    return (anomalyCount + anomaliesPerPage - 1)
        / anomaliesPerPage;
}

// ================= Resource Management ======================

// Adjust facility power, preventing negative values.
void Facility::adjustPower(int change_amount)
{
    power += change_amount;

    if (power < 0)
    {
        power = 0;
    }
}

// Adjust facility credits, preventing negative values.
void Facility::adjustCredits(int change_amount)
{
    credits += change_amount;

    if (credits < 0)
    {
        credits = 0;
    }
}

// Adjust facility stability, keeping it between 0 and 100.
void Facility::adjustFacilityStability(int change_amount)
{
    facilityStability = std::clamp(
        facilityStability + change_amount, 0, 100);
}

// Add research points, ignoring nonpositive amounts.
void Facility::addResearchPoints(int research_amount)
{
    if (research_amount <= 0)
    {
        return;
    }

    researchPoints += research_amount;
}

// Spend research points if sufficient points are available.
bool Facility::spendResearchPoints(int research_cost)
{
    if (research_cost <= 0)
    {
        return false;
    }

    if (researchPoints < research_cost)
    {
        return false;
    }

    researchPoints -= research_cost;

    return true;
}

// ======================== Getters ============================

int Facility::getPower() const
{
    return power;
}

int Facility::getCredits() const
{
    return credits;
}

int Facility::getFacilityStability() const
{
    return facilityStability;
}

int Facility::getCurrentDay() const
{
    return currentDay;
}

int Facility::getResearchPoints() const
{
    return researchPoints;
}

// =============== Access for User Interface ===================

// Return a read-only view of the staff roster.
std::vector<const Staff*> Facility::getStaffRoster() const
{
    std::vector<const Staff*> roster;

    for (const auto& staff : staffRoster)
    {
        roster.push_back(staff.get());
    }

    return roster;
}

// Return a read-only reference to registered anomalies.
const std::vector<Anomaly>& Facility::getAnomalies() const
{
    return anomalies;
}

// Return a read-only view of active facility projects.
std::vector<const FacilityProject*> Facility::getActiveProjects() const
{
    std::vector<const FacilityProject*> projects;

    for (const auto& project : activeProjects)
    {
        projects.push_back(project.get());
    }

    return projects;
}

// ================= Anomaly Management =======================

// Find an anomaly by ID and return its address.
Anomaly* Facility::findAnomalyById(int anomaly_id)
{
    for (Anomaly& anomaly : anomalies)
    {
        if (anomaly.getAnomalyId() == anomaly_id)
        {
            return &anomaly;
        }
    }

    return nullptr;
}

// Add a newly discovered anomaly to the live registry.
bool Facility::addAnomaly(const Anomaly& new_anomaly)
{
    // Prevent duplicate anomaly IDs.
    if (findAnomalyById(new_anomaly.getAnomalyId()) != nullptr)
    {
        return false;
    }

    anomalies.push_back(new_anomaly);

    return true;
}