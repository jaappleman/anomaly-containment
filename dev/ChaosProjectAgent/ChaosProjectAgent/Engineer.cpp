#include "Engineer.h"
#include "Tech.h"
#include <iostream>

// ============================================================
// Engineer.cpp
// Purpose: Implements Engineer functionality, including
//          initialization, specialized duties, and future
//          technology development contributions.
// ============================================================

// ===================== Constructor ==========================

// Initialize the shared Staff properties.
Engineer::Engineer(
    std::string staff_name,
    int hiring_cost,
    int skill_level,
    bool is_test_staff
)
    : Staff(staff_name, hiring_cost, skill_level, is_test_staff)
{
}

// ===================== Staff Duties =========================

// Display the Engineer's assigned duty.
void Engineer::performDuty()
{
    std::cout << getStaffName()
        << " is developing facility technology. Skill Level: "
        << getSkillLevel() << '\n';
}

// ================= Technology Development ===================

// Apply engineering skill toward technology development.
// Return the actual number of development points contributed.
int Engineer::developTech(Tech& tech)
{
    // Reject technologies that are not under development.
    if (!tech.getIsUnderDevelopment() ||
        tech.getIsUnlocked())
    {
        return 0;
    }

    // Record development progress before the contribution.
    const int previousProgress =
        tech.getDevelopmentProgress();

    // Apply the Engineer's skill level as development points.
    tech.advanceDevelopment(getSkillLevel());

    // Return the actual development points contributed.
    return tech.getDevelopmentProgress() - previousProgress;
}