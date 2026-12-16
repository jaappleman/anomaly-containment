#include "StaffSkillGenerator.h"
#include <algorithm>
#include "Facility.h"
#include <random>

// ============================================================
// StaffSkillGenerator.cpp
// Purpose: Implements staff skill generation based on facility
//          development, specialization, and random talent.
// ============================================================

// ================= Upgrade Skill Bonuses =================

// Calculate skill bonuses from relevant facility upgrades.
int StaffSkillGenerator::calculateUpgradeBonus(
    int specialization,
    int powerLevel,
    int containmentLevel,
    int structuralLevel,
    int researchLevel)
{
    int bonus = 0;

    // Structural Infrastructure provides a general recruitment bonus.
    bonus += structuralLevel;

    // Apply specialization-based upgrade bonuses.
    switch (specialization)
    {
    case TECHNICIAN:
        bonus += powerLevel * 2;
        break;

    case CONTAINMENT_SPECIALIST:
        bonus += containmentLevel * 2;
        break;

    case RESEARCHER:
        bonus += researchLevel * 2;
        break;

    case ENGINEER:
        bonus += powerLevel;
        bonus += researchLevel;
        break;
    }

    return bonus;
}

// ================= Department Skill Bonuses =================

// Calculate skill bonuses from completed facility departments.
int StaffSkillGenerator::calculateDepartmentBonus(
    int specialization,
    bool operationsCenter,
    bool researchLab,
    bool engineeringWorkshop,
    bool personnelQuarters,
    bool medicalWing,
    bool secureStorage,
    bool containmentMonitoring,
    bool intelligenceDivision,
    bool advancedDevelopment,
    bool facilityExpansion)
{
    int bonus = 0;

    // Personnel Quarters provide a general recruitment bonus.
    if (personnelQuarters)
    {
        bonus += 1;
    }

    // Advanced Development improves recruits across all specializations.
    if (advancedDevelopment)
    {
        bonus += 2;
    }

    // Facility Expansion provides a general recruitment bonus.
    if (facilityExpansion)
    {
        bonus += 1;
    }

    // Apply specialization-based department bonuses.
    switch (specialization)
    {
    case RESEARCHER:
        if (researchLab)
        {
            bonus += 3;
        }
        break;

    case TECHNICIAN:
        if (engineeringWorkshop)
        {
            bonus += 3;
        }
        break;

    case CONTAINMENT_SPECIALIST:
        if (containmentMonitoring)
        {
            bonus += 3;
        }
        break;

    case SECURITY_OFFICER:
        if (secureStorage)
        {
            bonus += 3;
        }

        if (intelligenceDivision)
        {
            bonus += 2;
        }
        break;

    case MEDICAL_OFFICER:
        if (medicalWing)
        {
            bonus += 3;
        }
        break;

    case MISSION_SPECIALIST:
        if (operationsCenter)
        {
            bonus += 3;
        }

        if (intelligenceDivision)
        {
            bonus += 3;
        }
        break;

    case ENGINEER:
        if (engineeringWorkshop)
        {
            bonus += 3;
        }

        if (researchLab)
        {
            bonus += 2;
        }
        break;
    }

    return bonus;
}

// ================= Final Skill Calculation =================

// Combine base skill, facility bonuses, and random talent.
int StaffSkillGenerator::finalizeSkill(int totalBonus)
{
    // Random talent variation.
    static std::random_device randomDevice;
    static std::mt19937 generator(randomDevice());

    std::uniform_int_distribution<int> talentDistribution(
        MIN_RANDOM_VARIATION,
        MAX_RANDOM_VARIATION
    );

    int talentVariation = talentDistribution(generator);

    // Calculate the final recruit skill.
    int skill = BASE_SKILL + totalBonus + talentVariation;

    // Enforce the skill boundaries.
    return std::clamp(skill, MIN_SKILL, MAX_SKILL);
}

// ================= Final Skill Generation =================

// Generate a staff skill level based on facility development
// and the recruit's specialization.
int StaffSkillGenerator::generateSkill(
    const Facility& facility,
    int specialization)
{
    // ================= Upgrade Levels =================

    // Retrieve the facility's current upgrade levels.
    int powerLevel = facility.getUpgradeLevel(0);
    int containmentLevel = facility.getUpgradeLevel(1);
    int structuralLevel = facility.getUpgradeLevel(2);
    int researchLevel = facility.getUpgradeLevel(3);

    // ================= Upgrade Bonus =================

    // Calculate specialization and general upgrade bonuses.
    int upgradeBonus = calculateUpgradeBonus(
        specialization,
        powerLevel,
        containmentLevel,
        structuralLevel,
        researchLevel
    );

    // ================= Department Bonus ================

    // Retrieve the facility's completed departments and
    // calculate specialization and general bonuses.
    int departmentBonus = calculateDepartmentBonus(
        specialization,
        facility.isDepartmentBuilt(0),  // Operations Center
        facility.isDepartmentBuilt(1),  // Research Laboratory
        facility.isDepartmentBuilt(2),  // Engineering Workshop
        facility.isDepartmentBuilt(3),  // Personnel Quarters
        facility.isDepartmentBuilt(4),  // Medical Wing
        facility.isDepartmentBuilt(5),  // Secure Storage
        facility.isDepartmentBuilt(6),  // Containment Monitoring
        facility.isDepartmentBuilt(7),  // Intelligence Division
        facility.isDepartmentBuilt(8),  // Advanced Development
        facility.isDepartmentBuilt(9)   // Facility Expansion
    );

    // ================= Total Bonuses =================

    // Combine all facility development bonuses.
    int totalBonus = upgradeBonus + departmentBonus;

    // ================= Final Skill =================

    // Generate the final skill with random talent and
    // enforce the skill boundaries.
    return finalizeSkill(totalBonus);
}
