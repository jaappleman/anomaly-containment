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
#include "DailyOperationsRecord.h"
#include "Tech.h"

#include <memory>
#include <string>
#include <vector>

// Forward declaration of the MissionSpecialist class.
class MissionSpecialist;

// Forward declaration of the TechDatabase class.
class TechDatabase;

// ================= Personnel Assignment Records =================

struct MissionAssignment
{
    int missionID;
    std::vector<int> assignedStaffIDs;
};

struct TechAssignment
{
    int techID;
    std::vector<int> assignedStaffIDs;
};

// ================= Project Result Enumerations =================

// Identify the result of attempting to start a facility upgrade.
enum class UpgradeStartResult
{
    Success,
    InvalidUpgrade,
    MaximumLevelReached,
    ProjectAlreadyActive,
    InsufficientCredits,
    InsufficientStaff,
    AssignmentFailed,
    PrerequisitesNotMet
};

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

// Identify the result of attempting to start technology development.
enum class TechStartResult
{
    Success,
    InvalidTechnology,
    AlreadyUnlocked,
    DevelopmentAlreadyActive,
    PrerequisitesNotMet,
    InsufficientResearch,
    InsufficientEngineers,
    InvalidEngineer,
    AssignmentFailed
};

// ================= Persistent State Records =================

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

// Stores persistent technology development information.
struct SavedTechnologyState
{
    int techID;
    int developmentProgress;
    bool isUnderDevelopment;
    bool isUnlocked;
    std::vector<int> assignedStaffIds;
};

// ===================== Class Declaration ====================

class Facility
{
private:

    // ================= Facility Resources =================

    int power;
    int credits;
    int facilityStability;
    int researchPoints;
    int currentDay;

    // ================= Personnel Registry =================

    std::vector<std::unique_ptr<Staff>> staffRoster;

    // ================= Anomaly Registry =================

    std::vector<Anomaly> anomalies;

    // ================= Technology Registry =================

    // Stores campaign-specific technology development states.
    std::vector<Tech> technologies;

    // Stores active technology development assignments.
    std::vector<TechAssignment> techAssignments;

    // ================= Facility Upgrades =================

    std::vector<int> staffAssignedToUpgrade;
    std::vector<int> facilityUpgradeLevels;
    std::vector<std::unique_ptr<FacilityProject>> activeProjects;

    // ================= Daily Operations Records =================

    // Stores the consolidated daily operational snapshot.
    DailyOperationsRecord dailyOperationsRecord;

    // Tracks whether daily resource transaction recording is active.
    bool dailyResourceRecordingActive = false;

    // Initializes the operational record for a new facility day.
    void initializeDailyOperationsRecord();

    // Record an individual resource transaction during daily operations.
    void recordResourceTransaction(
        const std::string& source,
        const std::string& resource_name,
        int previous_amount,
        int requested_change,
        int current_amount
    );

    // ================= Facility Departments =================

    std::vector<bool> facilityDepartmentsBuilt;
    std::vector<std::unique_ptr<FacilityDepartmentProject>> activeDepartmentProjects;
    std::vector<int> staffAssignedToDepartment;

    // ================= Mission Assignments =================

    std::vector<MissionAssignment> missionAssignments;
    std::vector<int> staffAssignedToMission;

    // ================= Internal Processing Functions =================

    void processStaffFatigue();

    void processDepartmentBenefits();
    void processAdvancedUpgradeBenefits();

    // ================= Presentation Helpers =================

    // Maximum number of staff members displayed per page.
    static constexpr int STAFF_PER_PAGE = 5;

    // Generate formatted roster information for a range of staff.
    std::string generateStaffRosterRange(
        int startIndex,
        int endIndex
    ) const;

public:

    // ================= Constructor =================

    Facility();

    // ================= Resource Management =================

    // Adjust facility power and optionally identify the transaction source.
    void adjustPower(
        int change_amount,
        const std::string& source = "Unspecified"
    );

    // Adjust facility credits and optionally identify the transaction source.
    void adjustCredits(
        int change_amount,
        const std::string& source = "Unspecified"
    );

    // Adjust facility stability and optionally identify the transaction source.
    void adjustFacilityStability(
        int change_amount,
        const std::string& source = "Unspecified"
    );

    // Add research points and optionally identify the transaction source.
    void addResearchPoints(
        int research_amount,
        const std::string& source = "Unspecified"
    );

    // Spend research points and optionally identify the transaction source.
    bool spendResearchPoints(
        int research_cost,
        const std::string& source = "Unspecified"
    );

    int getPower() const;
    int getCredits() const;
    int getFacilityStability() const;
    int getCurrentDay() const;
    int getResearchPoints() const;

    // ================= Personnel Management =================

    bool hireStaff(std::unique_ptr<Staff> new_staff);
    bool dismissStaff(int staff_id);
    int getStaffCount() const;
    bool isStaffAvailable(int staff_id) const;
    bool canAssignStaff(int staff_id) const;
    Staff* findStaffById(int staff_id) const;
    MissionSpecialist* findMissionSpecialistById(int staff_id) const;

    // Return a read-only view of the staff roster.
    std::vector<const Staff*> getStaffRoster() const;

    int applyStaffConditionPenalty(int staff_id, int penalty);

    // ================= Anomaly Management =================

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

    // ================= Facility Upgrade Management =================

    bool assignStaffToUpgrade(int staff_id);
    bool unassignStaffFromUpgrade(int staff_id);
    bool isStaffAssignedToUpgrade(int staff_id) const;

    int getUpgradeLevel(int upgrade_type) const;
    int getUpgradeCost(int upgrade_type) const;
    int getUpgradeRequiredStaff(int upgrade_type) const;
    int getUpgradeDuration(int upgrade_type) const;

    // Return a read-only view of active facility projects.
    std::vector<const FacilityProject*> getActiveProjects() const;

    UpgradeStartResult startFacilityUpgrade(int upgrade_type);
    // Validate upgrade eligibility without modifying facility state.
    UpgradeStartResult validateFacilityUpgrade(
        int upgrade_type
    ) const;

    // Start a facility upgrade using manually selected personnel.
    UpgradeStartResult startFacilityUpgrade(
        int upgrade_type,
        const std::vector<int>& selected_staff_ids
    );
    void processFacilityUpgrades();
    void completeFacilityUpgrade(int upgrade_type);

    // ================= Facility Department Management =================

    bool isDepartmentBuilt(int department_type) const;
    bool isStaffAssignedToDepartment(int staff_id) const;

    bool assignStaffToDepartment(int staff_id);
    bool unassignStaffFromDepartment(int staff_id);

    // Retrieve the name of a department.
    std::string getDepartmentName(int department_type) const;
    int getDepartmentCost(int department_type) const;
    int getDepartmentRequiredStaff(int department_type) const;
    int getDepartmentDuration(int department_type) const;

    // Attempt department construction and return a Boolean result.
    bool startDepartmentConstruction(int department_type);

    // Start department construction using manually selected personnel.
    DepartmentStartResult startDepartmentConstructionDetailed(
        int department_type,
        const std::vector<int>& selected_staff_ids
    );

    // Attempt department construction and return a detailed result.
    DepartmentStartResult startDepartmentConstructionDetailed(
        int department_type
    );

    // Validate construction eligibility without modifying facility state.
    DepartmentStartResult validateDepartmentConstruction(
        int department_type
    ) const;

    void processDepartmentConstruction();
    void completeDepartmentConstruction(int department_type);

    void displayFacilityDepartments() const;
    bool areDepartmentPrerequisitesMet(int department_type) const;

    // Return a read-only view of active department projects.
    std::vector<const FacilityDepartmentProject*>
        getActiveDepartmentProjects() const;

    // ================= Technology Management =================

    // Initialize the facility's technology registry.
    void initializeTechnologies(const TechDatabase& database);

    // Retrieve the facility's technology registry.
    const std::vector<Tech>& getTechnologies() const;

    // Retrieve a registered technology by ID.
    Tech* findTechById(int tech_id);

    // Retrieve a registered technology without modifying it.
    const Tech* findTechById(int tech_id) const;

    // Determine whether a technology has been unlocked.
    bool isTechUnlocked(int tech_id) const;

    // Attempt to initiate technology development.
    TechStartResult startTechDevelopment(
        int tech_id,
        const std::vector<int>& assigned_staff_ids
    );

    // Determine whether a staff member is assigned to technology development.
    bool isStaffAssignedToTech(int staff_id) const;

    // Retrieve the personnel assigned to a specific technology.
    std::vector<int> getTechAssignedStaffIDs(int tech_id) const;

    // Process active technology development projects.
    void processTechDevelopment();

    // Calculate the combined benefit of unlocked technologies
    // belonging to the specified effect type.
    int getTechEffectBonus(TechEffect effect_type) const;

    // Apply daily resource benefits from unlocked technologies.
    void processTechBenefits();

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

    // ================= Daily Operations =================

    void advanceDay();
    void consumeDailyPower();
    void processStaffContributions();
    // Calculate individual government funding components.
    DailyFundingBreakdown calculateGovernmentFundingBreakdown() const;
    int calculateGovernmentFunding() const;
    // Retrieve the consolidated daily operational snapshot.
    const DailyOperationsRecord& getDailyOperationsRecord() const;

    // Record a random event and its individual anomaly consequences.
    void recordDailyRandomEvent(const DailyRandomEvent& event);

    // Capture resource balances and totals after daily processing.
    void captureDailyOperationsClosingState();

    // Record the automatic save result and finalize the daily report.
    void finalizeDailyOperationsRecord(bool save_successful);

    // ================= Facility Presentation =================

    void displayStatus() const;
    // Display a page of registered anomalies.
    void displayAnomalies(short startRow = 14, int page = 0) const;

    // Retrieve the total number of anomaly registry pages.
    int getAnomalyPageCount() const;
    void displayFacilityUpgrades() const;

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

    // ================= Daily Operations Reporting =================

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

    // ================= State Restoration =================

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

    // Restore technology development states and Engineer assignments.
    bool restoreTechnologies(
        const std::vector<SavedTechnologyState>& saved_technologies
    );
};
