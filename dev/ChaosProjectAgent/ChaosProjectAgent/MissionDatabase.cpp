
#include "MissionDatabase.h"
#include "DiscoveryTypes.h"

// ============================================================
// MissionDatabase.cpp
// Purpose: Implements the mission catalog and mission access.
// ============================================================

// ===================== Constructor ============================

MissionDatabase::MissionDatabase()
{
    // Mission 1: Echoes of the Past
    missions.emplace_back(
        1,
        "Echoes of the Past",
        "Investigate unusual signals recorded near an abandoned research site.",
        "Sector 07",
        2,
        3,
        250,
        40,
        2,
        DiscoveryRewardConfig{ 75, 40 }
    );

    // Mission 2: Silent Observatory
    missions.emplace_back(
        2,
        "Silent Observatory",
        "Survey an observatory reporting unexplained astronomical readings.",
        "Northern Ridge",
        2,
        4,
        350,
        60,
        3,
        DiscoveryRewardConfig{ 75, 40 }
    );

    // Mission 3: Lost Research Logs
    missions.emplace_back(
        3,
        "Lost Research Logs",
        "Recover archived research records from a former Foundation outpost.",
        "Outpost Delta",
        3,
        5,
        500,
        100,
        4,
        DiscoveryRewardConfig{ 25, 10 }
    );

    // Mission 4: Empty Exhibit
    missions.emplace_back(
        4,
        "Empty Exhibit",
        "Document an exhibit visitors remember seeing, despite its display case being empty.",
        "Meridian Museum",
        1,
        2,
        175,
        25,
        1,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 5: The Hollow Signal
    missions.emplace_back(
        5,
        "The Hollow Signal",
        "Trace an unidentified signal appearing only in decommissioned transit tunnels.",
        "Transit Tunnel 12",
        2,
        3,
        325,
        55,
        2,
        DiscoveryRewardConfig{ 75, 40 }
    );

    // Mission 6: Vault Inventory
    missions.emplace_back(
        6,
        "Vault Inventory",
        "Conduct an inventory of stored objects and reconcile discrepancies between physical items and catalog entries.",
        "Archive Vault 3",
        3,
        3,
        400,
        70,
        2,
        DiscoveryRewardConfig{ 50, 25 }
    );

    // Mission 7: Stillwater
    missions.emplace_back(
        7,
        "Stillwater",
        "Investigate a lake whose surface remains perfectly still regardless of weather or movement nearby.",
        "Lake Huron Site",
        2,
        4,
        375,
        65,
        2,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 8: Glass Horizon
    missions.emplace_back(
        8,
        "Glass Horizon",
        "Investigate unusual light patterns inside a containment chamber and recalibrate its observation equipment.",
        "Containment Site 14",
        3,
        4,
        500,
        90,
        3,
        DiscoveryRewardConfig{ 50, 25 }
    );

    // Mission 9: The Town That Waits
    missions.emplace_back(
        9,
        "The Town That Waits",
        "Survey a town where every clock stopped at the same time, yet its utilities continue operating.",
        "Greywick",
        3,
        5,
        600,
        110,
        3,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 10: Below the Foundation
    missions.emplace_back(
        10,
        "Below the Foundation",
        "Map an underground chamber whose measurements change each time researchers return.",
        "Cavern 19",
        4,
        5,
        650,
        125,
        3,
        DiscoveryRewardConfig{ 75, 40 }
    );

    // Mission 11: Dead Air
    missions.emplace_back(
        11,
        "Dead Air",
        "Restore a relay broadcasting voice recordings from staff who were never assigned to the station.",
        "Relay Station K",
        3,
        4,
        550,
        100,
        3,
        DiscoveryRewardConfig{ 50, 25 }
    );

    // Mission 12: Blackout Protocol
    missions.emplace_back(
        12,
        "Blackout Protocol",
        "Restore critical monitoring systems after a facility-wide outage. System logs show conflicting outage times.",
        "Facility K-9",
        4,
        5,
        750,
        150,
        4,
        DiscoveryRewardConfig{ 0, 0 }
    );

    // Mission 13: Mirage Coordinates
    missions.emplace_back(
        13,
        "Mirage Coordinates",
        "Locate a mobile anomaly using radar readings that indicate several locations simultaneously.",
        "Site Mirage",
        4,
        6,
        800,
        170,
        4,
        DiscoveryRewardConfig{ 100, 50 }
    );

    // Mission 14: Cold Storage
    missions.emplace_back(
        14,
        "Cold Storage",
        "Recover temperature-sensitive anomaly samples from a failing cold storage site.",
        "Arctic Station 06",
        3,
        5,
        700,
        145,
        4,
        DiscoveryRewardConfig{ 75, 40 }
    );

    // Mission 15: Monolith Survey
    missions.emplace_back(
        15,
        "Monolith Survey",
        "Survey an ancient structure that appears to shift position between aerial photographs.",
        "Blackwood Region",
        5,
        6,
        850,
        180,
        4,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 16: The Unwritten Floor
    missions.emplace_back(
        16,
        "The Unwritten Floor",
        "Investigate a floor that appears on building blueprints but cannot be found inside the structure.",
        "Facility Null",
        5,
        7,
        1000,
        220,
        5,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 17: Abyssal Record
    missions.emplace_back(
        17,
        "Abyssal Record",
        "Retrieve survey data from a deepwater research site whose instruments continue transmitting.",
        "Deepwater Site 3",
        5,
        7,
        1050,
        240,
        5,
        DiscoveryRewardConfig{ 50, 25 }
    );

    // Mission 18: Beyond the Meridian
    missions.emplace_back(
        18,
        "Beyond the Meridian",
        "Investigate a remote zone where navigation instruments disagree on the facility's location.",
        "Meridian Zone",
        6,
        8,
        1200,
        260,
        5,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 19: Last Known Index
    missions.emplace_back(
        19,
        "Last Known Index",
        "Recover the final catalog from an archive whose records describe missing Foundation personnel and locations.",
        "Archive Omega",
        6,
        8,
        1300,
        300,
        5,
        DiscoveryRewardConfig{ 75, 40 }
    );

    // Mission 20: Quiet Perimeter
    missions.emplace_back(
        20,
        "Quiet Perimeter",
        "Conduct a routine perimeter survey after automated sensors begin reporting unexplained discrepancies.",
        "Northwood Station",
        2,
        2,
        200,
        30,
        1,
        DiscoveryRewardConfig{ 25, 10 }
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
