#pragma once

// ============================================================
// StaffIDGenerator.h
// Purpose: Automatically generates unique numerical staff IDs.
//          ID 0 is reserved for AX000 (Appleman).
// ============================================================

class StaffIDGenerator
{
private:

    // Tracks the next personnel ID to assign.
    inline static int nextStaffID = 1;

public:

    // Reserved designation for anomaly AX000 (Appleman).
    static constexpr int AX000_DESIGNATION = 0;

    // Generate and return the next unique numerical staff ID.
    static int generateStaffID()
    {
        return nextStaffID++;
    }

    // Generate a test ID without advancing the gameplay ID counter.
    static int generateTestStaffID()
    {
        static int nextTestID = -1;
        return nextTestID--;
    }

    // Advance the gameplay ID counter beyond a restored staff ID.
    static void synchronizeStaffID(int restored_id)
    {
        if (restored_id >= nextStaffID)
        {
            nextStaffID = restored_id + 1;
        }
    }
};