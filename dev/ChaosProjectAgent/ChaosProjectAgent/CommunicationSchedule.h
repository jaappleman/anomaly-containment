#pragma once

// ============================================================
// CommunicationSchedule.h
// Purpose: Defines shared anomaly communication schedules
//          and narrative transmission prerequisites.
// ============================================================

namespace CommunicationSchedule
{
    // Defines the requirements for a scheduled transmission.
    struct TransmissionRule
    {
        int messageID;
        int earliestDay;
        int prerequisiteMessageID;
        bool requiresAsphodel;
    };

    // A prerequisite ID of zero indicates that no previous
    // transmission must be read.

    // ================= AX000: Appleman =================

    inline constexpr TransmissionRule applemanRules[] =
    {
        { 1,  2, 0, false },
        { 2,  5, 1, false },
        { 3, 10, 2, false },
        { 5, 15, 3, false },
        { 6, 20, 5, false },
        { 7, 25, 6, false },
        { 8, 30, 7, false },
        { 9, 35, 8, false }
    };

    // ================= AX008: Asphodel =================

    inline constexpr TransmissionRule asphodelRules[] =
    {
        { 4,  1,  0, true },
        { 10,  7,  4, true },
        { 11, 12, 10, true },
        { 12, 17, 11, true },
        { 13, 22, 12, true },
        { 14, 27, 13, true },
        { 15, 32, 14, true },
        { 16, 40, 15, true }
    };
}
