#include "MissionDatabase.h"

// ============================================================
// MissionDatabase.cpp
// Purpose: Implements the mission catalog and mission access.
// ============================================================

// ===================== Constructor ============================

// ===================== Constructor ============================

MissionDatabase::MissionDatabase()
{
    missions.emplace_back(
        1,
        "Echoes of the Past",
        "Investigate unusual signals recorded near an abandoned research site.",
        "Sector 07",
        2,
        3,
        250,
        40,
        2
    );

    missions.emplace_back(
        2,
        "Silent Observatory",
        "Survey an observatory reporting unexplained astronomical readings.",
        "Northern Ridge",
        2,
        4,
        350,
        60,
        3
    );

    missions.emplace_back(
        3,
        "Lost Research Logs",
        "Recover archived research records from a former Foundation outpost.",
        "Outpost Delta",
        3,
        5,
        500,
        100,
        4
    );
}

// ===================== Mission Access ==========================

std::vector<Mission>& MissionDatabase::getMissions()
{
    return missions;
}

const std::vector<Mission>& MissionDatabase::getMissions() const
{
    return missions;
}

// ===================== Mission Lookup ==========================

Mission* MissionDatabase::getMissionByID(int mission_id)
{
    for (Mission& mission : missions)
    {
        if (mission.getMissionID() == mission_id)
            return &mission;
    }

    return nullptr;
}
