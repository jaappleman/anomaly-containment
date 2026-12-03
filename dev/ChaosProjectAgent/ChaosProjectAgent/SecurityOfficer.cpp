
#include "SecurityOfficer.h"
#include <iostream>
#include "Facility.h"

// ============================================================
// SecurityOfficer.cpp
// Purpose: Implements SecurityOfficer functionality, including
//          initialization, specialized duties, and facility
//          security responses.
// ============================================================

// ===================== Constructor ==========================

// Initialize the shared Staff properties.
SecurityOfficer::SecurityOfficer(
    std::string staff_name,
    int hiring_cost,
    int skill_level,
    bool is_test_staff
)
    : Staff(staff_name, hiring_cost, skill_level, is_test_staff)
{
}

// ===================== Staff Duties =========================

// Display the SecurityOfficer's assigned duty.
void SecurityOfficer::performDuty()
{
    std::cout << getStaffName()
        << " is monitoring facility security. Skill Level: "
        << getSkillLevel() << '\n';
}

// ================= Security Management ======================

// Restore facility stability based on the officer's skill level.
// Return the actual amount of stability restored.
int SecurityOfficer::respondToSecurityThreat(Facility& facility)
{
    // Record stability before the contribution.
    int previous_stability = facility.getFacilityStability();

    // Apply the officer's contribution.
    facility.adjustFacilityStability(getSkillLevel());

    // Calculate the actual stability restored.
    int stability_restored =
        facility.getFacilityStability() - previous_stability;

    return stability_restored;
}
