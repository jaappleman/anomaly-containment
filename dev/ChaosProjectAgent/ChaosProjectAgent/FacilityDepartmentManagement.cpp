#include "Facility.h"
#include "Helper.h"
#include <iostream>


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
    { "Operations Center", 400, 2, 3 },
    { "Research Laboratory", 450, 2, 4 },
    { "Engineering Workshop", 500, 2, 4 },
    { "Personnel Quarters", 600, 3, 5 },
    { "Medical Wing", 700, 2, 5 },
    { "Secure Storage", 500, 2, 4 },
    { "Containment Monitoring", 800, 3, 6 },
    { "Intelligence Division", 900, 2, 6 },
    { "Advanced Development Division", 1200, 3, 7 },
    { "Facility Expansion", 1500, 4, 8 }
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
    { 0, -1 },  // 7: Intelligence Division
    { 2,  6 },   // 8: Advanced Development Division
    { 7,  8 }    // 9: Facility Expansion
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
    return dailyDepartmentProgress;
}

// Retrieve the facility upgrade progress recorded for the current day.
const std::vector<DailyProjectProgress>&
Facility::getDailyUpgradeProgress() const
{
    return dailyUpgradeProgress;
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
    return dailyStaffContributions;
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


bool Facility::startDepartmentConstruction(int department_type)
{
    // ================= Validate Department Type ==============

    if (department_type < 0 ||
        department_type >= static_cast<int>(
            sizeof(departmentSpecifications) /
            sizeof(departmentSpecifications[0])))
    {
        return false;
    }

    // ================= Check Department Status ==============

    if (isDepartmentBuilt(department_type))
    {
        return false;
    }

    // Prevent duplicate construction projects.
    for (const auto& project : activeDepartmentProjects)
    {
        if (project->getDepartmentType() == department_type)
        {
            return false;
        }
    }

    // Check whether department prerequisites are met.
    if (!areDepartmentPrerequisitesMet(department_type))
    {
        std::cout << "Department prerequisites not met.\n";
        return false;
    }

    // ================= Construction Requirements ============

    // Retrieve the department specifications.
    const DepartmentSpecification& specification =
        departmentSpecifications[department_type];

    int cost = specification.creditCost;
    int staff_required = specification.requiredStaff;
    int duration = specification.duration;

    if (credits < cost)
    {
        return false;
    }

    // ================= Staff Assignment ====================

    std::vector<int> assigned_staff_ids;

    for (const Staff* staff : getStaffRoster())
    {
        int staff_id = staff->getStaffId();

        if (isStaffAvailable(staff_id) &&
            !isStaffAssignedToDepartment(staff_id))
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

        return false;
    }

    // ================= Start Construction ================

    credits -= cost;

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

    return true;
}


void Facility::processDepartmentConstruction()
{
    // Clear previous day's construction report.
    dailyDepartmentProgress.clear();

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

        dailyDepartmentProgress.push_back(progress);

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


void Facility::displayFacilityDepartments() const
{
    // ================= Department Names =======================

    const std::string departmentNames[] =
    {
        "Operations Center",
        "Research Laboratory",
        "Engineering Workshop",
        "Personnel Quarters",
        "Medical Wing",
        "Secure Storage",
        "Containment Monitoring",
        "Intelligence Division",
        "Advanced Development Division",
        "Facility Expansion"
    };

    const std::string departmentPrerequisiteNames[] =
    {
        "None",                       // 0: Operations Center
        "None",                       // 1: Research Laboratory
        "Research Laboratory",        // 2: Engineering Workshop
        "None",                       // 3: Personnel Quarters
        "Personnel Quarters",         // 4: Medical Wing
        "Operations Center",          // 5: Secure Storage
        "Research Laboratory",        // 6: Containment Monitoring
        "Operations Center",          // 7: Intelligence Division
        "Engineering Workshop \n\t+ Containment Monitoring", // 8
        "Intelligence Division \n\t+ Advanced Development Division" // 9
    };

    // ================= Display Header =======================

    std::cout << "\n========== " << Helper::CYAN << "FACILITY DEPARTMENTS" << Helper::RESET << " ==========\n";

    // ================= Display Departments ================

    for (int i = 0; i < 10; i++)
    {
        std::cout << "\n[" << i + 1 << "] "
            << departmentNames[i] << "\n";

        std::cout << "    Cost: "
            << getDepartmentCost(i)
            << " credits\n";

        std::cout << "    Staff Required: "
            << getDepartmentRequiredStaff(i)
            << "\n";

        std::cout << "    Construction Time: "
            << getDepartmentDuration(i)
            << " days\n";

        // ================= Department Status ==============

        if (isDepartmentBuilt(i))
        {
            std::cout << "    Status: COMPLETED\n";
        }
        else
        {
            bool construction_active = false;

            for (const auto& project : activeDepartmentProjects)
            {
                if (project->getDepartmentType() == i)
                {
                    construction_active = true;

                    std::cout << "    Status: UNDER CONSTRUCTION\n";
                    std::cout << "    Days Remaining: "
                        << project->getDaysRemaining()
                        << "\n";

                    break;
                }
            }

            if (!construction_active)
            {
                std::cout << "    Status: NOT BUILT\n";
            }

            // Display department unlock status.
            if (!facilityDepartmentsBuilt[i])
            {
                if (areDepartmentPrerequisitesMet(i))
                {
                    std::cout << "Unlock Status: AVAILABLE\n";
                }
                else
                {
                    std::cout << "Unlock Status: LOCKED\n";
                    std::cout << "Requires: "
                        << departmentPrerequisiteNames[i] << "\n";
                }
            }
        }
    }

    std::cout << "\n======================================= \n";
}