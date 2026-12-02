

#pragma once


#pragma once

// ============================================================
// ContainmentSpecialist.h
// Purpose: Defines the ContainmentSpecialist class, which
//          specializes in stabilizing contained anomalies.
// ============================================================

// ======================== Includes ==========================

#include "Staff.h"

// ================= Forward Declarations ====================

class Facility;

// ===================== Class Declaration ====================

class ContainmentSpecialist : public Staff
{
public:
    // ===================== Constructor ======================

    ContainmentSpecialist(
        std::string staff_name,
        int hiring_cost,
        int skill_level,
        bool is_test_staff = false
    );

    // Return the employee's specialization.
    std::string getStaffType() const override
    {
        return "Containment Specialist";
    }

    // ===================== Staff Duties =====================

    void performDuty() override;

    // ================= Anomaly Management ====================

    void stabilizeAnomaly(Facility& facility, int anomaly_id);
};




