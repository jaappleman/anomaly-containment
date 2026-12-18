#include "ContainmentSpecialist.h"
#include "Facility.h"
#include "Helper.h"
#include "MedicalOfficer.h"
#include "MissionSpecialist.h"
#include "Researcher.h"
#include "SecurityOfficer.h"
#include "Staff.h"
#include "Technician.h"
#include <algorithm>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <streambuf>
#include <utility>
#include <vector>
#include <Windows.h>

// ============================================================
// FacilityStaff.cpp
// Purpose: Implements staff recruitment, dismissal, assignment,
//          roster management, and daily staff contributions.
// ============================================================

// =================== Staff Recruitment ======================

// Hire a staff member if the Facility meets all requirements.
bool Facility::hireStaff(std::unique_ptr<Staff> new_staff)
{
    // Prevent hiring a null staff pointer.
    if (new_staff == nullptr)
    {
        return false;
    }

    // Prevent duplicate staff IDs.
    if (findStaffById(new_staff->getStaffId()) != nullptr)
    {
        return false;
    }

    // Check whether the Facility can afford the hiring cost.
    if (credits < new_staff->getHiringCost())
    {
        return false;
    }

    // Deduct the hiring cost.
    adjustCredits(-new_staff->getHiringCost());

    // Transfer ownership to the Facility roster.
    staffRoster.push_back(std::move(new_staff));

    return true;
}

// Dismiss an available staff member from the roster.
bool Facility::dismissStaff(int staff_id)
{
    // Search for the staff member.
    for (auto it = staffRoster.begin(); it != staffRoster.end(); ++it)
    {
        if ((*it)->getStaffId() == staff_id)
        {
            // Prevent dismissal while assigned to an active project or mission.
            if (!isStaffAvailable(staff_id))
            {
                return false;
            }

            // Remove the staff member from the roster.
            staffRoster.erase(it);

            return true;
        }
    }

    // No matching staff member was found.
    return false;
}

// Return the number of employees currently in the roster.
int Facility::getStaffCount() const
{
    return static_cast<int>(staffRoster.size());
}

// ================= Staff Availability =======================


// Check whether a staff member exists and is available.
bool Facility::isStaffAvailable(int staff_id) const
{
    // Verify that the employee exists in the Facility roster.
    if (findStaffById(staff_id) == nullptr)
    {
        return false;
    }

    // Check whether the employee is assigned to an upgrade.
    for (int assigned_id : staffAssignedToUpgrade)
    {
        if (assigned_id == staff_id)
        {
            return false;
        }
    }

    // Check whether the employee is assigned to department construction.
    if (isStaffAssignedToDepartment(staff_id))
    {
        return false;
    }

    // Check whether the employee is assigned to a mission.
    if (isStaffAssignedToMission(staff_id))
    {
        return false;
    }

    // Check whether the employee is assigned to technology development.
    if (isStaffAssignedToTech(staff_id))
    {
        return false;
    }

    return true;
}

// Determine whether personnel are eligible for a new assignment.
bool Facility::canAssignStaff(int staff_id) const
{
    // Verify that the staff member exists and is unassigned.
    if (!isStaffAvailable(staff_id))
    {
        return false;
    }

    // Retrieve the staff member.
    const Staff* staff = findStaffById(staff_id);

    // Verify that their condition permits a new assignment.
    return staff != nullptr &&
        staff->isFitForAssignment();
}

// Find a staff member by ID.
Staff* Facility::findStaffById(int staff_id) const
{
    for (const auto& staff : staffRoster)
    {
        if (staff->getStaffId() == staff_id)
        {
            return staff.get();
        }
    }

    return nullptr;
}

MissionSpecialist* Facility::findMissionSpecialistById(int staff_id) const
{
    Staff* staff = findStaffById(staff_id);

    return dynamic_cast<MissionSpecialist*>(staff);
}

// ================= Staff Assignments ========================

// Assign an available staff member to an upgrade.
bool Facility::assignStaffToUpgrade(int staff_id)
{
    if (!isStaffAvailable(staff_id))
    {
        return false;
    }

    staffAssignedToUpgrade.push_back(staff_id);

    return true;
}

// Release a staff member from an upgrade assignment.
bool Facility::unassignStaffFromUpgrade(int staff_id)
{
    for (auto it = staffAssignedToUpgrade.begin();
        it != staffAssignedToUpgrade.end(); ++it)
    {
        if (*it == staff_id)
        {
            staffAssignedToUpgrade.erase(it);

            return true;
        }
    }

    return false;
}

// Check whether a staff member is assigned to an upgrade.
bool Facility::isStaffAssignedToUpgrade(int staff_id) const
{
    if (findStaffById(staff_id) == nullptr)
    {
        return false;
    }

    for (int assigned_id : staffAssignedToUpgrade)
    {
        if (assigned_id == staff_id)
        {
            return true;
        }
    }

    return false;
}

// Assign an available staff member to a mission.
bool Facility::assignStaffToMission(int staff_id)
{
    // Verify that the employee exists and is available.
    if (!isStaffAvailable(staff_id))
    {
        return false;
    }

    // Register the employee's mission assignment.
    staffAssignedToMission.push_back(staff_id);

    return true;
}

// Release a staff member from a mission.
bool Facility::unassignStaffFromMission(int staff_id)
{
    for (auto it = staffAssignedToMission.begin();
        it != staffAssignedToMission.end(); ++it)
    {
        if (*it == staff_id)
        {
            staffAssignedToMission.erase(it);
            return true;
        }
    }

    return false;
}

// Check whether a staff member is assigned to a mission.
bool Facility::isStaffAssignedToMission(int staff_id) const
{
    for (int assigned_staff_id : staffAssignedToMission)
    {
        if (assigned_staff_id == staff_id)
        {
            return true;
        }
    }

    return false;
}

// Find a mission assignment by mission ID.
MissionAssignment* Facility::findMissionAssignment(int mission_id)
{
    for (MissionAssignment& assignment : missionAssignments)
    {
        if (assignment.missionID == mission_id)
        {
            return &assignment;
        }
    }

    return nullptr;
}

// Register a new mission assignment.
bool Facility::registerMissionAssignment(int mission_id)
{
    // Prevent duplicate mission assignment records.
    if (findMissionAssignment(mission_id) != nullptr)
    {
        return false;
    }

    MissionAssignment assignment;
    assignment.missionID = mission_id;

    missionAssignments.push_back(assignment);

    return true;
}

// Remove a mission assignment and release all assigned staff.
bool Facility::unregisterMissionAssignment(int mission_id)
{
    // Find the mission assignment record.
    MissionAssignment* assignment =
        findMissionAssignment(mission_id);

    if (assignment == nullptr)
    {
        return false;
    }

    // Copy the assigned staff IDs before modifying the assignment.
    const std::vector<int> assignedStaffIDs =
        assignment->assignedStaffIDs;

    // ================= Pre-Release Validation =================

    // Verify personnel assignment consistency before releasing
    // any employees.
    for (int staff_id : assignedStaffIDs)
    {
        // Verify that the employee appears exactly once
        // within this mission's assignment record.
        if (std::count(
            assignedStaffIDs.begin(),
            assignedStaffIDs.end(),
            staff_id) != 1)
        {
            return false;
        }

        // Verify that the employee appears exactly once
        // within the global mission assignment registry.
        if (std::count(
            staffAssignedToMission.begin(),
            staffAssignedToMission.end(),
            staff_id) != 1)
        {
            return false;
        }

        // Verify that the employee is not recorded under
        // another mission assignment.
        for (const MissionAssignment& otherAssignment :
            missionAssignments)
        {
            if (otherAssignment.missionID == mission_id)
            {
                continue;
            }

            if (std::find(
                otherAssignment.assignedStaffIDs.begin(),
                otherAssignment.assignedStaffIDs.end(),
                staff_id) !=
                otherAssignment.assignedStaffIDs.end())
            {
                return false;
            }
        }
    }

    // ================= Personnel Release ======================

    // Release every employee assigned to this mission.
    for (int staff_id : assignedStaffIDs)
    {
        if (!unassignStaffFromMission(mission_id, staff_id))
        {
            return false;
        }
    }

    // Verify that no assigned personnel remain.
    if (!assignment->assignedStaffIDs.empty())
    {
        return false;
    }

    // ================= Assignment Removal =====================

    // Remove the completed mission assignment record.
    for (auto it = missionAssignments.begin();
        it != missionAssignments.end(); ++it)
    {
        if (it->missionID == mission_id)
        {
            missionAssignments.erase(it);

            return true;
        }
    }

    return false;
}

// Check whether a mission assignment record exists.
bool Facility::hasMissionAssignment(int mission_id) const
{
    for (const MissionAssignment& assignment : missionAssignments)
    {
        if (assignment.missionID == mission_id)
        {
            return true;
        }
    }

    return false;
}

// Assign a staff member to a specific mission.
bool Facility::assignStaffToMission(int mission_id, int staff_id)
{
    // Find the mission assignment record.
    MissionAssignment* assignment = findMissionAssignment(mission_id);

    if (assignment == nullptr)
    {
        return false;
    }

    // Verify that the employee is eligible for a new assignment.
    if (!canAssignStaff(staff_id))
    {
        return false;
    }

    // Register the employee in the mission personnel registry.
    if (!assignStaffToMission(staff_id))
    {
        return false;
    }

    // Record the employee under the selected mission.
    assignment->assignedStaffIDs.push_back(staff_id);

    return true;
}

// Release a staff member from a specific mission.
bool Facility::unassignStaffFromMission(int mission_id, int staff_id)
{
    // Find the mission assignment record.
    MissionAssignment* assignment = findMissionAssignment(mission_id);

    if (assignment == nullptr)
    {
        return false;
    }

    // Find the employee in the mission's staff list.
    for (auto it = assignment->assignedStaffIDs.begin();
        it != assignment->assignedStaffIDs.end(); ++it)
    {
        if (*it == staff_id)
        {
            // Remove the employee from the global assignment registry.
            if (!unassignStaffFromMission(staff_id))
            {
                return false;
            }

            // Remove the employee from this mission.
            assignment->assignedStaffIDs.erase(it);

            return true;
        }
    }

    return false;
}

// Get the number of staff assigned to a mission.
int Facility::getMissionAssignedStaffCount(int mission_id) const
{
    for (const MissionAssignment& assignment : missionAssignments)
    {
        if (assignment.missionID == mission_id)
        {
            return static_cast<int>(assignment.assignedStaffIDs.size());
        }
    }

    return 0;
}

// Get the staff IDs assigned to a mission.
std::vector<int> Facility::getMissionAssignedStaffIDs(int mission_id) const
{
    for (const MissionAssignment& assignment : missionAssignments)
    {
        if (assignment.missionID == mission_id)
        {
            return assignment.assignedStaffIDs;
        }
    }

    return {};
}

// ================= Mission Assignment Restoration ============

bool Facility::restoreMissionAssignments(
    const std::vector<MissionAssignment>& saved_assignments
)
{
    // Temporarily store validated mission assignments.
    std::vector<MissionAssignment> restoredAssignments;
    std::vector<int> restoredStaffIDs;
    std::vector<int> restoredMissionIDs;

    // Field Operations requires a completed Operations Center.
    if (!saved_assignments.empty() && !isDepartmentBuilt(0))
    {
        return false;
    }

    // Validate each saved mission assignment.
    for (const MissionAssignment& saved : saved_assignments)
    {
        // Reject invalid mission IDs.
        if (saved.missionID <= 0)
        {
            return false;
        }

        // Reject duplicate mission assignment records.
        if (std::find(
            restoredMissionIDs.begin(),
            restoredMissionIDs.end(),
            saved.missionID) != restoredMissionIDs.end())
        {
            return false;
        }

        // Reject mission assignments without personnel.
        if (saved.assignedStaffIDs.empty())
        {
            return false;
        }

        // Validate each assigned employee.
        for (int staffID : saved.assignedStaffIDs)
        {
            // Reject unregistered personnel.
            if (findStaffById(staffID) == nullptr)
            {
                return false;
            }

            // Reject duplicate personnel assignments.
            if (std::find(
                restoredStaffIDs.begin(),
                restoredStaffIDs.end(),
                staffID) != restoredStaffIDs.end())
            {
                return false;
            }

            // Reject conflicting construction assignments.
            if (isStaffAssignedToUpgrade(staffID) ||
                isStaffAssignedToDepartment(staffID))
            {
                return false;
            }

            // Register the validated personnel assignment.
            restoredStaffIDs.push_back(staffID);
        }

        // Store the validated mission assignment.
        restoredAssignments.push_back(saved);
        restoredMissionIDs.push_back(saved.missionID);
    }

    // Apply both synchronized assignment registries.
    missionAssignments = std::move(restoredAssignments);
    staffAssignedToMission = std::move(restoredStaffIDs);

    return true;
}

// =================== Staff Display ==========================

// Calculate the total number of staff roster pages.
int Facility::getStaffRosterPageCount() const
{
    const int totalStaff =
        static_cast<int>(staffRoster.size());

    // Calculate the number of pages, rounding upward.
    const int totalPages =
        (totalStaff + STAFF_PER_PAGE - 1) / STAFF_PER_PAGE;

    // Maintain at least one page for an empty roster.
    return (std::max)(1, totalPages);
}

// Generate formatted information for all registered staff.
std::string Facility::generateStaffRoster() const
{
    return generateStaffRosterRange(
        0,
        static_cast<int>(staffRoster.size())
    );
}

// Generate formatted information for a specific staff roster page.
std::string Facility::generateStaffRoster(int page) const
{
    // Retrieve the total number of registered staff.
    const int totalStaff =
        static_cast<int>(staffRoster.size());

    // Keep the requested page within valid boundaries.
    page = std::clamp(
        page,
        0,
        getStaffRosterPageCount() - 1
    );

    // Calculate the starting index for the requested page.
    const int startIndex = page * STAFF_PER_PAGE;

    // Prevent the ending index from exceeding the roster size.
    const int endIndex = (std::min)(
        startIndex + STAFF_PER_PAGE,
        totalStaff
        );

    // Generate the formatted staff records for this page.
    return generateStaffRosterRange(startIndex, endIndex);
}

// Generate formatted information and assignment status
// for a specified range of staff members.
std::string Facility::generateStaffRosterRange(
    int startIndex,
    int endIndex
) const
{
    // Capture the formatted output for the requested staff range.
    std::ostringstream rosterOutput;

    // Temporarily redirect standard output.
    std::streambuf* originalOutput = std::cout.rdbuf(
        rosterOutput.rdbuf());

    std::cout << "====================================="
        << Helper::STEEL_BLUE
        << " FACILITY STAFF ROSTER "
        << Helper::RESET
        << "========\n";

    // Handle an empty staff roster.
    if (staffRoster.empty())
    {
        std::cout << Helper::SCARLET
            << "No staff members currently employed.\n"
            << Helper::RESET;
    }
    else
    {
        // Display information for staff within the requested range.
        for (int index = startIndex; index < endIndex; index++)
        {
            const auto& staff = staffRoster[index];

            staff->displayInfo();

            // Display the employee's current assignment status.
            if (isStaffAssignedToUpgrade(staff->getStaffId()))
            {
                std::cout << "Assignment Status: "
                    << Helper::CYAN
                    << "Assigned to Upgrade\n"
                    << Helper::RESET;
            }
            else if (isStaffAssignedToDepartment(staff->getStaffId()))
            {
                std::cout << "Assignment Status: "
                    << Helper::CYAN
                    << "Assigned to Department Construction\n"
                    << Helper::RESET;
            }
            else if (isStaffAssignedToMission(staff->getStaffId()))
            {
                std::cout << "Assignment Status: "
                    << Helper::CYAN
                    << "Assigned to Mission\n"
                    << Helper::RESET;
            }
            else if (isStaffAssignedToTech(staff->getStaffId()))
            {
                std::cout << "Assignment Status: "
                    << Helper::CYAN
                    << "Assigned to Technology Development\n"
                    << Helper::RESET;
            }
            else if (!staff->isFitForAssignment())
            {
                std::cout << "Assignment Status: "
                    << Helper::SCARLET
                    << "Unavailable - Medical Treatment Required\n"
                    << Helper::RESET;
            }
            else
            {
                std::cout << "Assignment Status: "
                    << Helper::CYAN
                    << "Available\n"
                    << Helper::RESET;
            }
        }
    }

    std::cout << Helper::STEEL_BLUE
        << "====================================================================\n"
        << Helper::RESET;

    // Restore standard output.
    std::cout.rdbuf(originalOutput);

    // Return the formatted staff roster for the requested range.
    return rosterOutput.str();
}

// Display the complete facility staff roster.
void Facility::displayStaffRoster() const
{
    renderStaffRoster(generateStaffRoster());
}

// Display a specific page of the facility staff roster.
void Facility::displayStaffRoster(int page) const
{
    renderStaffRoster(generateStaffRoster(page));
}


// Render formatted staff roster information in the right panel.
void Facility::renderStaffRoster(
    const std::string& roster
) const
{
    // Prepare the formatted roster for display.
    std::istringstream rosterInput(roster);

    std::string rosterLine;

    // Begin the staff roster below the facility status panel.
    short displayRow = 12;

    // Clear the previous roster contents.
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO screenInfo;

    if (GetConsoleScreenBufferInfo(console, &screenInfo))
    {
        // Determine the available width of the right-hand panel.
        int panelWidth = screenInfo.dwSize.X - 60;

        // Clear the roster area without disturbing facility status.
        for (short row = 14; row < screenInfo.dwSize.Y; row++)
        {
            Helper::MoveCursor(60, row);
            std::cout << std::string(panelWidth, ' ');
        }
    }

    // Display each roster line in the right panel.
    while (std::getline(rosterInput, rosterLine))
    {
        Helper::MoveCursor(60, displayRow++);
        std::cout << rosterLine;
    }
}

// ================= Daily Staff Contributions ================

// Apply daily condition loss to personnel assigned to active projects.
void Facility::processStaffFatigue()
{
    // Personnel Quarters reduce construction-related fatigue.
    const int constructionFatigue =
        isDepartmentBuilt(3) ? 1 : 2;

    for (const auto& staff : staffRoster)
    {
        const int staffId = staff->getStaffId();

        // Track the daily fatigue penalty.
        int fatigue = 0;

        // Field missions impose the greatest fatigue.
        if (isStaffAssignedToMission(staffId))
        {
            fatigue = 3;
        }

        // Department construction imposes construction fatigue.
        else if (isStaffAssignedToDepartment(staffId))
        {
            fatigue = constructionFatigue;
        }

        // Facility upgrades impose construction fatigue.
        else if (std::find(
            staffAssignedToUpgrade.begin(),
            staffAssignedToUpgrade.end(),
            staffId
        ) != staffAssignedToUpgrade.end())
        {
            fatigue = constructionFatigue;
        }

        // Technology development imposes minor fatigue.
        else if (isStaffAssignedToTech(staffId))
        {
            fatigue = 1;
        }

        // Regular facility duties do not impose fatigue.
        if (fatigue == 0)
        {
            continue;
        }

        // Record personnel condition before applying fatigue.
        const int previousCondition =
            staff->getStaffCondition();

        // Apply the daily condition penalty.
        staff->adjustStaffCondition(-fatigue);

        // Record the actual condition lost.
        dailyOperationsRecord.resourceChanges.staffConditionLost +=
            previousCondition - staff->getStaffCondition();
    }
}

// Apply a condition penalty and record the actual condition lost.
int Facility::applyStaffConditionPenalty(
    int staff_id,
    int penalty
)
{
    // Locate the requested staff member.
    Staff* staff = findStaffById(staff_id);

    // Reject invalid personnel or penalty values.
    if (staff == nullptr || penalty <= 0)
    {
        return 0;
    }

    // Record the condition before applying the penalty.
    const int previousCondition =
        staff->getStaffCondition();

    // Apply the condition penalty.
    staff->adjustStaffCondition(-penalty);

    // Calculate the actual condition lost.
    const int conditionLost =
        previousCondition - staff->getStaffCondition();

    // Record the loss in the daily operations report.
    dailyOperationsRecord.resourceChanges.staffConditionLost += conditionLost;

    return conditionLost;
}

// Process daily contributions from available staff members
// and record their contributions in the daily operations report.
void Facility::processStaffContributions()
{
    // Clear the previous day's contribution report.
    dailyOperationsRecord.staffContributions.clear();

    for (const auto& staff : staffRoster)
    {
        // Skip staff members assigned to an active project.
        if (!isStaffAvailable(staff->getStaffId()))
        {
            continue;
        }


        // Initialize the employee's contribution record.
        DailyStaffContribution contribution{};

        // Capture the employee's identity and operational condition.
        contribution.staffId = staff->getStaffId();
        contribution.staffName = staff->getStaffName();
        contribution.skillLevel = staff->getSkillLevel();
        contribution.staffCondition = staff->getStaffCondition();


        // Researchers generate research points.
        if (Researcher* researcher =
            dynamic_cast<Researcher*>(staff.get()))
        {
            contribution.specialization = "Researcher";

            contribution.contributionAmount =
                researcher->conductResearch(*this);
        }

        // Technicians restore facility power.
        else if (Technician* technician =
            dynamic_cast<Technician*>(staff.get()))
        {
            contribution.specialization = "Technician";

            contribution.contributionAmount =
                technician->restorePower(*this);
        }

        // Security Officers restore facility stability.
        else if (SecurityOfficer* officer =
            dynamic_cast<SecurityOfficer*>(staff.get()))
        {
            contribution.specialization = "Security Officer";

            contribution.contributionAmount =
                officer->respondToSecurityThreat(*this);
        }


        // Containment Specialists stabilize registered anomalies.
        else if (ContainmentSpecialist* specialist =
            dynamic_cast<ContainmentSpecialist*>(staff.get()))
        {
            // Identify the employee's operational contribution.
            contribution.specialization = "Containment Specialist";
            contribution.contributionType = "Anomaly Stability";

            // Record the specialist's potential restoration.
            contribution.baseContribution =
                specialist->getSkillLevel();

            // Track the anomaly requiring the most urgent maintenance.
            Anomaly* targetAnomaly = nullptr;

            // Identify the anomaly with the lowest stability.
            for (Anomaly& anomaly : anomalies)
            {
                // Skip fully stabilized anomalies.
                if (anomaly.getStability() >= 100)
                {
                    continue;
                }

                // Prioritize anomalies with lower stability.
                if (targetAnomaly == nullptr ||
                    anomaly.getStability() <
                    targetAnomaly->getStability())
                {
                    targetAnomaly = &anomaly;
                }
            }

            // Record unused personnel when no maintenance is required.
            if (targetAnomaly == nullptr)
            {
                contribution.activityStatus =
                    "No Maintenance Required";

                dailyOperationsRecord.staffContributions.push_back(
                    contribution
                );

                continue;
            }

            // Preserve the identity of the selected anomaly.
            contribution.targetId =
                targetAnomaly->getAnomalyId();

            contribution.targetName =
                targetAnomaly->getAnomalyName();

            // Capture stability before maintenance.
            contribution.previousTargetValue =
                targetAnomaly->getStability();

            // Perform automatic anomaly stabilization.
            specialist->stabilizeAnomaly(
                *this,
                contribution.targetId
            );

            // Capture stability after maintenance.
            contribution.currentTargetValue =
                targetAnomaly->getStability();

            // Calculate the actual stability restored.
            contribution.actualContribution =
                contribution.currentTargetValue -
                contribution.previousTargetValue;

            // Preserve compatibility with existing contribution reports.
            contribution.contributionAmount =
                contribution.actualContribution;

            contribution.activityStatus = "Duty Completed";

            // Attribute restoration to the individual monitored anomaly.
            if (dailyResourceRecordingActive &&
                dailyOperationsRecord.operationalDay == currentDay &&
                !dailyOperationsRecord.reportFinalized)
            {
                for (DailyAnomalyStability& report :
                    dailyOperationsRecord.anomalyStability)
                {
                    if (report.anomalyId == contribution.targetId)
                    {
                        report.stabilityRestored +=
                            contribution.actualContribution;

                        break;
                    }
                }
            }
        }


        // Medical Officers restore personnel condition.
        else if (MedicalOfficer* medic =
            dynamic_cast<MedicalOfficer*>(staff.get()))
        {
            // Track the staff member requiring treatment.
            Staff* targetStaff = nullptr;

            // Identify the staff member with the lowest condition.
            for (const auto& personnel : staffRoster)
            {
                // Prevent Medical Officers from treating themselves.
                if (personnel.get() == medic)
                {
                    continue;
                }

                // Skip personnel in perfect condition.
                if (personnel->getStaffCondition() >= 100)
                {
                    continue;
                }

                // Skip personnel currently assigned to field missions.
                if (isStaffAssignedToMission(personnel->getStaffId()))
                {
                    continue;
                }

                // Prioritize personnel with the lowest condition.
                if (targetStaff == nullptr ||
                    personnel->getStaffCondition() <
                    targetStaff->getStaffCondition())
                {
                    targetStaff = personnel.get();
                }
            }

            // Skip treatment if no eligible personnel require it.
            if (targetStaff == nullptr)
            {
                continue;
            }

            // Record the condition before treatment.
            const int previousCondition =
                targetStaff->getStaffCondition();

            // Perform medical treatment.
            medic->treatStaff(*targetStaff);

            // Apply the additional Medical Wing treatment benefit.
            if (isDepartmentBuilt(4))
            {
                constexpr int medicalBonus = 3;

                targetStaff->adjustStaffCondition(medicalBonus);
            }

            // Record the actual condition restored.
            contribution.specialization = "Medical Officer";

            contribution.contributionAmount =
                targetStaff->getStaffCondition() - previousCondition;
        }

        else
        {
            // Skip staff specializations without daily contributions.
            continue;
        }

        // Store the completed contribution record.
        dailyOperationsRecord.staffContributions.push_back(contribution);

        // Record the resource generated by this staff member.
        if (contribution.specialization == "Researcher")
        {
            dailyOperationsRecord.resourceChanges.researchGenerated +=
                contribution.contributionAmount;
        }
        else if (contribution.specialization == "Technician")
        {
            dailyOperationsRecord.resourceChanges.powerRestored +=
                contribution.contributionAmount;
        }
        else if (contribution.specialization == "Security Officer")
        {
            dailyOperationsRecord.resourceChanges.stabilityRestored +=
                contribution.contributionAmount;
        }
        else if (contribution.specialization == "Containment Specialist")
        {
            dailyOperationsRecord.resourceChanges.anomalyStabilityRestored +=
                contribution.contributionAmount;
        }
        else if (contribution.specialization == "Medical Officer")
        {
            dailyOperationsRecord.resourceChanges.staffConditionRestored +=
                contribution.contributionAmount;
        }
    }
}