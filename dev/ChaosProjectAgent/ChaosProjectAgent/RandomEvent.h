#pragma once

// ============================================================
// RandomEvent.h
// Purpose: Manages unscheduled facility events and their
//          immediate operational consequences.
// ============================================================

// =================== Forward Declaration ====================

class Facility;

// ===================== Class Declaration ====================

class RandomEvent
{
private:

    // ================= Event Configuration ===================

    // Percentage chance of an event occurring each day.
    static constexpr int EVENT_CHANCE = 10;

    // Total number of possible random events.
    static constexpr int EVENT_COUNT = 10;

public:

    // =================== Event Processing ====================

    // Attempt to trigger a random facility event.
    // Returns true if an event occurred.
    static bool processDailyEvent(Facility& facility);
};
