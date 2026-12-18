#include "Anomaly.h"
#include "Facility.h"
#include "Helper.h"
#include "StaffIDGenerator.h"
#include <algorithm>
#include <iomanip>
#include <ios>
#include <iostream>
#include <limits>
#include <string>
#include <utility>
#include <vector>

// ============================================================
// FacilityOperations.cpp
// Purpose: Implements daily facility operations, including
//          resource consumption, anomaly monitoring, government
//          funding, and anomaly maintenance.
// ============================================================

// ===================== Daily Operations =====================

// Record an individual resource transaction during daily operations.
void Facility::recordResourceTransaction(
    const std::string& source,
    const std::string& resource_name,
    int previous_amount,
    int requested_change,
    int current_amount
)
{
    // Ignore transactions outside the active operational day.
    if (!dailyResourceRecordingActive ||
        dailyOperationsRecord.operationalDay != currentDay ||
        dailyOperationsRecord.reportFinalized)
    {
        return;
    }

    // Construct the individual resource transaction.
    DailyResourceTransaction transaction;

    transaction.source = source;
    transaction.resourceName = resource_name;
    transaction.previousAmount = previous_amount;
    transaction.requestedChange = requested_change;
    transaction.actualChange = current_amount - previous_amount;
    transaction.currentAmount = current_amount;

    // Preserve the transaction in chronological order.
    dailyOperationsRecord.resourceTransactions.push_back(
        transaction
    );
}

// Retrieve the consolidated daily operational snapshot.
const DailyOperationsRecord& Facility::getDailyOperationsRecord() const
{
    return dailyOperationsRecord;
}


// Record a random event and its individual anomaly consequences.
void Facility::recordDailyRandomEvent(
    const DailyRandomEvent& event
)
{
    // Reject event recording outside the active operational day.
    if (!dailyResourceRecordingActive ||
        dailyOperationsRecord.operationalDay != currentDay ||
        dailyOperationsRecord.reportFinalized)
    {
        return;
    }

    // Attribute individual stability changes to monitored anomalies.
    for (const DailyRandomEventAnomalyChange& change :
        event.anomalyChanges)
    {
        for (DailyAnomalyStability& report :
            dailyOperationsRecord.anomalyStability)
        {
            if (report.anomalyId == change.anomalyId)
            {
                report.otherStabilityChange +=
                    change.actualChange;

                break;
            }
        }
    }

    // Preserve the emergency broadcast title.
    dailyOperationsRecord.randomEventMessages.push_back(
        event.eventName
    );

    // Preserve the complete structured event record.
    dailyOperationsRecord.randomEvents.push_back(event);
}

// Record the automatic save result and finalize the daily report.
void Facility::finalizeDailyOperationsRecord(bool save_successful)
{
    // Reject finalization until operational recording has closed.
    if (dailyResourceRecordingActive ||
        dailyOperationsRecord.operationalDay != currentDay ||
        dailyOperationsRecord.reportFinalized)
    {
        return;
    }

    // Ensure finalized reports cannot receive additional transactions.
    dailyResourceRecordingActive = false;

    // Record the automatic save result.
    dailyOperationsRecord.saveAttempted = true;
    dailyOperationsRecord.saveSuccessful = save_successful;

    // Finalize the operational report and make it available.
    dailyOperationsRecord.reportFinalized = true;
    dailyOperationsRecord.reportAvailable = true;
}

// Capture resource balances and totals after daily processing.
void Facility::captureDailyOperationsClosingState()
{
    // Reject closing-state capture outside an active operational day.
    if (!dailyResourceRecordingActive ||
        dailyOperationsRecord.operationalDay != currentDay ||
        dailyOperationsRecord.reportFinalized)
    {
        return;
    }

    // Close resource transaction recording before capturing final balances.
    dailyResourceRecordingActive = false;

    // Capture closing facility resource balances.
    dailyOperationsRecord.closingResources.credits = credits;

    dailyOperationsRecord.closingResources.power = power;

    dailyOperationsRecord.closingResources.facilityStability =
        facilityStability;

    dailyOperationsRecord.closingResources.researchPoints =
        researchPoints;

    // Capture final stability and status for monitored anomalies.
    for (DailyAnomalyStability& report :
        dailyOperationsRecord.anomalyStability)
    {
        const Anomaly* anomaly =
            findAnomalyById(report.anomalyId);

        if (anomaly == nullptr)
        {
            continue;
        }

        report.finalStability = anomaly->getStability();
        report.finalStatus = anomaly->getStatus();
    }

    // Capture registered anomaly and personnel totals.
    dailyOperationsRecord.registeredAnomalies =
        static_cast<int>(anomalies.size());

    dailyOperationsRecord.registeredPersonnel =
        static_cast<int>(staffRoster.size());

    // Capture active facility construction totals.
    dailyOperationsRecord.activeUpgradeProjects =
        static_cast<int>(activeProjects.size());

    dailyOperationsRecord.activeDepartmentProjects =
        static_cast<int>(activeDepartmentProjects.size());

    // Capture the number of registered mission assignments.
    dailyOperationsRecord.activeMissions =
        static_cast<int>(missionAssignments.size());

    // Reset technology totals before counting registry states.
    dailyOperationsRecord.activeTechnologyProjects = 0;
    dailyOperationsRecord.unlockedTechnologies = 0;

    // Capture active and completed technology development totals.
    for (const Tech& tech : technologies)
    {
        if (tech.getIsUnderDevelopment())
        {
            dailyOperationsRecord.activeTechnologyProjects++;
        }

        if (tech.getIsUnlocked())
        {
            dailyOperationsRecord.unlockedTechnologies++;
        }
    }
}

// Initializes the operational record for a new facility day.
void Facility::initializeDailyOperationsRecord()
{
    // Reset all previously recorded operational activity.
    dailyOperationsRecord = DailyOperationsRecord{};

    // Identify the operational day being processed.
    dailyOperationsRecord.operationalDay = currentDay + 1;

    // Capture facility resource balances before daily processing.
    dailyOperationsRecord.openingResources.credits = credits;

    dailyOperationsRecord.openingResources.power = power;

    dailyOperationsRecord.openingResources.facilityStability =
        facilityStability;

    dailyOperationsRecord.openingResources.researchPoints =
        researchPoints;

    // Enable resource transaction recording for the new operational day.
    dailyResourceRecordingActive = true;
}

// Advance the facility by one in-game day.
void Facility::advanceDay()
{
    // Initialize the consolidated operational record.
    initializeDailyOperationsRecord();

    // Advance the facility to the new operational day.
    currentDay++;

    // Capture the government funding breakdown before daily decay.
    dailyOperationsRecord.governmentFunding =
        calculateGovernmentFundingBreakdown();

    // Retrieve the total from the recorded funding calculation.
    const int governmentFunding =
        dailyOperationsRecord.governmentFunding.totalFunding;

    // Capture the credit balance before receiving funding.
    const int previousCredits = credits;

    // Deposit the combined government funding as one transaction.
    adjustCredits(governmentFunding, "Government Funding");

    // Record the actual credits received.
    dailyOperationsRecord.resourceChanges.creditsReceived =
        credits - previousCredits;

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

// Apply individually attributed passive benefits
// from completed facility departments.
void Facility::processDepartmentBenefits()
{
    // Research Laboratory: generate additional daily research.
    if (isDepartmentBuilt(1))
    {
        constexpr int researchBonus = 5;

        const std::string source =
            "Department | ID: 1 | Research Laboratory";

        const int previousResearch = getResearchPoints();

        addResearchPoints(
            researchBonus,
            source
        );

        dailyOperationsRecord.resourceChanges.researchGenerated +=
            getResearchPoints() - previousResearch;
    }

    // Facility Expansion: enhance power and research generation.
    if (isDepartmentBuilt(9))
    {
        constexpr int powerBonus = 20;
        constexpr int researchBonus = 10;

        const std::string source =
            "Department | ID: 9 | Facility Expansion";

        // Apply and record additional power generation.
        const int previousPower = getPower();

        adjustPower(
            powerBonus,
            source
        );

        dailyOperationsRecord.resourceChanges.powerRestored +=
            getPower() - previousPower;

        // Apply and record additional research generation.
        const int previousResearch = getResearchPoints();

        addResearchPoints(
            researchBonus,
            source
        );

        dailyOperationsRecord.resourceChanges.researchGenerated +=
            getResearchPoints() - previousResearch;
    }
}

// Apply individually attributed passive benefits
// from completed advanced upgrades.
void Facility::processAdvancedUpgradeBenefits()
{
    // Advanced Energy Network: +10 power per level.
    const int powerBonus = getUpgradeLevel(4) * 10;

    if (powerBonus > 0)
    {
        const std::string source =
            "Upgrade | ID: 4 | Advanced Energy Network";

        const int previousPower = getPower();

        adjustPower(
            powerBonus,
            source
        );

        dailyOperationsRecord.resourceChanges.powerRestored +=
            getPower() - previousPower;
    }

    // Reinforced Containment Network:
    // +5 facility stability per level.
    const int stabilityBonus = getUpgradeLevel(5) * 5;

    if (stabilityBonus > 0)
    {
        const std::string source =
            "Upgrade | ID: 5 | Reinforced Containment Network";

        const int previousStability = getFacilityStability();

        adjustFacilityStability(
            stabilityBonus,
            source
        );

        dailyOperationsRecord.resourceChanges.stabilityRestored +=
            getFacilityStability() - previousStability;
    }

    // Autonomous Research Network:
    // +5 research points per level.
    const int researchBonus = getUpgradeLevel(6) * 5;

    if (researchBonus > 0)
    {
        const std::string source =
            "Upgrade | ID: 6 | Autonomous Research Network";

        const int previousResearch = getResearchPoints();

        addResearchPoints(
            researchBonus,
            source
        );

        dailyOperationsRecord.resourceChanges.researchGenerated +=
            getResearchPoints() - previousResearch;
    }
}

// Consume daily facility power and record the actual consumption.
void Facility::consumeDailyPower()
{
    // Capture the available power before daily consumption.
    const int previousPower = power;

    // Apply the standard daily power consumption.
    adjustPower(-10, "Daily Facility Power Consumption");

    // Record only the power that was actually consumed.
    dailyOperationsRecord.resourceChanges.powerConsumed =
        previousPower - power;
}


// Apply daily stability decay and record individual anomaly changes.
void Facility::processAnomalyStabilityDecay()
{
    // Clear the previous day's anomaly report.
    dailyOperationsRecord.anomalyStability.clear();

    // Calculate containment technology mitigation.
    const int technologyReduction =
        getTechEffectBonus(
            TechEffect::CONTAINMENT_ENHANCEMENT
        );

    // Calculate containment department mitigation.
    const int departmentReduction =
        isDepartmentBuilt(6) ? 1 : 0;

    // Calculate the combined containment enhancement.
    const int decayReduction =
        technologyReduction + departmentReduction;

    // Process every registered anomaly.
    for (Anomaly& anomaly : anomalies)
    {
        // Initialize the individual anomaly record.
        DailyAnomalyStability report{};

        report.anomalyId = anomaly.getAnomalyId();
        report.anomalyName = anomaly.getAnomalyName();

        // Capture the opening anomaly state.
        report.previousStability = anomaly.getStability();
        report.previousStatus = anomaly.getStatus();

        // Record the underlying decay calculation.
        report.baseDecay =
            anomaly.getBaseDailyStabilityDecay();

        report.technologyDecayReduction =
            technologyReduction;

        report.departmentDecayReduction =
            departmentReduction;

        // Apply the existing daily stability decay.
        anomaly.applyDailyStabilityDecay(decayReduction);

        // Capture the actual post-decay stability.
        report.stabilityAfterDecay =
            anomaly.getStability();

        report.stabilityLost =
            report.previousStability -
            report.stabilityAfterDecay;

        // Preserve the existing post-decay report fields.
        report.currentStability =
            report.stabilityAfterDecay;

        report.currentStatus = anomaly.getStatus();

        // Initialize the final state before subsequent effects.
        report.finalStability = report.currentStability;
        report.finalStatus = report.currentStatus;

        // Preserve the individual anomaly record.
        dailyOperationsRecord.anomalyStability.push_back(
            report
        );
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

    if (dailyOperationsRecord.anomalyStability.empty())
    {
        std::cout << "No anomaly stability records available.\n";
    }
    else
    {
        for (const DailyAnomalyStability& report : dailyOperationsRecord.anomalyStability)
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

    if (dailyOperationsRecord.staffContributions.empty())
    {
        std::cout << "No staff contributions recorded today.\n";
    }
    else
    {
        for (const DailyStaffContribution& contribution :
            dailyOperationsRecord.staffContributions)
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

    if (dailyOperationsRecord.upgradeProgress.empty())
    {
        std::cout << "No facility upgrade activity recorded today.\n";
    }
    else
    {
        for (const DailyProjectProgress& progress : dailyOperationsRecord.upgradeProgress)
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

    if (dailyOperationsRecord.departmentProgress.empty())
    {
        std::cout << "No department construction activity recorded today.\n";
    }
    else
    {
        for (const DailyProjectProgress& progress : dailyOperationsRecord.departmentProgress)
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
    return dailyOperationsRecord.anomalyStability;
}


// Monitor anomaly stability and record actual facility penalties.
void Facility::monitorAnomalyStability()
{
    // Reset the daily monitoring penalty.
    dailyOperationsRecord.resourceChanges.stabilityPenalties = 0;

    for (const Anomaly& anomaly : anomalies)
    {
        if (anomaly.getStability() <= 30)
        {
            // Capture facility stability before applying the penalty.
            const int previousStability = facilityStability;

            // Identify the anomaly responsible for the penalty.
            const std::string source =
                "Critical Anomaly Penalty | ID: " +
                std::to_string(anomaly.getAnomalyId()) +
                " | " +
                anomaly.getAnomalyName();

            // Apply the standard facility stability penalty.
            adjustFacilityStability(-5, source);

            // Calculate the actual stability lost after clamping.
            const int actualPenalty =
                previousStability - facilityStability;

            // Accumulate the actual penalty applied.
            dailyOperationsRecord.resourceChanges.stabilityPenalties +=
                actualPenalty;

            // Attribute the actual penalty to the responsible anomaly.
            for (DailyAnomalyStability& report :
                dailyOperationsRecord.anomalyStability)
            {
                if (report.anomalyId == anomaly.getAnomalyId())
                {
                    report.facilityPenaltyApplied += actualPenalty;
                    break;
                }
            }
        }
    }
}


// ================= Government Funding =======================

// Calculate individual government funding components.
DailyFundingBreakdown Facility::calculateGovernmentFundingBreakdown() const
{
    DailyFundingBreakdown breakdown;

    // Register an individual funding component.
    const auto addComponent =
        [&breakdown](
            const std::string& source_name,
            const std::string& source_type,
            int source_id,
            int source_value,
            int funding_amount
            )
        {
            DailyFundingComponent component;

            component.sourceName = source_name;
            component.sourceType = source_type;
            component.sourceId = source_id;
            component.sourceValue = source_value;
            component.fundingAmount = funding_amount;

            breakdown.components.push_back(component);

            breakdown.totalFunding += funding_amount;
        };

    // ================= Anomaly Funding ======================

    constexpr int base_funding_per_anomaly = 100;

    for (const Anomaly& anomaly : anomalies)
    {
        const int stability = anomaly.getStability();

        const int funding =
            base_funding_per_anomaly * stability / 100;

        addComponent(
            anomaly.getAnomalyName(),
            "Anomaly",
            anomaly.getAnomalyId(),
            stability,
            funding
        );
    }

    // ================= Technology Funding ===================

    for (const Tech& tech : technologies)
    {
        if (!tech.getIsUnlocked())
        {
            continue;
        }

        if (tech.getEffectType() !=
            TechEffect::FUNDING_ENHANCEMENT)
        {
            continue;
        }

        addComponent(
            tech.getTechName(),
            "Technology",
            tech.getTechID(),
            tech.getEffectAmount(),
            tech.getEffectAmount()
        );
    }

    // ================= Department Funding ===================

    // Secure Storage provides 50 additional daily credits.
    if (isDepartmentBuilt(5))
    {
        addComponent(
            "Secure Storage",
            "Department",
            5,
            1,
            50
        );
    }

    // Facility Expansion provides 250 additional daily credits.
    if (isDepartmentBuilt(9))
    {
        addComponent(
            "Facility Expansion",
            "Department",
            9,
            1,
            250
        );
    }

    // ================= Advanced Upgrade Funding =============

    const int institutionalSupportLevel =
        getUpgradeLevel(7);

    if (institutionalSupportLevel > 0)
    {
        addComponent(
            "Institutional Support Network",
            "Upgrade",
            7,
            institutionalSupportLevel,
            institutionalSupportLevel * 100
        );
    }

    return breakdown;
}

// Calculate the total government funding available per day.
int Facility::calculateGovernmentFunding() const
{
    return calculateGovernmentFundingBreakdown().totalFunding;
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


    // Retrieve the opening and closing resource balances.
    const DailyResourceBalance& opening =
        dailyOperationsRecord.openingResources;

    const DailyResourceBalance& closing =
        dailyOperationsRecord.closingResources;

    // Calculate actual net daily resource changes.
    const int netCredits =
        closing.credits - opening.credits;

    const int netPower =
        closing.power - opening.power;

    const int netFacilityStability =
        closing.facilityStability - opening.facilityStability;

    const int netResearch =
        closing.researchPoints - opening.researchPoints;

    // Display daily resource changes.
    std::cout << "\n"
        << Helper::CYAN
        << "RESOURCE CHANGES\n"
        << Helper::RESET;

    std::cout << "Credits: ";
    displayChange(netCredits);

    std::cout << " | Power: ";
    displayChange(netPower);
    std::cout << '\n';

    std::cout << "Facility Stability: ";
    displayChange(netFacilityStability, true);

    std::cout << " | Research: ";
    displayChange(netResearch);
    std::cout << '\n';

    // Calculate individual anomaly stability changes.
    int totalStabilityLost = 0;
    int totalStabilityRestored = 0;
    int totalOtherStabilityChange = 0;

    for (const DailyAnomalyStability& report :
        dailyOperationsRecord.anomalyStability)
    {
        totalStabilityLost += report.stabilityLost;
        totalStabilityRestored += report.stabilityRestored;
        totalOtherStabilityChange += report.otherStabilityChange;
    }

    // Calculate the actual net monitored anomaly stability change.
    const int netAnomalyStability =
        totalStabilityRestored -
        totalStabilityLost +
        totalOtherStabilityChange;

    // Display anomaly monitoring totals.
    std::cout << "\n"
        << Helper::CYAN
        << "ANOMALY MONITORING\n"
        << Helper::RESET;

    std::cout << "Anomalies Monitored: "
        << dailyOperationsRecord.anomalyStability.size() << '\n';

    std::cout << "Decay: ";
    displayChange(-totalStabilityLost, true);

    std::cout << " | Restored: ";
    displayChange(totalStabilityRestored, true);

    std::cout << " | Events: ";
    displayChange(totalOtherStabilityChange, true);

    std::cout << " | Net: ";
    displayChange(netAnomalyStability, true);
    std::cout << '\n';

    // Calculate the net daily personnel condition change.
    const int netStaffCondition =
        dailyOperationsRecord.resourceChanges.staffConditionRestored
        - dailyOperationsRecord.resourceChanges.staffConditionLost;

    // Display daily personnel condition changes.
    std::cout << "\n"
        << Helper::CYAN
        << "PERSONNEL CONDITION\n"
        << Helper::RESET;

    std::cout << "Lost: ";
    displayChange(-dailyOperationsRecord.resourceChanges.staffConditionLost);

    std::cout << " | Restored: ";
    displayChange(dailyOperationsRecord.resourceChanges.staffConditionRestored);

    std::cout << " | Net: ";
    displayChange(netStaffCondition);

    std::cout << " points\n";

    // Calculate completed facility projects.
    int completedUpgrades = 0;
    int completedDepartments = 0;

    for (const DailyProjectProgress& progress : dailyOperationsRecord.upgradeProgress)
    {
        if (progress.completed)
        {
            completedUpgrades++;
        }
    }

    for (const DailyProjectProgress& progress : dailyOperationsRecord.departmentProgress)
    {
        if (progress.completed)
        {
            completedDepartments++;
        }
    }

    // Display compact project activity totals.
    std::cout << "\n"
        << Helper::CYAN
        << "OPERATIONAL ACTIVITY\n"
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
