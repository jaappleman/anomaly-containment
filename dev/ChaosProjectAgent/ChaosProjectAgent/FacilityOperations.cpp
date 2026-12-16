#include "Facility.h"
#include "Helper.h"
#include "Anomaly.h"
#include "StaffIDGenerator.h"
#include <utility>
#include <limits>
#include <iostream>
#include <iomanip>
#include <vector>
#include <ios>
#include <string>

// ============================================================
// FacilityOperations.cpp
// Purpose: Implements daily facility operations, including
//          resource consumption, anomaly monitoring, government
//          funding, and anomaly maintenance.
// ============================================================

// ===================== Daily Operations =====================

// Advance the facility by one in-game day.
void Facility::advanceDay()
{
    // Reset resource tracking for the new in-game day.
    dailyResourceChanges = DailyResourceChanges{};
    currentDay++;

    // Receive government funding, including technology bonuses.
    int governmentFunding = calculateGovernmentFunding();

    adjustCredits(governmentFunding);

    dailyResourceChanges.creditsReceived = governmentFunding;

    std::cout << "\nGovernment funding received: "
        << governmentFunding << " credits.\n";

    // Process the facility's daily operations.
    consumeDailyPower();
    processAnomalyStabilityDecay();
    monitorAnomalyStability();

    // Apply daily fatigue before medical treatment.
    processStaffFatigue();

    // Process available personnel contributions.
    processStaffContributions();

    // Apply benefits from previously unlocked technologies.
    processTechBenefits();

    // Apply benefits from completed facility departments.
    processDepartmentBenefits();

    // Apply benefits from completed advanced upgrades.
    processAdvancedUpgradeBenefits();

    // Advance active construction projects.
    processFacilityUpgrades();
    processDepartmentConstruction();

    // Advance technology development after applying daily benefits.
    processTechDevelopment();
}

// Apply passive benefits from completed facility departments.
void Facility::processDepartmentBenefits()
{
    // Research Laboratory: generate additional daily research.
    if (isDepartmentBuilt(1))
    {
        constexpr int researchBonus = 5;

        const int previousResearch = getResearchPoints();

        addResearchPoints(researchBonus);

        dailyResourceChanges.researchGenerated +=
            getResearchPoints() - previousResearch;
    }

    // Facility Expansion: enhance power and research generation.
    if (isDepartmentBuilt(9))
    {
        constexpr int powerBonus = 20;
        constexpr int researchBonus = 10;

        // Apply and record additional power generation.
        const int previousPower = getPower();

        adjustPower(powerBonus);

        dailyResourceChanges.powerRestored +=
            getPower() - previousPower;

        // Apply and record additional research generation.
        const int previousResearch = getResearchPoints();

        addResearchPoints(researchBonus);

        dailyResourceChanges.researchGenerated +=
            getResearchPoints() - previousResearch;
    }
}

// Apply passive benefits from completed advanced upgrades.
void Facility::processAdvancedUpgradeBenefits()
{
    // Advanced Energy Network: +10 power per level.
    const int powerBonus = getUpgradeLevel(4) * 10;

    if (powerBonus > 0)
    {
        const int previousPower = getPower();

        adjustPower(powerBonus);

        dailyResourceChanges.powerRestored +=
            getPower() - previousPower;
    }

    // Reinforced Containment Network:
    // +5 facility stability per level.
    const int stabilityBonus = getUpgradeLevel(5) * 5;

    if (stabilityBonus > 0)
    {
        const int previousStability = getFacilityStability();

        adjustFacilityStability(stabilityBonus);

        dailyResourceChanges.stabilityRestored +=
            getFacilityStability() - previousStability;
    }

    // Autonomous Research Network:
    // +5 research points per level.
    const int researchBonus = getUpgradeLevel(6) * 5;

    if (researchBonus > 0)
    {
        const int previousResearch = getResearchPoints();

        addResearchPoints(researchBonus);

        dailyResourceChanges.researchGenerated +=
            getResearchPoints() - previousResearch;
    }
}

// Consume power required for daily facility operations.
void Facility::consumeDailyPower()
{
    // Apply daily facility power consumption.
    adjustPower(-10);

    // Record the power consumed during the current day.
    dailyResourceChanges.powerConsumed = 10;
}

// Apply daily stability decay and record anomaly changes.
void Facility::processAnomalyStabilityDecay()
{
    // Clear the previous day's anomaly report.
    dailyAnomalyStability.clear();

    // Calculate the combined containment technology benefit.
    int decayReduction =
        getTechEffectBonus(TechEffect::CONTAINMENT_ENHANCEMENT);

    // Containment Monitoring reduces daily anomaly stability decay.
    if (isDepartmentBuilt(6))
    {
        constexpr int containmentBonus = 1;

        decayReduction += containmentBonus;
    }

    // Process every registered anomaly.
    for (Anomaly& anomaly : anomalies)
    {
        // Capture the anomaly's previous stability.
        int previous_stability = anomaly.getStability();

        // Apply daily stability decay with containment enhancement.
        anomaly.applyDailyStabilityDecay(decayReduction);

        // Capture the updated stability.
        int current_stability = anomaly.getStability();

        // Create the daily anomaly report.
        DailyAnomalyStability report;

        report.anomalyId = anomaly.getAnomalyId();
        report.anomalyName = anomaly.getAnomalyName();

        report.previousStability = previous_stability;
        report.stabilityLost =
            previous_stability - current_stability;

        report.currentStability = current_stability;
        report.currentStatus = anomaly.getStatus();

        // Store the completed report.
        dailyAnomalyStability.push_back(report);
    }
}

// Display the daily facility operations report.
void Facility::displayDailyOperationsReport() const
{
    std::cout << "\n"
        << Helper::EMERALD
        << "====================================================================\n"
        << "                    CHAOS INTERNAL NETWORK\n"
        << "                    DAILY OPERATIONS REPORT\n"
        << "====================================================================\n"
        << Helper::RESET;

    std::cout << "\nFacility Day: " << currentDay << '\n';

    // ==================================================
    // ANOMALY STABILITY MONITORING
    // ==================================================

    std::cout << "\n"
        << Helper::CYAN
        << "--------------- ANOMALY STABILITY MONITORING ---------------\n"
        << Helper::RESET;

    if (dailyAnomalyStability.empty())
    {
        std::cout << "No anomaly stability records available.\n";
    }
    else
    {
        for (const DailyAnomalyStability& report : dailyAnomalyStability)
        {
            std::cout << "\nAnomaly ID: AX"
                << std::right
                << std::setfill('0')
                << std::setw(3)
                << report.anomalyId
                << std::setfill(' ');

            std::cout << "\nName: "
                << report.anomalyName;

            std::cout << "\nStability: "
                << report.previousStability << "% -> "
                << report.currentStability << "%";

            std::cout << "\nStability Lost: "
                << report.stabilityLost << "%";

            std::cout << "\nCurrent Status: "
                << report.currentStatus << '\n';
        }
    }

    // ==================================================
    // DAILY STAFF CONTRIBUTIONS
    // ==================================================

    std::cout << "\n"
        << Helper::CYAN
        << "---------------- DAILY STAFF CONTRIBUTIONS ----------------\n"
        << Helper::RESET;

    if (dailyStaffContributions.empty())
    {
        std::cout << "No staff contributions recorded today.\n";
    }
    else
    {
        for (const DailyStaffContribution& contribution :
            dailyStaffContributions)
        {
            std::cout << "\n"
                << Helper::CYAN << "Staff ID: STF-"
                << std::right
                << std::setfill('0')
                << std::setw(3)
                << contribution.staffId
                << std::setfill(' ')
                << Helper::RESET;

            std::cout << "\nName: "
                << contribution.staffName;

            std::cout << "\nSpecialization: "
                << contribution.specialization;

            std::cout << "\nContribution: +"
                << contribution.contributionAmount;

            // Identify the resource affected by the contribution.
            if (contribution.specialization == "Researcher")
            {
                std::cout << " Research Points\n";
            }
            else if (contribution.specialization == "Technician")
            {
                std::cout << " Power\n";
            }
            else if (contribution.specialization == "Security Officer")
            {
                std::cout << " Facility Stability\n";
            }
            else if (contribution.specialization == "Containment Specialist")
            {
                std::cout << " Anomaly Stability\n";
            }
            else if (contribution.specialization == "Medical Officer")
            {
                std::cout << " Staff Condition\n";
            }
        }
    }

    // ==================================================
    // FACILITY UPGRADE PROGRESS
    // ==================================================

    std::cout << "\n"
        << Helper::CYAN
        << "---------------- FACILITY UPGRADE PROGRESS -----------------\n"
        << Helper::RESET;

    if (dailyUpgradeProgress.empty())
    {
        std::cout << "No facility upgrade activity recorded today.\n";
    }
    else
    {
        for (const DailyProjectProgress& progress : dailyUpgradeProgress)
        {
            std::cout << "\nUpgrade: "
                << progress.projectName;

            std::cout << "\nProgress: "
                << progress.totalDuration - progress.daysRemaining
                << "/" << progress.totalDuration << " days";

            std::cout << "\nDays Remaining: "
                << progress.daysRemaining;

            std::cout << "\nStatus: "
                << (progress.completed ? "Completed" : "In Progress")
                << '\n';
        }
    }

    // ==================================================
    // DEPARTMENT CONSTRUCTION PROGRESS
    // ==================================================

    std::cout << "\n"
        << Helper::CYAN
        << "------------- DEPARTMENT CONSTRUCTION PROGRESS -------------\n"
        << Helper::RESET;

    if (dailyDepartmentProgress.empty())
    {
        std::cout << "No department construction activity recorded today.\n";
    }
    else
    {
        for (const DailyProjectProgress& progress : dailyDepartmentProgress)
        {
            std::cout << "\nDepartment: "
                << progress.projectName;

            std::cout << "\nProgress: "
                << progress.totalDuration - progress.daysRemaining
                << "/" << progress.totalDuration << " days";

            std::cout << "\nDays Remaining: "
                << progress.daysRemaining;

            std::cout << "\nStatus: "
                << (progress.completed ? "Completed" : "In Progress")
                << '\n';
        }
    }

    // ==================================================
    // DAILY REPORT FOOTER
    // ==================================================

    std::cout << "\n"
        << Helper::EMERALD
        << "====================================================================\n"
        << "                        END OF DAILY REPORT\n"
        << "====================================================================\n"
        << Helper::RESET;
}


// Retrieve daily anomaly stability changes.
const std::vector<DailyAnomalyStability>&
Facility::getDailyAnomalyStability() const
{
    return dailyAnomalyStability;
}

// Monitor anomaly stability and apply facility penalties.
void Facility::monitorAnomalyStability()
{
    // Reset the daily monitoring penalty.
    dailyResourceChanges.stabilityPenalties = 0;

    for (const Anomaly& anomaly : anomalies)
    {
        if (anomaly.getStability() <= 30)
        {
            // Apply the facility stability penalty.
            adjustFacilityStability(-5);

            // Record the penalty applied during the current day.
            dailyResourceChanges.stabilityPenalties += 5;
        }
    }
}

// ================= Government Funding =======================

// Calculate government funding based on anomaly count,
// stability, completed departments, and unlocked technologies.
int Facility::calculateGovernmentFunding() const
{
    const int base_funding_per_anomaly = 100;

    int total_funding = 0;

    for (const Anomaly& anomaly : anomalies)
    {
        total_funding += base_funding_per_anomaly
            * anomaly.getStability() / 100;
    }

    // Include additional funding from unlocked technologies.
    total_funding +=
        getTechEffectBonus(TechEffect::FUNDING_ENHANCEMENT);

    // Secure Storage provides additional daily funding.
    if (isDepartmentBuilt(5))
    {
        constexpr int fundingBonus = 50;

        total_funding += fundingBonus;
    }

    // Facility Expansion provides additional daily funding.
    if (isDepartmentBuilt(9))
    {
        constexpr int fundingBonus = 250;

        total_funding += fundingBonus;
    }

    // Institutional Support Network:
    // +100 daily credits per completed upgrade level.
    total_funding += getUpgradeLevel(7) * 100;

    return total_funding;
}

// ================= State Restoration ========================

// Restore validated facility resources from saved game data.
bool Facility::restoreResources(
    int saved_day,
    int saved_power,
    int saved_credits,
    int saved_stability,
    int saved_research
)
{
    // Validate all saved resource values before restoring state.
    if (saved_day < 1 ||
        saved_power < 0 ||
        saved_credits < 0 ||
        saved_stability < 0 ||
        saved_stability > 100 ||
        saved_research < 0)
    {
        return false;
    }

    // Restore the saved facility resources.
    currentDay = saved_day;
    power = saved_power;
    credits = saved_credits;
    facilityStability = saved_stability;
    researchPoints = saved_research;

    return true;
}

// Replace the current anomaly registry with validated saved data.
bool Facility::restoreAnomalies(
    const std::vector<Anomaly>& saved_anomalies
)
{
    // Track anomaly IDs to prevent duplicate registrations.
    std::vector<int> registeredIDs;

    // Validate every anomaly before replacing the registry.
    for (const Anomaly& anomaly : saved_anomalies)
    {
        const int anomalyID = anomaly.getAnomalyId();
        const int stability = anomaly.getStability();

        // Validate the anomaly ID and stability.
        if (anomalyID < 0 ||
            stability < 0 ||
            stability > 100)
        {
            return false;
        }

        // Reject duplicate anomaly IDs.
        if (std::find(
            registeredIDs.begin(),
            registeredIDs.end(),
            anomalyID
        ) != registeredIDs.end())
        {
            return false;
        }

        registeredIDs.push_back(anomalyID);
    }

    // Replace the existing registry after successful validation.
    anomalies = saved_anomalies;

    return true;
}

// Replace the personnel roster with validated saved staff.
bool Facility::restoreStaffRoster(
    std::vector<std::unique_ptr<Staff>> saved_staff
)
{
    // Track registered IDs and the highest restored ID.
    std::vector<int> registeredIDs;
    int highestStaffID = 0;

    // Validate every employee before replacing the roster.
    for (const auto& staff : saved_staff)
    {
        // Reject null staff pointers.
        if (staff == nullptr)
        {
            return false;
        }

        const int staffID = staff->getStaffId();

        // Validate the employee's identity.
        if (staffID <= StaffIDGenerator::AX000_DESIGNATION ||
            staffID >= (std::numeric_limits<int>::max)() - 1)
        {
            return false;
        }

        // Reject duplicate staff IDs.
        if (std::find(
            registeredIDs.begin(),
            registeredIDs.end(),
            staffID
        ) != registeredIDs.end())
        {
            return false;
        }

        registeredIDs.push_back(staffID);

        // Track the highest restored employee ID.
        highestStaffID = (std::max)(highestStaffID, staffID);
    }

    // Transfer ownership of the reconstructed personnel.
    staffRoster = std::move(saved_staff);

    // Prevent future staff ID collisions.
    StaffIDGenerator::synchronizeStaffID(highestStaffID);

    return true;
}

// Display a concise summary of the current day's operations.
void Facility::displayDailyOperationsSummary() const
{
    // Display numerical changes using consistent colors and signs.
    const auto displayChange = [](int value, bool percentage = false)
        {
            if (value > 0)
            {
                std::cout << Helper::EMERALD << "+" << value;
            }
            else if (value < 0)
            {
                std::cout << Helper::SCARLET << value;
            }
            else
            {
                std::cout << Helper::WHITE << "0";
            }

            // Display a percentage symbol when required.
            if (percentage)
            {
                std::cout << "%";
            }

            // Restore the default console formatting.
            std::cout << Helper::RESET;
        };

    // Display the compact daily operations heading.
    std::cout << "\n"
        << Helper::EMERALD
        << "================ DAILY OPERATIONS SUMMARY ================\n"
        << Helper::RESET;

    std::cout << "Facility Day: " << currentDay << '\n';

    // Calculate net daily resource changes.
    const int netPower =
        dailyResourceChanges.powerRestored
        - dailyResourceChanges.powerConsumed;

    const int netFacilityStability =
        dailyResourceChanges.stabilityRestored
        - dailyResourceChanges.stabilityPenalties;

    // Display daily resource changes.
    std::cout << "\n"
        << Helper::CYAN
        << "RESOURCE CHANGES\n"
        << Helper::RESET;

    std::cout << "Credits: ";
    displayChange(dailyResourceChanges.creditsReceived);

    std::cout << " | Power: ";
    displayChange(netPower);
    std::cout << '\n';

    std::cout << "Facility Stability: ";
    displayChange(netFacilityStability, true);

    std::cout << " | Research: ";
    displayChange(dailyResourceChanges.researchGenerated);
    std::cout << '\n';

    // Calculate total anomaly stability lost through daily decay.
    int totalStabilityLost = 0;

    for (const DailyAnomalyStability& report : dailyAnomalyStability)
    {
        totalStabilityLost += report.stabilityLost;
    }

    // Calculate the net anomaly stability change.
    const int netAnomalyStability =
        dailyResourceChanges.anomalyStabilityRestored
        - totalStabilityLost;

    // Display anomaly monitoring totals.
    std::cout << "\n"
        << Helper::CYAN
        << "ANOMALY MONITORING\n"
        << Helper::RESET;

    std::cout << "Anomalies Monitored: "
        << dailyAnomalyStability.size() << '\n';

    std::cout << "Decay: ";
    displayChange(-totalStabilityLost, true);

    std::cout << " | Restored: ";
    displayChange(
        dailyResourceChanges.anomalyStabilityRestored,
        true
    );

    std::cout << " | Net: ";
    displayChange(netAnomalyStability, true);
    std::cout << '\n';

    // Calculate the net daily personnel condition change.
    const int netStaffCondition =
        dailyResourceChanges.staffConditionRestored
        - dailyResourceChanges.staffConditionLost;

    // Display daily personnel condition changes.
    std::cout << "\n"
        << Helper::CYAN
        << "PERSONNEL CONDITION\n"
        << Helper::RESET;

    std::cout << "Lost: ";
    displayChange(-dailyResourceChanges.staffConditionLost);

    std::cout << " | Restored: ";
    displayChange(dailyResourceChanges.staffConditionRestored);

    std::cout << " | Net: ";
    displayChange(netStaffCondition);

    std::cout << " points\n";

    // Calculate completed facility projects.
    int completedUpgrades = 0;
    int completedDepartments = 0;

    for (const DailyProjectProgress& progress : dailyUpgradeProgress)
    {
        if (progress.completed)
        {
            completedUpgrades++;
        }
    }

    for (const DailyProjectProgress& progress : dailyDepartmentProgress)
    {
        if (progress.completed)
        {
            completedDepartments++;
        }
    }

    // Display compact project activity totals.
    std::cout << "\n"
        << Helper::CYAN
        << "PROJECT ACTIVITY\n"
        << Helper::RESET;

    std::cout << "Upgrades Completed: "
        << completedUpgrades
        << " | Departments Completed: "
        << completedDepartments << '\n';
}

// ================= Anomaly Maintenance =======================

// Perform maintenance on an anomaly if sufficient resources exist.
bool Facility::performAnomalyMaintenance(int anomaly_id, int repair_amount)
{
    const int maintenance_cost = 50;
    const int power_cost = 10;

    Anomaly* anomaly = findAnomalyById(anomaly_id);

    // Verify that the requested anomaly exists.
    if (anomaly == nullptr)
    {
        return false;
    }

    // Check whether the facility can afford maintenance.
    if (credits < maintenance_cost)
    {
        return false;
    }

    // Check whether sufficient power is available.
    if (power < power_cost)
    {
        return false;
    }

    // Deduct resources and perform maintenance.
    adjustCredits(-maintenance_cost);
    adjustPower(-power_cost);
    anomaly->performMaintenance(repair_amount);

    return true;
}
