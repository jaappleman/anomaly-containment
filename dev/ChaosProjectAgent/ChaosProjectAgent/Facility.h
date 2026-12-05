
#pragma once

// ============================================================
// Facility.h
// Purpose: Defines the Facility class, which manages facility
//          resources, anomalies, staff, upgrades, and daily
//          operations.
// ============================================================

// ======================== Includes ==========================

#include <vector>
#include <memory>
#include <string>
#include "Anomaly.h"
#include "Staff.h"
#include "FacilityUpgrade.h"
#include "FacilityDepartmentProject.h"
#include "AnomalyResearch.h"

class MissionSpecialist;

// ================= Mission Assignment ======================

struct MissionAssignment
{
    int missionID;
    std::vector<int> assignedStaffIDs;
};

// ================= Daily Project Progress ==================

struct DailyProjectProgress
{
    std::string projectName;
    int totalDuration;
    int daysRemaining;
    bool completed;
};

// Records daily anomaly stability changes.
struct DailyAnomalyStability
{
    int anomalyId;
    std::string anomalyName;

    int previousStability;
    int stabilityLost;
    int currentStability;

    std::string currentStatus;
};

// ================= Daily Staff Contributions ===============

struct DailyStaffContribution
{
    int staffId;
    std::string staffName;
    std::string specialization;
    int contributionAmount;
};

// Identify the result of attempting to start a facility upgrade.
enum class UpgradeStartResult
{
    Success,
    InvalidUpgrade,
    MaximumLevelReached,
    ProjectAlreadyActive,
    InsufficientCredits,
    InsufficientStaff,
    AssignmentFailed
};

// ================= Daily Resource Changes ==================

struct DailyResourceChanges
{
    int creditsReceived = 0;

    int powerConsumed = 0;
    int powerRestored = 0;

    int stabilityRestored = 0;
    int stabilityPenalties = 0;

    int researchGenerated = 0;
};

// ===================== Class Declaration ====================

class Facility
{
private:
    // ================= Facility Resources ====================

    int power;
    int credits;
    int facilityStability;
    int researchPoints;
    int currentDay;

    // ================= Facility Personnel ===================

    std::vector<std::unique_ptr<Staff>> staffRoster;

    // ================= Anomaly Registry ======================

    std::vector<Anomaly> anomalies;

    // ================= Project Management ====================

    std::vector<int> staffAssignedToUpgrade;
    std::vector<int> facilityUpgradeLevels;
    std::vector<std::unique_ptr<FacilityProject>> activeProjects;
    std::vector<std::string> registeredResearchIDs;

    // ================= Daily Operations Report =================

    std::vector<DailyProjectProgress> dailyDepartmentProgress;
    // Stores facility upgrade progress recorded during the current day.
    std::vector<DailyProjectProgress> dailyUpgradeProgress;
    // Stores individual staff contributions recorded during the current day.
    std::vector<DailyStaffContribution> dailyStaffContributions;
    // Stores daily anomaly stability changes.
    std::vector<DailyAnomalyStability> dailyAnomalyStability;
    // Stores resource changes recorded during the current day.
    DailyResourceChanges dailyResourceChanges;

    // ================= Facility Departments ====================

    std::vector<bool> facilityDepartmentsBuilt;
    std::vector<std::unique_ptr<FacilityDepartmentProject>> activeDepartmentProjects;
    std::vector<int> staffAssignedToDepartment;
    std::vector<MissionAssignment> missionAssignments;
    std::vector<int> staffAssignedToMission;
    
    

public:
    

    // ===================== Constructor ======================

    Facility();

    // =================== Staff Management ===================

    bool hireStaff(std::unique_ptr<Staff> new_staff);
    bool dismissStaff(int staff_id);
    int getStaffCount() const;
    bool isStaffAvailable(int staff_id) const;
    Staff* findStaffById(int staff_id) const;
    MissionSpecialist* findMissionSpecialistById(int staff_id) const;

    // ================= Project Management ===================

    bool assignStaffToUpgrade(int staff_id);
    bool unassignStaffFromUpgrade(int staff_id);
    bool isStaffAssignedToUpgrade(int staff_id) const;

    int getUpgradeLevel(int upgrade_type) const;
    int getUpgradeCost(int upgrade_type) const;
    int getUpgradeRequiredStaff(int upgrade_type) const;
    int getUpgradeDuration(int upgrade_type) const;

    // ================== Facility Upgrade ====================

    UpgradeStartResult startFacilityUpgrade(int upgrade_type);
    void processFacilityUpgrades();
    void completeFacilityUpgrade(int upgrade_type);

    // ================= Facility Departments ====================

    bool isDepartmentBuilt(int department_type) const;
    bool isStaffAssignedToDepartment(int staff_id) const;

    bool assignStaffToDepartment(int staff_id);
    bool unassignStaffFromDepartment(int staff_id);

    int getDepartmentCost(int department_type) const;
    int getDepartmentRequiredStaff(int department_type) const;
    int getDepartmentDuration(int department_type) const;

    bool startDepartmentConstruction(int department_type);
    void processDepartmentConstruction();
    void completeDepartmentConstruction(int department_type);

    void displayFacilityDepartments() const;
    bool areDepartmentPrerequisitesMet(int department_type) const;

    const std::vector<DailyProjectProgress>&
        getDailyDepartmentProgress() const;
    const std::vector<DailyProjectProgress>&
        getDailyUpgradeProgress() const;
    // Return a read-only view of active department projects.
    std::vector<const FacilityDepartmentProject*>
        getActiveDepartmentProjects() const;
    const std::vector<DailyStaffContribution>&
        getDailyStaffContributions() const;
    // Retrieve daily anomaly stability changes.
    const std::vector<DailyAnomalyStability>&
        getDailyAnomalyStability() const;

    // ================= Mission Staff Management =================

    bool assignStaffToMission(int staff_id);
    bool unassignStaffFromMission(int staff_id);
    bool isStaffAssignedToMission(int staff_id) const;
    MissionAssignment* findMissionAssignment(int mission_id);
    bool registerMissionAssignment(int mission_id);
    bool unregisterMissionAssignment(int mission_id);
    bool hasMissionAssignment(int mission_id) const;
    bool assignStaffToMission(int mission_id, int staff_id);
    bool unassignStaffFromMission(int mission_id, int staff_id);
    int getMissionAssignedStaffCount(int mission_id) const;
    std::vector<int> getMissionAssignedStaffIDs(int mission_id) const;
    
    // ================== Anomaly Research ====================

    bool startAnomalyResearch(const AnomalyResearch& research_project);
    void processAnomalyResearch();
    void completeAnomalyResearch(const std::string& research_id);
    bool researchIdExists(const std::string& research_id) const;
    const AnomalyResearch* findResearchById(
        const std::string& research_id) const;
    const std::vector<std::string>& getRegisteredResearchIDs() const;

    // ================== Display Functions ====================

    void displayStatus() const;
    void displayAnomalies(short startRow = 0) const;
    void displayFacilityUpgrades() const;
    void displayAnomalyResearch() const;
    // Display the daily facility operations report.
    void displayDailyOperationsReport() const;

    // ================= Staff Roster Presentation ================

    // Generate formatted information and assignment status for all staff.
    std::string generateStaffRoster() const;

    // Display the staff roster in the facility interface.
    void displayStaffRoster() const;

    // ================= Resource Management ===================

    void adjustPower(int change_amount);
    void adjustCredits(int change_amount);
    void adjustFacilityStability(int change_amount);
    // Apply daily stability decay to all anomalies.
    void processAnomalyStabilityDecay();
    void addResearchPoints(int research_amount);
    bool spendResearchPoints(int research_cost);

    // ======================= Getters =========================

    int getPower() const;
    int getCredits() const;
    int getFacilityStability() const;
    int getCurrentDay() const;
    int getResearchPoints() const;

    // =================== User Interface ======================

    std::vector<const Staff*> getStaffRoster() const;
    const std::vector<Anomaly>& getAnomalies() const;
    std::vector<const FacilityProject*> getActiveProjects() const;

    // ================= Anomaly Management ====================

    Anomaly* findAnomalyById(int anomaly_id);
    bool performAnomalyMaintenance(int anomaly_id, int repair_amount);
    bool addAnomaly(const Anomaly& new_anomaly);

    // ================= Daily Operations ======================

    void advanceDay();
    void consumeDailyPower();
    // Apply daily stability decay based on anomaly status.
    void applyDailyStabilityDecay();
    void monitorAnomalyStability();
    void processStaffContributions();
    int calculateGovernmentFunding() const;
    // Display a concise summary of the current day's operations.
    void displayDailyOperationsSummary() const;
};
