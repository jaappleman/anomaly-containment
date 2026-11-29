#pragma once

// ============================================================
// MissionDatabase.h
// Purpose: Stores and manages the game's mission catalog.
// ============================================================

// ======================== Includes ==========================

#include <vector>
#include "Mission.h"

// ===================== Class Declaration ====================

class MissionDatabase
{
private:
    // ================== Mission Catalog ====================

    std::vector<Mission> missions;

public:
    // ===================== Constructor ======================

    MissionDatabase();

    // ===================== Mission Access ===================

    std::vector<Mission>& getMissions();
    const std::vector<Mission>& getMissions() const;

    // ===================== Mission Lookup ====================

    Mission* getMissionByID(int mission_id);
};