#pragma once

// ============================================================
// DailyOperationsRecord.h
// Purpose: Defines structured records used to capture daily
//          facility activity and generate operational reports.
// ============================================================

// ======================== Includes ==========================

#include <string>
#include <vector>

// ================= Daily Project Progress ====================

// Records daily upgrade and department construction progress.
struct DailyProjectProgress
{
    std::string projectName;
    int totalDuration;
    int daysRemaining;
    bool completed;

    // Extended project activity information.
    int projectType = -1;
    int targetLevel = 0;
    int previousDaysRemaining = 0;

    std::vector<int> assignedStaffIDs;
    std::vector<int> releasedStaffIDs;
};

// ================= Anomaly Stability Records =================

// Records daily anomaly stability changes.
struct DailyAnomalyStability
{
    int anomalyId;
    std::string anomalyName;

    int previousStability;
    int stabilityLost;
    int currentStability;

    std::string currentStatus;

    // Extended stability monitoring information.
    std::string previousStatus;

    int baseDecay = 0;
    int technologyDecayReduction = 0;
    int departmentDecayReduction = 0;

    int stabilityAfterDecay = 0;
    int stabilityRestored = 0;
    int otherStabilityChange = 0;

    int facilityPenaltyApplied = 0;

    int finalStability = 0;
    std::string finalStatus;
};

// ================= Personnel Contribution Records ============

// Records individual daily personnel contributions.
struct DailyStaffContribution
{
    int staffId;
    std::string staffName;
    std::string specialization;
    int contributionAmount;

    // Extended personnel contribution information.
    int skillLevel = 0;
    int staffCondition = 0;

    std::string contributionType;

    int baseContribution = 0;
    int contributionBonus = 0;
    int actualContribution = 0;

    int targetId = -1;
    std::string targetName;

    int previousTargetValue = 0;
    int currentTargetValue = 0;

    std::string activityStatus;
};

// ================= Resource Change Records ===================

// Records aggregate daily resource and condition changes.
struct DailyResourceChanges
{
    int creditsReceived = 0;
    int powerConsumed = 0;
    int powerRestored = 0;
    int stabilityRestored = 0;
    int stabilityPenalties = 0;
    int anomalyStabilityRestored = 0;
    int staffConditionRestored = 0;
    int staffConditionLost = 0;
    int researchGenerated = 0;
};

// ================= Resource Balance Records ==================

// Records facility resource balances at a specific point in time.
struct DailyResourceBalance
{
    int credits = 0;
    int power = 0;
    int facilityStability = 0;
    int researchPoints = 0;
};

// Records an individual component of daily government funding.
struct DailyFundingComponent
{
    std::string sourceName;
    std::string sourceType;

    int sourceId = -1;

    int sourceValue = 0;

    int fundingAmount = 0;
};

// Stores the complete government funding calculation.
struct DailyFundingBreakdown
{
    std::vector<DailyFundingComponent> components;

    int totalFunding = 0;
};

// Records an individual resource transaction.
struct DailyResourceTransaction
{
    std::string source;
    std::string resourceName;

    int previousAmount = 0;
    int requestedChange = 0;
    int actualChange = 0;
    int currentAmount = 0;
};

// ================= Personnel Condition Records ===============

// Records individual personnel condition changes.
struct DailyStaffCondition
{
    int staffId = 0;
    std::string staffName;
    std::string specialization;
    std::string assignment;

    int previousCondition = 0;
    int fatigueLost = 0;
    int conditionRestored = 0;
    int otherConditionChange = 0;
    int currentCondition = 0;
};

// Records individual medical treatment activity.
struct DailyMedicalTreatment
{
    int medicalOfficerId = 0;
    std::string medicalOfficerName;

    int patientId = 0;
    std::string patientName;

    int baseTreatment = 0;
    int treatmentBonus = 0;
    int actualRestoration = 0;
};

// ================= Technology Development Records ============

// Records an individual Engineer's development contribution.
struct DailyEngineerContribution
{
    int staffId = 0;
    std::string staffName;

    int baseContribution = 0;
    int developmentBonus = 0;
    int actualContribution = 0;
};

// Records daily technology development activity.
struct DailyTechnologyProgress
{
    int techId = 0;
    std::string techName;

    int previousProgress = 0;
    int developmentRequired = 0;
    int currentProgress = 0;

    bool completed = false;

    std::vector<DailyEngineerContribution> contributions;
    std::vector<int> releasedStaffIDs;
};

// ================= Passive Benefit Records ===================

// Records an individual passive operational benefit.
struct DailyPassiveBenefit
{
    std::string sourceName;
    std::string sourceType;
    std::string benefitName;

    int potentialBenefit = 0;
    int actualBenefit = 0;
};

// ================= Field Operations Records ==================

// Records daily mission progression and completion activity.
struct DailyMissionActivity
{
    int missionId = 0;
    std::string missionName;
    std::string missionClassification;
    std::string missionOutcome;

    int totalDuration = 0;
    int previousDaysRemaining = 0;
    int currentDaysRemaining = 0;

    int creditsAwarded = 0;
    int researchAwarded = 0;

    bool completed = false;

    std::vector<int> assignedStaffIDs;
    std::vector<int> releasedStaffIDs;
};

// ================= Anomaly Acquisition Records ===============

// Records a successfully acquired anomaly.
struct DailyAnomalyAcquisition
{
    int anomalyId = 0;
    std::string anomalyName;

    std::string discoverySource;

    int sourceMissionId = 0;
    int initialStability = 0;

    std::string initialStatus;
};


// ================= Random Facility Event Records =============

// Records an individual anomaly affected by a random event.
struct DailyRandomEventAnomalyChange
{
    int anomalyId = 0;
    std::string anomalyName;

    int previousStability = 0;
    int requestedChange = 0;
    int actualChange = 0;
    int currentStability = 0;
};

// Records a random facility event and its actual consequences.
struct DailyRandomEvent
{
    int eventId = 0;

    std::string eventName;
    std::string eventDescription;

    bool beneficial = false;

    std::string consequences;

    std::vector<DailyRandomEventAnomalyChange> anomalyChanges;
};


// ================= Consolidated Daily Operations Record ======

// Stores a complete snapshot of daily facility operations.
struct DailyOperationsRecord
{
    // ================= Report Identification =================

    int operationalDay = 0;

    bool reportAvailable = false;
    bool reportFinalized = false;

    // ================= Resource Accounting ===================

    DailyResourceBalance openingResources;
    DailyResourceBalance closingResources;

    DailyResourceChanges resourceChanges;

    // Stores the government funding calculation for this day.
    DailyFundingBreakdown governmentFunding;

    std::vector<DailyResourceTransaction> resourceTransactions;

    // ================= Anomaly Monitoring ====================

    std::vector<DailyAnomalyStability> anomalyStability;

    // ================= Personnel Operations ==================

    std::vector<DailyStaffContribution> staffContributions;
    std::vector<DailyStaffCondition> staffCondition;
    std::vector<DailyMedicalTreatment> medicalTreatments;

    // ================= Facility Construction =================

    std::vector<DailyProjectProgress> upgradeProgress;
    std::vector<DailyProjectProgress> departmentProgress;

    // ================= Technology Development ================

    std::vector<DailyTechnologyProgress> technologyProgress;

    // ================= Passive Operational Benefits ==========

    std::vector<DailyPassiveBenefit> passiveBenefits;

    // ================= Field Operations ======================

    std::vector<DailyMissionActivity> missionActivity;

    // ================= Anomaly Acquisitions ==================

    std::vector<DailyAnomalyAcquisition> anomalyAcquisitions;

    // ================= Random Facility Events ================

    std::vector<std::string> randomEventMessages;

    std::vector<DailyRandomEvent> randomEvents;

    // ================= Closing Operational Totals ============

    int registeredAnomalies = 0;
    int registeredPersonnel = 0;

    int activeUpgradeProjects = 0;
    int activeDepartmentProjects = 0;
    int activeTechnologyProjects = 0;
    int activeMissions = 0;

    int unlockedTechnologies = 0;

    // ================= Continuity Record =====================

    bool saveAttempted = false;
    bool saveSuccessful = false;
};