
#include "Facility.h"

#include "FacilityDepartmentProject.h"
#include "Staff.h"
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <utility>
#include <cstddef>
#include "Helper.h"

// ============================================================
// FacilityDepartmentManagement.cpp
// Purpose: Manages facility department construction, including
//          department specifications, staffing, construction,
//          and permanent department unlocks.
// ============================================================


// ================= Department Specifications ================

struct DepartmentSpecification
{
    std::string departmentName;
    int creditCost;
    int requiredStaff;
    int duration;
};


// ================= Specification Registry ==================

const DepartmentSpecification departmentSpecifications[] =
{
    { "Operations Center", 800, 2, 3 },
    { "Research Laboratory", 1000, 2, 4 },
    { "Engineering Workshop", 1500, 2, 4 },
    { "Personnel Quarters", 1200, 3, 5 },
    { "Medical Wing", 2000, 2, 5 },
    { "Secure Storage", 1750, 2, 4 },
    { "Containment Monitoring", 2500, 3, 6 },
    { "Intelligence Division", 4000, 2, 6 },
    { "Advanced Development Division", 5000, 3, 7 },
    { "Facility Expansion", 10000, 5, 10 }
};


// ================= Department Prerequisites ================

struct DepartmentPrerequisite
{
    int prerequisite1;
    int prerequisite2;
};


// ================= Prerequisite Registry ==================

constexpr DepartmentPrerequisite departmentPrerequisites[] =
{
    { -1, -1 },  // 0: Operations Center
    { -1, -1 },  // 1: Research Laboratory
    { 1, -1 },  // 2: Engineering Workshop
    { -1, -1 },  // 3: Personnel Quarters
    { 3, -1 },  // 4: Medical Wing
    { 0, -1 },  // 5: Secure Storage
    { 1, -1 },  // 6: Containment Monitoring
    { 4,  5 },  // 7: Intelligence Division
    { 2,  6 },  // 8: Advanced Development Division
    { 7,  8 }   // 9: Facility Expansion
};


// Check whether a department's prerequisites have been met.
bool Facility::areDepartmentPrerequisitesMet(int department_type) const
{
    // Validate the department index.
    if (department_type < 0 ||
        department_type >= static_cast<int>(
            sizeof(departmentPrerequisites) /
            sizeof(departmentPrerequisites[0])))
    {
        return false;
    }

    // Check the first prerequisite.
    int prerequisite1 =
        departmentPrerequisites[department_type].prerequisite1;

    if (prerequisite1 != -1 &&
        !isDepartmentBuilt(prerequisite1))
    {
        return false;
    }

    // Check the second prerequisite.
    int prerequisite2 =
        departmentPrerequisites[department_type].prerequisite2;

    if (prerequisite2 != -1 &&
        !isDepartmentBuilt(prerequisite2))
    {
        return false;
    }

    return true;
}

// ================= Department Specifications =================

// Retrieve the name of a department.
std::string Facility::getDepartmentName(
    int department_type
) const
{
    if (department_type < 0 ||
        department_type >= static_cast<int>(
            sizeof(departmentSpecifications) /
            sizeof(departmentSpecifications[0])))
    {
        return "Unknown Department";
    }

    return departmentSpecifications[department_type].departmentName;
}

int Facility::getDepartmentCost(int department_type) const
{
    if (department_type < 0 ||
        department_type >= static_cast<int>(
            sizeof(departmentSpecifications) /
            sizeof(departmentSpecifications[0])))
    {
        return 0;
    }

    return departmentSpecifications[department_type].creditCost;
}

int Facility::getDepartmentRequiredStaff(int department_type) const
{
    if (department_type < 0 ||
        department_type >= static_cast<int>(
            sizeof(departmentSpecifications) /
            sizeof(departmentSpecifications[0])))
    {
        return 0;
    }

    return departmentSpecifications[department_type].requiredStaff;
}

int Facility::getDepartmentDuration(int department_type) const
{
    if (department_type < 0 ||
        department_type >= static_cast<int>(
            sizeof(departmentSpecifications) /
            sizeof(departmentSpecifications[0])))
    {
        return 0;
    }

    return departmentSpecifications[department_type].duration;
}

// Return the daily department construction progress.
const std::vector<DailyProjectProgress>&
Facility::getDailyDepartmentProgress() const
{
    return dailyOperationsRecord.departmentProgress;
}

// Retrieve the facility upgrade progress recorded for the current day.
const std::vector<DailyProjectProgress>&
Facility::getDailyUpgradeProgress() const
{
    return dailyOperationsRecord.upgradeProgress;
}

// Return a read-only view of active department projects.
std::vector<const FacilityDepartmentProject*>
Facility::getActiveDepartmentProjects() const
{
    std::vector<const FacilityDepartmentProject*> projects;

    for (const auto& project : activeDepartmentProjects)
    {
        projects.push_back(project.get());
    }

    return projects;
}

// Retrieve staff contributions recorded during the current day.
const std::vector<DailyStaffContribution>&
Facility::getDailyStaffContributions() const
{
    return dailyOperationsRecord.staffContributions;
}


bool Facility::isStaffAssignedToDepartment(int staff_id) const
{
    for (int assigned_staff_id : staffAssignedToDepartment)
    {
        if (assigned_staff_id == staff_id)
        {
            return true;
        }
    }

    return false;
}


bool Facility::assignStaffToDepartment(int staff_id)
{
    if (!isStaffAvailable(staff_id))
    {
        return false;
    }

    if (isStaffAssignedToDepartment(staff_id))
    {
        return false;
    }

    staffAssignedToDepartment.push_back(staff_id);
    return true;
}


bool Facility::unassignStaffFromDepartment(int staff_id)
{
    for (size_t i = 0; i < staffAssignedToDepartment.size(); i++)
    {
        if (staffAssignedToDepartment[i] == staff_id)
        {
            staffAssignedToDepartment.erase(
                staffAssignedToDepartment.begin() + i
            );

            return true;
        }
    }

    return false;
}


bool Facility::isDepartmentBuilt(int department_type) const
{
    if (department_type < 0 ||
        department_type >= static_cast<int>(facilityDepartmentsBuilt.size()))
    {
        return false;
    }

    return facilityDepartmentsBuilt[department_type];
}

// Validate department construction without modifying facility state.
DepartmentStartResult Facility::validateDepartmentConstruction(
    int department_type
) const
{
    // Validate the department index.
    if (department_type < 0 ||
        department_type >= static_cast<int>(
            sizeof(departmentSpecifications) /
            sizeof(departmentSpecifications[0])))
    {
        return DepartmentStartResult::InvalidDepartment;
    }

    // Prevent construction of completed departments.
    if (isDepartmentBuilt(department_type))
    {
        return DepartmentStartResult::AlreadyBuilt;
    }

    // Prevent duplicate construction projects.
    for (const auto& project : activeDepartmentProjects)
    {
        if (project->getDepartmentType() == department_type)
        {
            return DepartmentStartResult::ProjectAlreadyActive;
        }
    }

    // Validate department prerequisites.
    if (!areDepartmentPrerequisitesMet(department_type))
    {
        return DepartmentStartResult::PrerequisitesNotMet;
    }

    // Retrieve the department specifications.
    const DepartmentSpecification& specification =
        departmentSpecifications[department_type];

    // Verify sufficient construction funding.
    if (credits < specification.creditCost)
    {
        return DepartmentStartResult::InsufficientCredits;
    }

    // Count available personnel without assigning them.
    int availableStaffCount = 0;

    for (const Staff* staff : getStaffRoster())
    {
        if (staff == nullptr)
        {
            continue;
        }

        const int staffID = staff->getStaffId();

        if (canAssignStaff(staffID))
        {
            availableStaffCount++;
        }
    }

    // Verify sufficient available personnel.
    if (availableStaffCount < specification.requiredStaff)
    {
        return DepartmentStartResult::InsufficientStaff;
    }

    // All construction requirements have been satisfied.
    return DepartmentStartResult::Success;
}


// Attempt department construction and return a detailed result.
DepartmentStartResult Facility::startDepartmentConstructionDetailed(
    int department_type
)
{
    // ================= Validate Department Type ==============

    if (department_type < 0 ||
        department_type >= static_cast<int>(
            sizeof(departmentSpecifications) /
            sizeof(departmentSpecifications[0])))
    {
        return DepartmentStartResult::InvalidDepartment;
    }

    // ================= Check Department Status ==============

    if (isDepartmentBuilt(department_type))
    {
        return DepartmentStartResult::AlreadyBuilt;
    }

    // Prevent duplicate construction projects.
    for (const auto& project : activeDepartmentProjects)
    {
        if (project->getDepartmentType() == department_type)
        {
            return DepartmentStartResult::ProjectAlreadyActive;
        }
    }

    // Check whether department prerequisites are met.
    if (!areDepartmentPrerequisitesMet(department_type))
    {
        return DepartmentStartResult::PrerequisitesNotMet;
    }

    // ================= Construction Requirements ============

    // Retrieve the department specifications.
    const DepartmentSpecification& specification =
        departmentSpecifications[department_type];

    int cost = specification.creditCost;
    int staff_required = specification.requiredStaff;
    int duration = specification.duration;

    // Verify that sufficient construction funding is available.
    if (credits < cost)
    {
        return DepartmentStartResult::InsufficientCredits;
    }

    // ================= Staff Assignment ====================

    std::vector<int> assigned_staff_ids;

    for (const Staff* staff : getStaffRoster())
    {
        int staff_id = staff->getStaffId();

        if (canAssignStaff(staff_id))
        {
            if (assignStaffToDepartment(staff_id))
            {
                assigned_staff_ids.push_back(staff_id);
            }
        }

        if (static_cast<int>(assigned_staff_ids.size()) ==
            staff_required)
        {
            break;
        }
    }

    // ================= Validate Staffing ==================

    if (static_cast<int>(assigned_staff_ids.size()) <
        staff_required)
    {
        // Roll back partial staff assignments.
        for (int staff_id : assigned_staff_ids)
        {
            unassignStaffFromDepartment(staff_id);
        }

        return DepartmentStartResult::InsufficientStaff;
    }

    // ================= Start Construction ================

    // Identify the department construction expenditure.
    const std::string source =
        std::string("Department Construction | ID: ") +
        std::to_string(department_type) +
        " | " +
        specification.departmentName;

    // Deduct construction costs through centralized accounting.
    adjustCredits(-cost, source);

    activeDepartmentProjects.push_back(
        std::make_unique<FacilityDepartmentProject>(
            specification.departmentName,
            cost,
            staff_required,
            duration,
            department_type,
            std::move(assigned_staff_ids)
        )
    );

    return DepartmentStartResult::Success;
}

// Attempt department construction using manually selected personnel.
DepartmentStartResult Facility::startDepartmentConstructionDetailed(
    int department_type,
    const std::vector<int>& selected_staff_ids
)
{
    // ================= Validate Department Type ==============

    if (department_type < 0 ||
        department_type >= static_cast<int>(
            sizeof(departmentSpecifications) /
            sizeof(departmentSpecifications[0])))
    {
        return DepartmentStartResult::InvalidDepartment;
    }

    // ================= Check Department Status ===============

    if (isDepartmentBuilt(department_type))
    {
        return DepartmentStartResult::AlreadyBuilt;
    }

    // Prevent duplicate construction projects.
    for (const auto& project : activeDepartmentProjects)
    {
        if (project->getDepartmentType() == department_type)
        {
            return DepartmentStartResult::ProjectAlreadyActive;
        }
    }

    // Validate department prerequisites.
    if (!areDepartmentPrerequisitesMet(department_type))
    {
        return DepartmentStartResult::PrerequisitesNotMet;
    }

    // ================= Construction Requirements =============

    const DepartmentSpecification& specification =
        departmentSpecifications[department_type];

    const int cost = specification.creditCost;
    const int staff_required = specification.requiredStaff;
    const int duration = specification.duration;

    // Verify available construction funding.
    if (credits < cost)
    {
        return DepartmentStartResult::InsufficientCredits;
    }

    // ================= Validate Selected Personnel ============

    // Require the exact number of personnel.
    if (static_cast<int>(selected_staff_ids.size()) !=
        staff_required)
    {
        return DepartmentStartResult::InsufficientStaff;
    }

    std::vector<int> validated_staff_ids;

    for (int staff_id : selected_staff_ids)
    {
        // Verify that the selected staff member exists.
        if (findStaffById(staff_id) == nullptr)
        {
            return DepartmentStartResult::InsufficientStaff;
        }

        // Verify that the selected staff member is eligible for assignment.
        if (!canAssignStaff(staff_id))
        {
            return DepartmentStartResult::InsufficientStaff;
        }

        // Prevent duplicate personnel selections.
        for (int validated_id : validated_staff_ids)
        {
            if (validated_id == staff_id)
            {
                return DepartmentStartResult::InsufficientStaff;
            }
        }

        validated_staff_ids.push_back(staff_id);
    }

    // ================= Assign Selected Personnel ==============

    std::vector<int> assigned_staff_ids;

    for (int staff_id : validated_staff_ids)
    {
        if (!assignStaffToDepartment(staff_id))
        {
            // Roll back any successful partial assignments.
            for (int assigned_id : assigned_staff_ids)
            {
                unassignStaffFromDepartment(assigned_id);
            }

            return DepartmentStartResult::InsufficientStaff;
        }

        assigned_staff_ids.push_back(staff_id);
    }

    // ================= Start Construction =====================

    // Identify the department construction expenditure.
    const std::string source =
        std::string("Department Construction | ID: ") +
        std::to_string(department_type) +
        " | " +
        specification.departmentName;

    // Deduct construction costs through centralized accounting.
    adjustCredits(-cost, source);

    activeDepartmentProjects.push_back(
        std::make_unique<FacilityDepartmentProject>(
            specification.departmentName,
            cost,
            staff_required,
            duration,
            department_type,
            std::move(assigned_staff_ids)
        )
    );

    return DepartmentStartResult::Success;
}

// Attempt department construction and return a Boolean result.
bool Facility::startDepartmentConstruction(int department_type)
{
    return startDepartmentConstructionDetailed(department_type)
        == DepartmentStartResult::Success;
}

void Facility::processDepartmentConstruction()
{
    // Clear previous day's construction report.
    dailyOperationsRecord.departmentProgress.clear();

    for (auto project = activeDepartmentProjects.begin();
        project != activeDepartmentProjects.end();)
    {
        // Advance construction by one day.
        (*project)->advanceProject();

        // Capture the updated project progress.
        DailyProjectProgress progress;

        progress.projectName = (*project)->getProjectName();
        progress.totalDuration = (*project)->getTotalDuration();
        progress.daysRemaining = (*project)->getDaysRemaining();
        progress.completed = (*project)->getIsCompleted();

        dailyOperationsRecord.departmentProgress.push_back(progress);

        if ((*project)->getIsCompleted())
        {
            int department_type = (*project)->getDepartmentType();

            completeDepartmentConstruction(department_type);

            project = activeDepartmentProjects.erase(project);
        }
        else
        {
            ++project;
        }
    }
}


void Facility::completeDepartmentConstruction(int department_type)
{
    if (department_type < 0 ||
        department_type >= static_cast<int>(facilityDepartmentsBuilt.size()))
    {
        return;
    }

    if (facilityDepartmentsBuilt[department_type])
    {
        return;
    }

    facilityDepartmentsBuilt[department_type] = true;

    // ================= Release Assigned Staff ================

    for (const auto& project : activeDepartmentProjects)
    {
        if (project->getDepartmentType() == department_type)
        {
            for (int staff_id : project->getAssignedStaffIds())
            {
                unassignStaffFromDepartment(staff_id);
            }

            break;
        }
    }

    // ================= Construction Complete ================

    std::cout << "\nDepartment construction completed!\n";
    std::cout << "Department ID: " << department_type << "\n";
}

// ================= Department State Restoration ============

bool Facility::restoreFacilityDepartments(
    const std::vector<bool>& saved_departments,
    const std::vector<SavedDepartmentProject>& saved_projects
)
{
    // Validate the size of the saved department registry.
    if (saved_departments.size() !=
        facilityDepartmentsBuilt.size())
    {
        return false;
    }

    // Validate prerequisites against the saved department state.
    auto prerequisitesMet = [&](int departmentType)
        {
            const DepartmentPrerequisite& prerequisites =
                departmentPrerequisites[departmentType];

            if (prerequisites.prerequisite1 != -1 &&
                !saved_departments[prerequisites.prerequisite1])
            {
                return false;
            }

            if (prerequisites.prerequisite2 != -1 &&
                !saved_departments[prerequisites.prerequisite2])
            {
                return false;
            }

            return true;
        };

    // Validate prerequisites for all completed departments.
    for (int i = 0;
        i < static_cast<int>(saved_departments.size());
        ++i)
    {
        if (saved_departments[i] && !prerequisitesMet(i))
        {
            return false;
        }
    }

    // Temporarily store reconstructed department projects.
    std::vector<std::unique_ptr<FacilityDepartmentProject>>
        restoredProjects;

    std::vector<int> restoredAssignments;
    std::vector<int> restoredDepartmentTypes;

    // Validate and reconstruct each active project.
    for (const SavedDepartmentProject& saved : saved_projects)
    {
        const int type = saved.departmentType;

        // Validate the department type.
        if (type < 0 ||
            type >= static_cast<int>(saved_departments.size()))
        {
            return false;
        }

        // Reject construction of an already completed department.
        if (saved_departments[type])
        {
            return false;
        }

        // Reject duplicate construction projects.
        if (std::find(
            restoredDepartmentTypes.begin(),
            restoredDepartmentTypes.end(),
            type) != restoredDepartmentTypes.end())
        {
            return false;
        }

        // Validate construction prerequisites.
        if (!prerequisitesMet(type))
        {
            return false;
        }

        // Retrieve the authoritative department specification.
        const DepartmentSpecification& specification =
            departmentSpecifications[type];

        // Validate remaining construction duration.
        if (saved.daysRemaining <= 0 ||
            saved.daysRemaining > specification.duration)
        {
            return false;
        }

        // Validate the required number of assigned personnel.
        if (saved.assignedStaffIds.size() !=
            static_cast<std::size_t>(specification.requiredStaff))
        {
            return false;
        }

        // Validate every assigned employee.
        for (int staffID : saved.assignedStaffIds)
        {
            // Reject unregistered personnel.
            if (findStaffById(staffID) == nullptr)
            {
                return false;
            }

            // Reject duplicate personnel assignments.
            if (std::find(
                restoredAssignments.begin(),
                restoredAssignments.end(),
                staffID) != restoredAssignments.end())
            {
                return false;
            }

            // Reject conflicting assignments to other systems.
            if (isStaffAssignedToUpgrade(staffID) ||
                isStaffAssignedToMission(staffID))
            {
                return false;
            }

            restoredAssignments.push_back(staffID);
        }

        // Reconstruct the department construction project.
        auto restoredProject =
            std::make_unique<FacilityDepartmentProject>(
                specification.departmentName,
                specification.creditCost,
                specification.requiredStaff,
                specification.duration,
                type,
                saved.assignedStaffIds
            );

        // Restore the original construction progress.
        if (!restoredProject->restoreProjectProgress(
            saved.daysRemaining))
        {
            return false;
        }

        // Transfer ownership into the temporary project registry.
        restoredProjects.push_back(std::move(restoredProject));

        restoredDepartmentTypes.push_back(type);
    }

    // Apply the validated department state.
    facilityDepartmentsBuilt = saved_departments;

    activeDepartmentProjects = std::move(restoredProjects);

    staffAssignedToDepartment = std::move(restoredAssignments);

    // Clear temporary daily construction reporting.
    dailyOperationsRecord.departmentProgress.clear();

    return true;
}

// Display departments and their contextual construction requirements.
void Facility::displayFacilityDepartments() const
{
    for (int i = 0; i < 10; i++)
    {
        // Retrieve the department name.
        const std::string& departmentName =
            departmentSpecifications[i].departmentName;

        // Display completed departments using a single green line.
        if (isDepartmentBuilt(i))
        {
            std::cout << Helper::EMERALD
                << "[" << i + 1 << "] "
                << departmentName
                << " | COMPLETED"
                << Helper::RESET
                << "\n";

            continue;
        }

        // Display locked departments and outstanding prerequisites.
        if (!areDepartmentPrerequisitesMet(i))
        {
            std::cout << Helper::DARK_GRAY
                << "[" << i + 1 << "] "
                << departmentName
                << Helper::RESET
                << " | "
                << Helper::SCARLET
                << "LOCKED"
                << Helper::RESET
                << "\n";

            std::cout << Helper::AMBER
                << "    Requires: ";

            const DepartmentPrerequisite& prerequisites =
                departmentPrerequisites[i];

            bool requirementDisplayed = false;

            // Display the first outstanding prerequisite.
            if (prerequisites.prerequisite1 != -1 &&
                !isDepartmentBuilt(prerequisites.prerequisite1))
            {
                std::cout << departmentSpecifications[
                    prerequisites.prerequisite1].departmentName;

                requirementDisplayed = true;
            }

            // Display the second outstanding prerequisite.
            if (prerequisites.prerequisite2 != -1 &&
                !isDepartmentBuilt(prerequisites.prerequisite2))
            {
                if (requirementDisplayed)
                {
                    std::cout << " + ";
                }

                std::cout << departmentSpecifications[
                    prerequisites.prerequisite2].departmentName;
            }

            std::cout << Helper::RESET << "\n";

            continue;
        }

        // Determine whether construction is already active.
        bool constructionActive = false;

        for (const auto& project : activeDepartmentProjects)
        {
            if (project->getDepartmentType() == i)
            {
                constructionActive = true;

                // Highlight departments currently under construction.
                std::cout << Helper::AMBER
                    << "[" << i + 1 << "] "
                    << departmentName
                    << " | UNDER CONSTRUCTION"
                    << Helper::RESET
                    << "\n";

                // Display remaining construction time.
                std::cout << "    Days Remaining: "
                    << Helper::AMBER
                    << project->getDaysRemaining()
                    << Helper::RESET
                    << "\n";

                break;
            }
        }

        // Skip construction requirements for active projects.
        if (constructionActive)
        {
            continue;
        }

        // Highlight departments available for construction.
        std::cout << Helper::ICE_BLUE
            << "[" << i + 1 << "] "
            << departmentName
            << " | AVAILABLE"
            << Helper::RESET
            << "\n";

        // Display construction requirements.
        std::cout << "    Cost: "
            << getDepartmentCost(i)
            << " credits | Staff: "
            << getDepartmentRequiredStaff(i)
            << " | Duration: "
            << getDepartmentDuration(i)
            << " days\n";
    }
}