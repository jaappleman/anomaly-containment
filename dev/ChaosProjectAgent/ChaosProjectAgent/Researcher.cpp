
#include "Researcher.h"
#include <iostream>
#include "Facility.h"

// ============================================================
// Researcher.cpp
// Purpose: Implements Researcher functionality, including
//          initialization, specialized duties, and research
//          contributions to the Facility.
// ============================================================

// ===================== Constructor ==========================

// Initialize the shared Staff properties.
Researcher::Researcher(
    std::string staff_name,
    int hiring_cost,
    int skill_level,
    bool is_test_staff
)
    : Staff(staff_name, hiring_cost, skill_level, is_test_staff)
{
}

// ===================== Staff Duties =========================

// Display the Researcher's assigned duty.
void Researcher::performDuty()
{
    std::cout << getStaffName()
        << " is conducting research. Skill Level: "
        << getSkillLevel() << '\n';
}

// ================= Research Contributions ===================

// Accumulate facility research points based on the Researcher's skill level.
// Return the actual number of research points generated.
int Researcher::conductResearch(Facility& facility)
{
    int research_generated = getSkillLevel();

    facility.addResearchPoints(research_generated);

    return research_generated;
}