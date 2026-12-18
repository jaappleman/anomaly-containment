#pragma once

// ============================================================
// StaffSkillGenerator.h
// Purpose: Generates staff skill levels based on facility
//          development, specialization, and random talent.
// ============================================================

// ============== Forward Declaration of Facility =============

class Facility;

// ================= Testing Namespace ========================

namespace Testing
{
    struct TestResults;

    void testStaffSkillGeneration(TestResults& results);
}

// ===================== Class Declaration ====================

class StaffSkillGenerator
{
private:

    // ================= Testing Access ============================

    friend void Testing::testStaffSkillGeneration(
        Testing::TestResults& results
    );

    // ================= Staff Specializations =================

    enum Specialization
    {
        RESEARCHER = 1,
        TECHNICIAN = 2,
        CONTAINMENT_SPECIALIST = 3,
        SECURITY_OFFICER = 4,
        MEDICAL_OFFICER = 5,
        MISSION_SPECIALIST = 6,
        ENGINEER = 7
    };

    // ================= Skill Generation Rules =================

    // Starting talent for a newly recruited staff member.
    static constexpr int BASE_SKILL = 5;

    // Random talent variation.
    static constexpr int MIN_RANDOM_VARIATION = -2;
    static constexpr int MAX_RANDOM_VARIATION = 3;

    // Skill boundaries.
    static constexpr int MIN_SKILL = 1;
    static constexpr int MAX_SKILL = 20;

    // ================= Upgrade Skill Bonuses =================

// Calculate skill bonuses from relevant facility upgrades.
    static int calculateUpgradeBonus(
        int specialization,
        int powerLevel,
        int containmentLevel,
        int structuralLevel,
        int researchLevel
    );

    // ================= Department Skill Bonuses =================

// Calculate skill bonuses from completed facility departments.
    static int calculateDepartmentBonus(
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
        bool facilityExpansion
    );

    // ================= Final Skill Calculation =================

    // Combine base skill, facility bonuses, and random talent.
    static int finalizeSkill(int totalBonus);

public:

    // Generate a staff skill level between 1 and 20.
    static int generateSkill(
        const Facility& facility,
        int specialization
    );
};
