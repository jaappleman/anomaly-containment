#include "Engineer.h"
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