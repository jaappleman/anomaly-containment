
#pragma once

// ============================================================
// Facility.h
// Purpose: Defines the Facility class, which manages facility
//          resources, anomalies, personnel, upgrades,
//          departments, mission staff assignments, and
//          daily operations.
// ============================================================

// ======================== Includes ==========================

#include "Anomaly.h"
#include "Staff.h"
#include "FacilityUpgrade.h"
#include "FacilityDepartmentProject.h"

#include <memory>
#include <string>
#include <vector>

// Forward declaration of the MissionSpecialist class.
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

// ================= Daily Anomaly Stability =================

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

// ================= Upgrade Start Result ====================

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

// ================= Department Start Result ================

// Identify the result of attempting to start department construction.
enum class DepartmentStartResult
{
    Success,
    InvalidDepartment,
    AlreadyBuilt,
    ProjectAlreadyActive,
    PrerequisitesNotMet,
    InsufficientCredits,
    InsufficientStaff
};

// ================= Daily Resource Changes ==================

struct DailyResourceChanges
{
    int creditsReceived = 0;
    int powerConsumed = 0;
    int powerRestored = 0;
    int stabilityRestored = 0;
    int stabilityPenalties = 0;
    int anomalyStabilityRestored = 0;
    int staffConditionRestored = 0;
    int researchGenerated = 0;
};

// ================= Saved Upgrade Project ====================

// Stores the persistent state of an active upgrade project.
struct SavedUpgradeProject
{
    int upgradeType;
    int targetLevel;
    int daysRemaining;
    std::vector<int> assignedStaffIds;
};

// Stores persistent department construction information.
struct SavedDepartmentProject
{
    int departmentType;
    int daysRemaining;
    std::vector<int> assignedStaffIds;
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

    // ================= Daily Operations Report =================

    // Stores department construction progress recorded during the current day.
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

    // ================= Mission Staff Management =================

    std::vector<MissionAssignment> missionAssignments;
    std::vector<int> staffAssignedToMission;

    // ================= Staff Roster Pagination =================

    // Maximum number of staff members displayed per page.
    static constexpr int STAFF_PER_PAGE = 5;

    // Generate formatted roster information for a range of staff.
    std::string generateStaffRosterRange(
        int startIndex,
        int endIndex
    ) const;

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

    // Return a read-only view of the staff roster.
    std::vector<const Staff*> getStaffRoster() const;

    // ================= Project Management ===================

    bool assignStaffToUpgrade(int staff_id);
    bool unassignStaffFromUpgrade(int staff_id);
    bool isStaffAssignedToUpgrade(int staff_id) const;

    int getUpgradeLevel(int upgrade_type) const;
    int getUpgradeCost(int upgrade_type) const;
    int getUpgradeRequiredStaff(int upgrade_type) const;
    int getUpgradeDuration(int upgrade_type) const;

    // Return a read-only view of active facility projects.
    std::vector<const FacilityProject*> getActiveProjects() const;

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

    // Attempt department construction and return a Boolean result.
    bool startDepartmentConstruction(int department_type);

    // Attempt department construction and return a detailed result.
    DepartmentStartResult startDepartmentConstructionDetailed(
        int department_type
    );

    void processDepartmentConstruction();
    void completeDepartmentConstruction(int department_type);

    void displayFacilityDepartments() const;
    bool areDepartmentPrerequisitesMet(int department_type) const;

    // Return a read-only view of active department projects.
    std::vector<const FacilityDepartmentProject*>
        getActiveDepartmentProjects() const;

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

    // ================= Anomaly Management ====================

    Anomaly* findAnomalyById(int anomaly_id);
    bool performAnomalyMaintenance(int anomaly_id, int repair_amount);
    bool addAnomaly(const Anomaly& new_anomaly);

    // Retrieve the registered anomalies.
    const std::vector<Anomaly>& getAnomalies() const;

    // Apply daily stability decay to all anomalies.
    void processAnomalyStabilityDecay();

    // Apply daily stability decay based on anomaly status.
    void applyDailyStabilityDecay();

    void monitorAnomalyStability();

    // ================= Resource Management ===================

    void adjustPower(int change_amount);
    void adjustCredits(int change_amount);
    void adjustFacilityStability(int change_amount);

    void addResearchPoints(int research_amount);
    bool spendResearchPoints(int research_cost);

    // ======================= Getters =========================

    int getPower() const;
    int getCredits() const;
    int getFacilityStability() const;
    int getCurrentDay() const;
    int getResearchPoints() const;

    // ================== Display Functions ====================

    void displayStatus() const;
    // Display a page of registered anomalies.
    void displayAnomalies(short startRow = 14, int page = 0) const;

    // Retrieve the total number of anomaly registry pages.
    int getAnomalyPageCount() const;
    void displayFacilityUpgrades() const;

    // ================= Staff Roster Presentation ================

    // Return the total number of staff roster pages.
    int getStaffRosterPageCount() const;
    
    // Generate formatted information and assignment status for all staff.
    std::string generateStaffRoster() const;
    std::string generateStaffRoster(int page) const;

    // Display the staff roster in the facility interface.
    void displayStaffRoster() const;
    void displayStaffRoster(int page) const;

    // Render formatted staff roster information in the right panel.
    void renderStaffRoster(const std::string& roster) const;

    // ================= Daily Operations ======================

    void advanceDay();
    void consumeDailyPower();
    void processStaffContributions();
    int calculateGovernmentFunding() const;

    // ================= State Restoration ========================

    // Restore validated facility resources from saved game data.
    bool restoreResources(
        int saved_day,
        int saved_power,
        int saved_credits,
        int saved_stability,
        int saved_research
    );

    // Replace the current anomaly registry with validated saved data.
    bool restoreAnomalies(
        const std::vector<Anomaly>& saved_anomalies
    );

    // Replace the personnel roster with validated saved staff.
    bool restoreStaffRoster(
        std::vector<std::unique_ptr<Staff>> saved_staff
    );

    // Restore completed upgrade levels and active construction.
    bool restoreFacilityUpgrades(
        const std::vector<int>& saved_levels,
        const std::vector<SavedUpgradeProject>& saved_projects
    );

    // Restore completed departments and active construction.
    bool restoreFacilityDepartments(
        const std::vector<bool>& saved_departments,
        const std::vector<SavedDepartmentProject>& saved_projects
    );

    // Restore mission personnel assignments.
    bool restoreMissionAssignments(
        const std::vector<MissionAssignment>& saved_assignments
    );

    // ================= Daily Operations Reporting ===============

    // Retrieve daily department construction progress.
    const std::vector<DailyProjectProgress>&
        getDailyDepartmentProgress() const;

    // Retrieve daily facility upgrade progress.
    const std::vector<DailyProjectProgress>&
        getDailyUpgradeProgress() const;

    // Retrieve daily staff contributions.
    const std::vector<DailyStaffContribution>&
        getDailyStaffContributions() const;

    // Retrieve daily anomaly stability changes.
    const std::vector<DailyAnomalyStability>&
        getDailyAnomalyStability() const;

    // Display the daily facility operations report.
    void displayDailyOperationsReport() const;

    // Display a concise summary of the current day's operations.
    void displayDailyOperationsSummary() const;
};
