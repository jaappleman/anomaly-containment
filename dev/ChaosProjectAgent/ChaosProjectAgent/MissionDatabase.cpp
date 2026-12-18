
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

    // ========================================================
//             ROUTINE FOUNDATION OPERATIONS
// ========================================================

// Mission 21: Routine Inspection
    missions.emplace_back(
        21,
        "Routine Inspection",
        "Inspect a remote Foundation storage facility following discrepancies in its maintenance records.",
        "Storage Annex 12",
        1,
        2,
        200,
        30,
        1,
        DiscoveryRewardConfig{ 0, 0 }
    );

    // Mission 22: Unclaimed Inventory
    missions.emplace_back(
        22,
        "Unclaimed Inventory",
        "Identify undocumented objects appearing in a recently audited Foundation warehouse.",
        "Warehouse Sigma",
        2,
        3,
        300,
        50,
        2,
        DiscoveryRewardConfig{ 75, 40 }
    );

    // Mission 23: Scheduled Maintenance
    missions.emplace_back(
        23,
        "Scheduled Maintenance",
        "Restore monitoring equipment at an isolated Foundation observation station.",
        "Observation Post 17",
        2,
        3,
        350,
        45,
        1,
        DiscoveryRewardConfig{ 0, 0 }
    );

    // Mission 24: The Additional Shipment
    missions.emplace_back(
        24,
        "The Additional Shipment",
        "Investigate a shipment containing more containers than its original manifest permits.",
        "Distribution Center 04",
        2,
        3,
        325,
        60,
        2,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 25: Administrative Discrepancy
    missions.emplace_back(
        25,
        "Administrative Discrepancy",
        "Reconcile personnel records submitted by a Foundation office that officially closed years ago.",
        "Administrative Annex C",
        2,
        4,
        400,
        80,
        2,
        DiscoveryRewardConfig{ 50, 25 }
    );

    // Mission 26: Replacement Components
    missions.emplace_back(
        26,
        "Replacement Components",
        "Recover specialized monitoring components from a decommissioned engineering station.",
        "Engineering Depot 08",
        2,
        3,
        450,
        40,
        1,
        DiscoveryRewardConfig{ 0, 0 }
    );

    // Mission 27: The Unclaimed Parcel
    missions.emplace_back(
        27,
        "The Unclaimed Parcel",
        "Examine a parcel that repeatedly returns to the Foundation mailroom regardless of its destination.",
        "Postal Annex 03",
        1,
        2,
        225,
        45,
        1,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 28: Interrupted Transmission
    missions.emplace_back(
        28,
        "Interrupted Transmission",
        "Investigate an observation station transmitting incomplete reports in an unfamiliar sequence.",
        "Relay Station M",
        3,
        4,
        500,
        90,
        3,
        DiscoveryRewardConfig{ 75, 40 }
    );

    // Mission 29: Department of Nowhere
    missions.emplace_back(
        29,
        "Department of Nowhere",
        "Investigate departmental correspondence originating from an office absent from Foundation records.",
        "Administrative Sector 09",
        3,
        4,
        550,
        100,
        3,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 30: Quarterly Recovery
    missions.emplace_back(
        30,
        "Quarterly Recovery",
        "Retrieve archived research materials and surplus equipment from a closed Foundation branch.",
        "Regional Depot 21",
        3,
        4,
        600,
        120,
        2,
        DiscoveryRewardConfig{ 25, 10 }
    );

    // ========================================================
    //              UNEXPLAINED CIVILIAN REPORTS
    // ========================================================

    // Mission 31: The Empty Platform
    missions.emplace_back(
        31,
        "The Empty Platform",
        "Investigate reports of passengers waiting at a railway platform removed from service decades ago.",
        "Ashford Station",
        2,
        3,
        350,
        65,
        2,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 32: The Midnight Broadcast
    missions.emplace_back(
        32,
        "The Midnight Broadcast",
        "Trace a radio program that accurately describes events scheduled for the following morning.",
        "Briar County",
        2,
        4,
        425,
        85,
        2,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 33: Unoccupied Residence
    missions.emplace_back(
        33,
        "Unoccupied Residence",
        "Examine reports of household activity inside a residence without registered occupants.",
        "Hollow Creek",
        2,
        3,
        375,
        70,
        2,
        DiscoveryRewardConfig{ 75, 40 }
    );

    // Mission 34: The Missing Address
    missions.emplace_back(
        34,
        "The Missing Address",
        "Locate a residential address appearing on delivery records but absent from municipal maps.",
        "Westbridge Township",
        3,
        4,
        500,
        95,
        3,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 35: False Alarm
    missions.emplace_back(
        35,
        "False Alarm",
        "Determine whether repeated reports of unusual street lighting have an ordinary explanation.",
        "Millstone District",
        1,
        2,
        200,
        35,
        1,
        DiscoveryRewardConfig{ 25, 10 }
    );

    // Mission 36: The Returning Photograph
    missions.emplace_back(
        36,
        "The Returning Photograph",
        "Recover a photograph that reappears in unrelated family albums after being removed.",
        "Elmwood Borough",
        2,
        3,
        400,
        75,
        2,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 37: The Second Lighthouse
    missions.emplace_back(
        37,
        "The Second Lighthouse",
        "Investigate reports of a second lighthouse appearing offshore during periods of dense fog.",
        "Cape Marrow",
        3,
        5,
        650,
        120,
        3,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 38: Unscheduled Arrival
    missions.emplace_back(
        38,
        "Unscheduled Arrival",
        "Document a passenger train appearing on railway schedules without a registered route.",
        "Northgate Terminal",
        3,
        4,
        550,
        100,
        3,
        DiscoveryRewardConfig{ 100, 50 }
    );

    // Mission 39: The Forgotten Festival
    missions.emplace_back(
        39,
        "The Forgotten Festival",
        "Investigate a community celebration remembered by residents but absent from historical records.",
        "Bellweather Village",
        3,
        5,
        625,
        130,
        3,
        DiscoveryRewardConfig{ 75, 40 }
    );

    // Mission 40: A Town Without Tomorrow
    missions.emplace_back(
        40,
        "A Town Without Tomorrow",
        "Investigate a township where newspapers, calendars, and public notices never display future dates.",
        "Ravenhurst",
        4,
        6,
        800,
        175,
        4,
        DiscoveryRewardConfig{ 100, 50 }
    );

    // ========================================================
//             ABANDONED RESEARCH FACILITIES
// ========================================================

// Mission 41: Residual Activity
    missions.emplace_back(
        41,
        "Residual Activity",
        "Investigate equipment operating inside a research facility disconnected from its power supply.",
        "Research Annex 14",
        2,
        3,
        400,
        80,
        2,
        DiscoveryRewardConfig{ 75, 40 }
    );

    // Mission 42: The Last Experiment
    missions.emplace_back(
        42,
        "The Last Experiment",
        "Recover experimental records from a laboratory whose final experiment remains marked as ongoing.",
        "Laboratory Epsilon",
        3,
        5,
        650,
        150,
        3,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 43: Dormant Systems
    missions.emplace_back(
        43,
        "Dormant Systems",
        "Assess the condition of monitoring equipment at a decommissioned research complex.",
        "Research Complex 22",
        2,
        3,
        450,
        65,
        2,
        DiscoveryRewardConfig{ 0, 0 }
    );

    // Mission 44: The Occupied Laboratory
    missions.emplace_back(
        44,
        "The Occupied Laboratory",
        "Investigate laboratory instruments recording the presence of researchers inside an empty facility.",
        "Laboratory Kappa",
        3,
        4,
        550,
        110,
        3,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 45: Forgotten Annex
    missions.emplace_back(
        45,
        "Forgotten Annex",
        "Survey a research annex omitted from every subsequent revision of the Foundation directory.",
        "Annex R-19",
        3,
        5,
        700,
        140,
        3,
        DiscoveryRewardConfig{ 75, 40 }
    );

    // Mission 46: The Unfinished Report
    missions.emplace_back(
        46,
        "The Unfinished Report",
        "Retrieve a research report that continues generating new observations without an identified author.",
        "Documentation Center 06",
        2,
        4,
        500,
        125,
        2,
        DiscoveryRewardConfig{ 75, 40 }
    );

    // Mission 47: Archive Reclamation
    missions.emplace_back(
        47,
        "Archive Reclamation",
        "Recover historical research materials from a recently rediscovered Foundation archive.",
        "Archive Theta",
        3,
        4,
        650,
        160,
        3,
        DiscoveryRewardConfig{ 25, 10 }
    );

    // Mission 48: The Second Shift
    missions.emplace_back(
        48,
        "The Second Shift",
        "Investigate attendance records generated nightly at a facility without assigned personnel.",
        "Facility Vesper",
        3,
        5,
        700,
        145,
        3,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 49: Experimental Continuation
    missions.emplace_back(
        49,
        "Experimental Continuation",
        "Examine a sealed laboratory producing research results dated beyond its official closure.",
        "Experimental Site 31",
        4,
        6,
        950,
        210,
        4,
        DiscoveryRewardConfig{ 100, 50 }
    );

    // Mission 50: Return to Sector Zero
    missions.emplace_back(
        50,
        "Return to Sector Zero",
        "Survey an early Foundation research site whose original purpose is absent from surviving records.",
        "Sector Zero",
        5,
        7,
        1200,
        275,
        5,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // ========================================================
    //               ENVIRONMENTAL PHENOMENA
    // ========================================================

    // Mission 51: The Impossible Weather Report
    missions.emplace_back(
        51,
        "The Impossible Weather Report",
        "Investigate weather readings describing atmospheric conditions that have never been observed.",
        "Weather Station 09",
        2,
        3,
        375,
        80,
        2,
        DiscoveryRewardConfig{ 75, 40 }
    );

    // Mission 52: Persistent Twilight
    missions.emplace_back(
        52,
        "Persistent Twilight",
        "Survey a valley where the apparent position of the sun remains unchanged throughout the day.",
        "Duskfall Valley",
        3,
        5,
        650,
        145,
        3,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 53: The Silent Forest
    missions.emplace_back(
        53,
        "The Silent Forest",
        "Investigate a woodland where environmental sounds cease whenever recording equipment is activated.",
        "Ashenwood Forest",
        2,
        4,
        450,
        95,
        2,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 54: Atmospheric Survey
    missions.emplace_back(
        54,
        "Atmospheric Survey",
        "Collect atmospheric measurements following unusual readings from regional monitoring stations.",
        "Highland Survey Zone",
        2,
        3,
        350,
        75,
        1,
        DiscoveryRewardConfig{ 25, 10 }
    );

    // Mission 55: The Wandering Shore
    missions.emplace_back(
        55,
        "The Wandering Shore",
        "Document a coastline whose geographical position changes between successive surveys.",
        "Palewater Coast",
        3,
        5,
        700,
        150,
        3,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 56: Inverted Rainfall
    missions.emplace_back(
        56,
        "Inverted Rainfall",
        "Investigate precipitation observed rising from the ground into stationary cloud formations.",
        "Cinder Plains",
        3,
        4,
        600,
        125,
        3,
        DiscoveryRewardConfig{ 75, 40 }
    );

    // Mission 57: The Unseasonal Bloom
    missions.emplace_back(
        57,
        "The Unseasonal Bloom",
        "Examine vegetation displaying identical growth patterns despite differences in species and climate.",
        "Verdant Basin",
        2,
        4,
        450,
        100,
        2,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 58: The Stationary Storm
    missions.emplace_back(
        58,
        "The Stationary Storm",
        "Survey a storm system that remains confined to the same geographical boundary.",
        "Tempest Region",
        4,
        6,
        900,
        200,
        4,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 59: Geological Reconciliation
    missions.emplace_back(
        59,
        "Geological Reconciliation",
        "Compare geological samples with historical records following discrepancies in regional surveys.",
        "Bedrock Survey 12",
        3,
        4,
        550,
        140,
        2,
        DiscoveryRewardConfig{ 50, 25 }
    );

    // Mission 60: The Horizon That Moves
    missions.emplace_back(
        60,
        "The Horizon That Moves",
        "Investigate a remote landscape where the horizon approaches observers who remain stationary.",
        "Far Meridian Basin",
        5,
        7,
        1150,
        260,
        5,
        DiscoveryRewardConfig{ 100, 50 }
    );

    // ========================================================
//                ANOMALOUS OBJECT RECOVERY
// ========================================================

// Mission 61: The Unmarked Crate
    missions.emplace_back(
        61,
        "The Unmarked Crate",
        "Examine a shipping crate whose recorded weight changes whenever its contents are documented.",
        "Freight Terminal 16",
        2,
        3,
        375,
        75,
        2,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 62: Borrowed Time
    missions.emplace_back(
        62,
        "Borrowed Time",
        "Recover a collection of clocks displaying the remaining duration of unrelated events.",
        "Antiquities Repository",
        3,
        4,
        550,
        125,
        3,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 63: The Unclaimed Collection
    missions.emplace_back(
        63,
        "The Unclaimed Collection",
        "Catalog objects donated to a museum by individuals absent from all public records.",
        "Museum Annex 08",
        2,
        3,
        400,
        85,
        2,
        DiscoveryRewardConfig{ 75, 40 }
    );

    // Mission 64: Material Recovery
    missions.emplace_back(
        64,
        "Material Recovery",
        "Retrieve surplus research materials from a former Foundation testing warehouse.",
        "Materials Depot 19",
        2,
        3,
        450,
        65,
        1,
        DiscoveryRewardConfig{ 0, 0 }
    );

    // Mission 65: The Impossible Compass
    missions.emplace_back(
        65,
        "The Impossible Compass",
        "Recover a navigational instrument that consistently points toward an unidentified moving location.",
        "Survey Outpost 11",
        3,
        4,
        600,
        130,
        3,
        DiscoveryRewardConfig{ 100, 50 }
    );

    // Mission 66: Correspondence Pending
    missions.emplace_back(
        66,
        "Correspondence Pending",
        "Investigate a typewriter producing replies to letters that have not yet been written.",
        "Postal Archive 07",
        2,
        4,
        475,
        100,
        2,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 67: The Duplicate Collection
    missions.emplace_back(
        67,
        "The Duplicate Collection",
        "Investigate identical artifacts recovered from archaeological sites separated by thousands of kilometers.",
        "Archaeological Repository 3",
        4,
        5,
        800,
        180,
        4,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 68: The Unfinished Portrait
    missions.emplace_back(
        68,
        "The Unfinished Portrait",
        "Examine a painting that acquires additional details whenever its exhibition room is unoccupied.",
        "Gallery Meridian",
        2,
        3,
        425,
        90,
        2,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 69: The Instrument of Silence
    missions.emplace_back(
        69,
        "The Instrument of Silence",
        "Recover a musical instrument whose performances remove corresponding sounds from nearby recordings.",
        "Acoustic Research Site 04",
        4,
        6,
        900,
        200,
        4,
        DiscoveryRewardConfig{ 100, 50 }
    );

    // Mission 70: Provenance Unknown
    missions.emplace_back(
        70,
        "Provenance Unknown",
        "Investigate a collection of artifacts bearing Foundation identification numbers that have never been issued.",
        "Restricted Repository 16",
        5,
        7,
        1200,
        280,
        5,
        DiscoveryRewardConfig{ 100, 50 }
    );

    // ========================================================
    //               ARCHITECTURAL IRREGULARITIES
    // ========================================================

    // Mission 71: The Additional Room
    missions.emplace_back(
        71,
        "The Additional Room",
        "Survey an office building containing one more room than its exterior dimensions permit.",
        "Caldwell Office Complex",
        2,
        3,
        400,
        80,
        2,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 72: Structural Assessment
    missions.emplace_back(
        72,
        "Structural Assessment",
        "Conduct a structural survey following discrepancies between historical and current building measurements.",
        "Engineering Annex 05",
        2,
        3,
        350,
        70,
        1,
        DiscoveryRewardConfig{ 25, 10 }
    );

    // Mission 73: The Endless Landing
    missions.emplace_back(
        73,
        "The Endless Landing",
        "Investigate a staircase that repeatedly returns ascending personnel to the same landing.",
        "Harrowgate Tower",
        3,
        4,
        600,
        130,
        3,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 74: Windows Without Rooms
    missions.emplace_back(
        74,
        "Windows Without Rooms",
        "Examine illuminated windows visible on the exterior of a building without corresponding interior rooms.",
        "Residential Block 18",
        3,
        4,
        550,
        115,
        3,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 75: The Missing Foundation
    missions.emplace_back(
        75,
        "The Missing Foundation",
        "Survey a structure that remains stationary despite the unexplained absence of its supporting foundations.",
        "Construction Site 42",
        3,
        5,
        700,
        150,
        3,
        DiscoveryRewardConfig{ 75, 40 }
    );

    // Mission 76: Blueprint Reconciliation
    missions.emplace_back(
        76,
        "Blueprint Reconciliation",
        "Recover architectural records from a Foundation complex undergoing undocumented structural changes.",
        "Planning Archive 12",
        2,
        4,
        500,
        120,
        2,
        DiscoveryRewardConfig{ 50, 25 }
    );

    // Mission 77: The Interior Courtyard
    missions.emplace_back(
        77,
        "The Interior Courtyard",
        "Investigate an open courtyard displaying a night sky beneath several occupied building floors.",
        "Atrium Complex 09",
        4,
        5,
        850,
        185,
        4,
        DiscoveryRewardConfig{ 100, 50 }
    );

    // Mission 78: Unregistered Sublevel
    missions.emplace_back(
        78,
        "Unregistered Sublevel",
        "Survey an underground floor appearing on elevator displays but absent from construction records.",
        "Facility Bastion",
        4,
        6,
        950,
        210,
        4,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 79: The Building That Remembers
    missions.emplace_back(
        79,
        "The Building That Remembers",
        "Document a structure whose interior periodically reproduces rooms demolished during previous renovations.",
        "Old Directorate Hall",
        5,
        7,
        1150,
        260,
        5,
        DiscoveryRewardConfig{ 100, 50 }
    );

    // Mission 80: Architecture of Absence
    missions.emplace_back(
        80,
        "Architecture of Absence",
        "Investigate a building whose internal spaces remain accessible despite its disappearance from the surrounding landscape.",
        "Spatial Survey Zone 27",
        6,
        8,
        1350,
        310,
        5,
        DiscoveryRewardConfig{ 100, 50 }
    );

    // ========================================================
//                  SCIENTIFIC EXPEDITIONS
// ========================================================

// Mission 81: The Unrecorded Species
    missions.emplace_back(
        81,
        "The Unrecorded Species",
        "Investigate biological samples displaying characteristics absent from established taxonomic records.",
        "Biological Survey Site 12",
        2,
        4,
        450,
        110,
        2,
        DiscoveryRewardConfig{ 75, 40 }
    );

    // Mission 82: Geological Echo
    missions.emplace_back(
        82,
        "Geological Echo",
        "Examine mineral formations reproducing acoustic recordings from previous geological expeditions.",
        "Excavation Site 34",
        3,
        4,
        600,
        145,
        3,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 83: The Unchanging Specimen
    missions.emplace_back(
        83,
        "The Unchanging Specimen",
        "Recover a biological specimen exhibiting no measurable deterioration since its original discovery.",
        "Preservation Station 07",
        3,
        5,
        700,
        165,
        3,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 84: Research Exchange
    missions.emplace_back(
        84,
        "Research Exchange",
        "Collect experimental findings and calibration records from an affiliated research institution.",
        "Research Institute Helix",
        2,
        3,
        400,
        150,
        1,
        DiscoveryRewardConfig{ 0, 0 }
    );

    // Mission 85: The Inconsistent Constant
    missions.emplace_back(
        85,
        "The Inconsistent Constant",
        "Investigate experimental measurements suggesting localized variations in fundamental physical constants.",
        "Physics Laboratory 16",
        4,
        6,
        950,
        250,
        4,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 86: Beneath the Ice
    missions.emplace_back(
        86,
        "Beneath the Ice",
        "Survey geometric formations detected beneath an ancient ice sheet by geological instruments.",
        "Polar Research Station 11",
        4,
        6,
        1000,
        240,
        4,
        DiscoveryRewardConfig{ 100, 50 }
    );

    // Mission 87: The Impossible Fossil
    missions.emplace_back(
        87,
        "The Impossible Fossil",
        "Examine fossilized objects resembling contemporary equipment within prehistoric geological strata.",
        "Paleontological Site 28",
        3,
        5,
        750,
        190,
        3,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 88: Negative Resonance
    missions.emplace_back(
        88,
        "Negative Resonance",
        "Investigate instruments recording vibrations before their corresponding physical disturbances occur.",
        "Resonance Laboratory 03",
        4,
        5,
        850,
        225,
        4,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 89: The Unmapped Constellation
    missions.emplace_back(
        89,
        "The Unmapped Constellation",
        "Document a stellar formation visible through several telescopes but absent from astronomical databases.",
        "Observatory Aster",
        5,
        7,
        1200,
        320,
        5,
        DiscoveryRewardConfig{ 100, 50 }
    );

    // Mission 90: Beyond Measurement
    missions.emplace_back(
        90,
        "Beyond Measurement",
        "Investigate a region where independent scientific instruments consistently produce incompatible results.",
        "Research Zone Parallax",
        6,
        8,
        1450,
        350,
        5,
        DiscoveryRewardConfig{ 100, 50 }
    );

    // ========================================================
    //              HIGH-PRIORITY INVESTIGATIONS
    // ========================================================

    // Mission 91: Emergency Reassessment
    missions.emplace_back(
        91,
        "Emergency Reassessment",
        "Review containment assessments following unexplained changes in regional monitoring reports.",
        "Containment Annex 24",
        3,
        4,
        650,
        130,
        3,
        DiscoveryRewardConfig{ 50, 25 }
    );

    // Mission 92: The Missing Expedition
    missions.emplace_back(
        92,
        "The Missing Expedition",
        "Investigate an expedition whose automated reports continue despite the absence of its personnel.",
        "Expedition Zone 18",
        4,
        6,
        1000,
        230,
        4,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 93: Conflicting Evidence
    missions.emplace_back(
        93,
        "Conflicting Evidence",
        "Recover independent research records describing mutually exclusive versions of the same event.",
        "Evidence Repository 09",
        3,
        5,
        800,
        200,
        3,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 94: The Absent Landmark
    missions.emplace_back(
        94,
        "The Absent Landmark",
        "Investigate a monument that remains visible in reflections after disappearing from its original location.",
        "Memorial District 06",
        4,
        5,
        900,
        215,
        4,
        DiscoveryRewardConfig{ 100, 50 }
    );

    // Mission 95: Operational Recovery
    missions.emplace_back(
        95,
        "Operational Recovery",
        "Restore communications and recover valuable research records from an isolated Foundation installation.",
        "Operations Site Atlas",
        4,
        5,
        1100,
        200,
        3,
        DiscoveryRewardConfig{ 25, 10 }
    );

    // Mission 96: The Persistent Coordinate
    missions.emplace_back(
        96,
        "The Persistent Coordinate",
        "Investigate a geographical coordinate appearing in unrelated Foundation research records.",
        "Survey Region 61",
        4,
        6,
        1050,
        250,
        4,
        DiscoveryRewardConfig{ 100, 50 }
    );

    // Mission 97: The Unobserved Event
    missions.emplace_back(
        97,
        "The Unobserved Event",
        "Examine environmental changes attributed to an event that no recording device successfully captured.",
        "Observation Zone 43",
        5,
        7,
        1250,
        300,
        5,
        DiscoveryRewardConfig{ 90, 50 }
    );

    // Mission 98: The Second Survey
    missions.emplace_back(
        98,
        "The Second Survey",
        "Repeat a Foundation survey whose original findings contradict the continued existence of the survey site.",
        "Survey Sector Oblivion",
        5,
        7,
        1350,
        325,
        5,
        DiscoveryRewardConfig{ 100, 50 }
    );

    // Mission 99: Unresolved Classification
    missions.emplace_back(
        99,
        "Unresolved Classification",
        "Investigate a collection of phenomena that repeatedly invalidate their assigned anomaly classifications.",
        "Classification Site 01",
        6,
        8,
        1500,
        375,
        5,
        DiscoveryRewardConfig{ 100, 50 }
    );

    // Mission 100: Beyond the Perimeter
    missions.emplace_back(
        100,
        "Beyond the Perimeter",
        "Investigate a remote region where Foundation instruments detect the boundaries of an unidentified structure.",
        "Expedition Zone Terminus",
        6,
        8,
        1750,
        450,
        5,
        DiscoveryRewardConfig{ 100, 50 }
    );

    // ========================================================
//                   SIGNAL INTELLIGENCE
// ========================================================

// Mission 101: The Ninth Frequency
    missions.emplace_back(
        101,
        "The Ninth Frequency",
        "Investigate a transmission broadcasting research observations that have not yet occurred.",
        "Intelligence Relay IX",
        3,
        4,
        850,
        175,
        3,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 102: Dead Air Protocol
    missions.emplace_back(
        102,
        "Dead Air Protocol",
        "Analyze a silent transmission containing measurable information despite the absence of a detectable signal.",
        "Listening Station 04",
        3,
        4,
        900,
        200,
        3,
        DiscoveryRewardConfig{ 80, 50 },
        MissionType::Intelligence
    );

    // Mission 103: The Unspoken Message
    missions.emplace_back(
        103,
        "The Unspoken Message",
        "Examine recordings containing responses to questions that were never asked.",
        "Communications Archive 17",
        3,
        5,
        1000,
        225,
        3,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 104: Carrier Unknown
    missions.emplace_back(
        104,
        "Carrier Unknown",
        "Identify the origin of a transmission detected simultaneously by disconnected receivers.",
        "Signal Observatory Lambda",
        4,
        5,
        1150,
        250,
        4,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 105: The Listening Array
    missions.emplace_back(
        105,
        "The Listening Array",
        "Investigate an antenna array that produces recordings of its own future maintenance inspections.",
        "Array Station 22",
        3,
        4,
        950,
        210,
        3,
        DiscoveryRewardConfig{ 80, 50 },
        MissionType::Intelligence
    );

    // Mission 106: Signal Without Origin
    missions.emplace_back(
        106,
        "Signal Without Origin",
        "Examine a recurring transmission whose apparent source remains inside every receiver used to detect it.",
        "Signal Research Site 06",
        4,
        6,
        1350,
        300,
        4,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 107: The Silent Channel
    missions.emplace_back(
        107,
        "The Silent Channel",
        "Investigate a communications channel that removes specific words from unrelated archived recordings.",
        "Relay Complex Vesper",
        3,
        5,
        1050,
        240,
        3,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 108: Unauthorized Broadcast
    missions.emplace_back(
        108,
        "Unauthorized Broadcast",
        "Analyze Foundation announcements transmitted by a station absent from the communications registry.",
        "Intelligence Sector 14",
        4,
        5,
        1200,
        275,
        4,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 109: The Final Transmission
    missions.emplace_back(
        109,
        "The Final Transmission",
        "Recover a transmission repeatedly identified as the last message issued by an operational research station.",
        "Listening Post Omega",
        5,
        7,
        1700,
        400,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 110: Beyond the Spectrum
    missions.emplace_back(
        110,
        "Beyond the Spectrum",
        "Investigate information appearing across instruments that share no common detection mechanism.",
        "Spectrum Research Complex",
        5,
        7,
        1800,
        425,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // ========================================================
    //                 HISTORICAL DISCREPANCIES
    // ========================================================

    // Mission 111: The Unwritten Century
    missions.emplace_back(
        111,
        "The Unwritten Century",
        "Examine historical records describing a century absent from every recognized calendar.",
        "Historical Archive 09",
        3,
        5,
        1000,
        250,
        3,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 112: Archive of Absence
    missions.emplace_back(
        112,
        "Archive of Absence",
        "Investigate an archive containing detailed references to documents that have never existed.",
        "Archive Annex Null",
        3,
        4,
        900,
        225,
        3,
        DiscoveryRewardConfig{ 80, 50 },
        MissionType::Intelligence
    );

    // Mission 113: The Missing Decade
    missions.emplace_back(
        113,
        "The Missing Decade",
        "Reconcile regional historical records that omit the same ten-year period without explanation.",
        "Historical Repository 31",
        4,
        6,
        1300,
        325,
        4,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 114: Before the Foundation
    missions.emplace_back(
        114,
        "Before the Foundation",
        "Examine documents bearing Foundation insignia dated before its earliest recognized establishment.",
        "Heritage Repository 01",
        4,
        6,
        1450,
        350,
        4,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 115: The Duplicate Historian
    missions.emplace_back(
        115,
        "The Duplicate Historian",
        "Investigate identical historical accounts attributed to authors separated by several centuries.",
        "Scholarly Archive 18",
        3,
        5,
        1100,
        275,
        3,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 116: Revision Pending
    missions.emplace_back(
        116,
        "Revision Pending",
        "Document historical records undergoing spontaneous revisions while remaining under observation.",
        "Documentation Vault 27",
        4,
        5,
        1250,
        300,
        4,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 117: The Forgotten Directorate
    missions.emplace_back(
        117,
        "The Forgotten Directorate",
        "Investigate references to a former Foundation directorate absent from its organizational history.",
        "Administrative Archive 02",
        4,
        6,
        1500,
        375,
        4,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 118: Historical Reconciliation
    missions.emplace_back(
        118,
        "Historical Reconciliation",
        "Compare contradictory historical accounts recovered from independently maintained Foundation archives.",
        "Records Complex 16",
        3,
        4,
        950,
        260,
        3,
        DiscoveryRewardConfig{ 75, 40 },
        MissionType::Intelligence
    );

    // Mission 119: The First Revision
    missions.emplace_back(
        119,
        "The First Revision",
        "Recover the earliest version of a historical record that appears to have rewritten its own origin.",
        "Chronicle Vault 04",
        5,
        7,
        1850,
        450,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 120: History Without Witnesses
    missions.emplace_back(
        120,
        "History Without Witnesses",
        "Investigate a documented historical event for which no contemporary witnesses can be identified.",
        "Historical Research Zone 07",
        5,
        8,
        2000,
        500,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // ========================================================
    //                  SPATIAL INVESTIGATIONS
    // ========================================================

    // Mission 121: The Unmapped District
    missions.emplace_back(
        121,
        "The Unmapped District",
        "Survey an urban district visible from surrounding buildings but absent from every municipal map.",
        "District Obscura",
        3,
        5,
        1100,
        250,
        3,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 122: Coordinates of Nowhere
    missions.emplace_back(
        122,
        "Coordinates of Nowhere",
        "Investigate coordinates that remain mathematically valid but correspond to no identifiable location.",
        "Geospatial Research Site 13",
        4,
        5,
        1250,
        300,
        4,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 123: The Interior Distance
    missions.emplace_back(
        123,
        "The Interior Distance",
        "Examine a research complex whose internal distances increase without changes to its external dimensions.",
        "Spatial Complex 08",
        4,
        6,
        1400,
        325,
        4,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 124: The Displaced Landmark
    missions.emplace_back(
        124,
        "The Displaced Landmark",
        "Investigate a landmark recorded at several geographically incompatible locations on the same date.",
        "Survey Region 84",
        3,
        5,
        1150,
        275,
        3,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 125: The Impossible Boundary
    missions.emplace_back(
        125,
        "The Impossible Boundary",
        "Survey a geographical boundary whose enclosed area cannot be reconciled with its measured perimeter.",
        "Spatial Research Zone 19",
        5,
        7,
        1750,
        425,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 126: The Vanishing Interval
    missions.emplace_back(
        126,
        "The Vanishing Interval",
        "Investigate a geographical region where the distance between fixed landmarks periodically disappears.",
        "Spatial Survey Sector 32",
        4,
        5,
        1350,
        325,
        4,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 127: Exterior Unknown
    missions.emplace_back(
        127,
        "Exterior Unknown",
        "Survey a structure accessible from several locations despite having no identifiable exterior.",
        "Spatial Annex 41",
        4,
        6,
        1500,
        350,
        4,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 128: The Recursive Corridor
    missions.emplace_back(
        128,
        "The Recursive Corridor",
        "Document a passage containing progressively smaller reproductions of its own architecture.",
        "Research Complex Recursion",
        3,
        5,
        1200,
        275,
        3,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 129: Cartography of Absence
    missions.emplace_back(
        129,
        "Cartography of Absence",
        "Examine maps depicting geographical regions that disappear when their boundaries are measured.",
        "Cartographic Institute 06",
        5,
        7,
        1850,
        450,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 130: The Uncontained Distance
    missions.emplace_back(
        130,
        "The Uncontained Distance",
        "Investigate a spatial phenomenon whose measured dimensions exceed those of its surrounding environment.",
        "Spatial Research Zone Infinity",
        6,
        8,
        2200,
        525,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // ========================================================
    //                  TEMPORAL IRREGULARITIES
    // ========================================================

    // Mission 131: Yesterday Pending
    missions.emplace_back(
        131,
        "Yesterday Pending",
        "Investigate instruments recording the previous day as an event that has not yet occurred.",
        "Temporal Observatory 12",
        3,
        4,
        1000,
        250,
        3,
        DiscoveryRewardConfig{ 80, 50 },
        MissionType::Intelligence
    );

    // Mission 132: The Thirteenth Hour
    missions.emplace_back(
        132,
        "The Thirteenth Hour",
        "Examine synchronized clocks displaying an additional hour absent from surrounding timekeeping systems.",
        "Chronometric Station 13",
        3,
        5,
        1150,
        275,
        3,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 133: Chronological Disagreement
    missions.emplace_back(
        133,
        "Chronological Disagreement",
        "Compare independent recordings that document identical events occurring in incompatible chronological orders.",
        "Temporal Archive 24",
        4,
        5,
        1300,
        325,
        4,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 134: The Unfinished Minute
    missions.emplace_back(
        134,
        "The Unfinished Minute",
        "Investigate a laboratory clock that has remained within the same minute for several years.",
        "Chronometric Laboratory 08",
        3,
        5,
        1200,
        300,
        3,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 135: Temporal Calibration
    missions.emplace_back(
        135,
        "Temporal Calibration",
        "Reconcile discrepancies between Foundation instruments used to establish standardized temporal measurements.",
        "Calibration Center 19",
        3,
        4,
        1050,
        280,
        3,
        DiscoveryRewardConfig{ 75, 40 },
        MissionType::Intelligence
    );

    // Mission 136: The Premature Record
    missions.emplace_back(
        136,
        "The Premature Record",
        "Recover experimental results that appeared in Foundation archives before the experiments were authorized.",
        "Predictive Research Annex",
        4,
        6,
        1500,
        375,
        4,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 137: Tomorrow's Remains
    missions.emplace_back(
        137,
        "Tomorrow's Remains",
        "Examine artifacts exhibiting deterioration consistent with several centuries of future environmental exposure.",
        "Temporal Materials Repository",
        4,
        6,
        1600,
        400,
        4,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 138: The Repeated Morning
    missions.emplace_back(
        138,
        "The Repeated Morning",
        "Investigate an observation station whose environmental records reproduce the same morning indefinitely.",
        "Observation Station Aurora",
        5,
        7,
        1850,
        450,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 139: Causality Pending
    missions.emplace_back(
        139,
        "Causality Pending",
        "Document physical changes for which the corresponding initiating events have not yet been observed.",
        "Causality Research Site 17",
        5,
        7,
        2000,
        500,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 140: The Last Second
    missions.emplace_back(
        140,
        "The Last Second",
        "Investigate a temporal boundary beyond which Foundation instruments cannot establish chronological progression.",
        "Temporal Boundary Terminus",
        6,
        9,
        2400,
        600,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // ========================================================
    //               ADVANCED PHENOMENON ANALYSIS
    // ========================================================

    // Mission 141: The Silent Equation
    missions.emplace_back(
        141,
        "The Silent Equation",
        "Analyze a mathematical expression that produces different results whenever its solution is documented.",
        "Mathematical Research Annex 03",
        3,
        5,
        1150,
        325,
        3,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 142: Project Glass Horizon
    missions.emplace_back(
        142,
        "Project Glass Horizon",
        "Examine experimental observations suggesting that reflected environments possess independent physical properties.",
        "Optical Research Complex 21",
        4,
        6,
        1550,
        400,
        4,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 143: The Unmeasurable Variable
    missions.emplace_back(
        143,
        "The Unmeasurable Variable",
        "Investigate an unidentified variable influencing otherwise unrelated experimental measurements.",
        "Analytical Laboratory 14",
        3,
        4,
        1100,
        300,
        3,
        DiscoveryRewardConfig{ 80, 50 },
        MissionType::Intelligence
    );

    // Mission 144: Observer Discrepancy
    missions.emplace_back(
        144,
        "Observer Discrepancy",
        "Compare experimental results that vary according to the identity of the observing researcher.",
        "Observation Research Site 26",
        4,
        5,
        1400,
        375,
        4,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 145: The Impossible Sample
    missions.emplace_back(
        145,
        "The Impossible Sample",
        "Examine a material specimen exhibiting mutually exclusive physical properties under identical conditions.",
        "Materials Laboratory Paradox",
        4,
        6,
        1600,
        425,
        4,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 146: Experimental Reconciliation
    missions.emplace_back(
        146,
        "Experimental Reconciliation",
        "Review contradictory experimental findings submitted by independent Foundation research divisions.",
        "Research Directorate Annex 11",
        3,
        4,
        1050,
        325,
        3,
        DiscoveryRewardConfig{ 75, 40 },
        MissionType::Intelligence
    );

    // Mission 147: The Absent Reaction
    missions.emplace_back(
        147,
        "The Absent Reaction",
        "Investigate measurable experimental outcomes occurring without their expected initiating reactions.",
        "Experimental Laboratory 37",
        4,
        6,
        1500,
        400,
        4,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 148: The Undefined Constant
    missions.emplace_back(
        148,
        "The Undefined Constant",
        "Analyze a newly observed physical constant that cannot be represented using established mathematical notation.",
        "Theoretical Research Center 09",
        5,
        7,
        1950,
        525,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 149: Evidence of Elsewhere
    missions.emplace_back(
        149,
        "Evidence of Elsewhere",
        "Examine research samples whose physical characteristics suggest origins outside the observable environment.",
        "Extraplanar Research Annex",
        5,
        8,
        2150,
        575,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 150: The Failure of Understanding
    missions.emplace_back(
        150,
        "The Failure of Understanding",
        "Investigate a phenomenon that invalidates every scientific model developed to explain its behavior.",
        "Advanced Research Complex Axiom",
        6,
        9,
        2500,
        650,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // ========================================================
//                    COGNITIVE PHENOMENA
// ========================================================

// Mission 151: The Borrowed Memory
    missions.emplace_back(
        151,
        "The Borrowed Memory",
        "Investigate identical memories reported by researchers with no shared personal history.",
        "Cognitive Research Annex 04",
        3,
        4,
        1100,
        275,
        3,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 152: Recognition Unknown
    missions.emplace_back(
        152,
        "Recognition Unknown",
        "Examine photographs of an unidentified location that every observer recognizes differently.",
        "Perception Laboratory 17",
        3,
        5,
        1250,
        325,
        3,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 153: The Shared Dream
    missions.emplace_back(
        153,
        "The Shared Dream",
        "Investigate recurring dream descriptions containing identical architectural details.",
        "Oneiric Research Station 08",
        4,
        5,
        1400,
        350,
        4,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 154: The Unfamiliar Word
    missions.emplace_back(
        154,
        "The Unfamiliar Word",
        "Analyze an unidentified word independently appearing in unrelated linguistic research.",
        "Linguistic Research Center 12",
        3,
        4,
        1050,
        300,
        3,
        DiscoveryRewardConfig{ 80, 50 },
        MissionType::Intelligence
    );

    // Mission 155: Consensus Error
    missions.emplace_back(
        155,
        "Consensus Error",
        "Investigate observations that become increasingly inconsistent as more researchers examine them.",
        "Cognitive Laboratory Consensus",
        4,
        6,
        1550,
        400,
        4,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 156: The Forgotten Question
    missions.emplace_back(
        156,
        "The Forgotten Question",
        "Recover research transcripts containing identical answers to an undocumented question.",
        "Interview Archive 23",
        3,
        5,
        1200,
        325,
        3,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 157: Perception Reconciliation
    missions.emplace_back(
        157,
        "Perception Reconciliation",
        "Compare incompatible descriptions of an object observed under controlled research conditions.",
        "Perception Assessment Center",
        3,
        4,
        1150,
        350,
        3,
        DiscoveryRewardConfig{ 75, 40 },
        MissionType::Intelligence
    );

    // Mission 158: The Remembered Stranger
    missions.emplace_back(
        158,
        "The Remembered Stranger",
        "Investigate personnel records describing an individual remembered by staff but absent from the registry.",
        "Personnel Archive 31",
        4,
        6,
        1650,
        425,
        4,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 159: The Observer Within
    missions.emplace_back(
        159,
        "The Observer Within",
        "Examine research journals containing observations attributed to an unidentified additional researcher.",
        "Cognitive Research Site Mnemosyne",
        5,
        7,
        2100,
        550,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 160: The Architecture of Thought
    missions.emplace_back(
        160,
        "The Architecture of Thought",
        "Investigate recurring cognitive patterns that correspond precisely to an unidentified physical structure.",
        "Cognitive Research Complex Eidolon",
        6,
        8,
        2500,
        650,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // ========================================================
    //                RESTRICTED RESEARCH RECOVERY
    // ========================================================

    // Mission 161: Authorization Pending
    missions.emplace_back(
        161,
        "Authorization Pending",
        "Recover research records approved by an authorization authority absent from Foundation directories.",
        "Restricted Archive 06",
        3,
        5,
        1250,
        325,
        3,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 162: The Sealed Experiment
    missions.emplace_back(
        162,
        "The Sealed Experiment",
        "Examine records from a discontinued experiment whose monitoring systems remain operational.",
        "Restricted Laboratory 19",
        4,
        6,
        1600,
        425,
        4,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 163: Project Unlisted
    missions.emplace_back(
        163,
        "Project Unlisted",
        "Investigate references to a research project omitted from every authorized project registry.",
        "Development Annex 00",
        4,
        5,
        1500,
        400,
        4,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 164: The Duplicate Authorization
    missions.emplace_back(
        164,
        "The Duplicate Authorization",
        "Examine identical authorization documents issued by Foundation offices with incompatible histories.",
        "Authorization Repository 14",
        3,
        4,
        1100,
        300,
        3,
        DiscoveryRewardConfig{ 80, 50 },
        MissionType::Intelligence
    );

    // Mission 165: Restricted Reclamation
    missions.emplace_back(
        165,
        "Restricted Reclamation",
        "Recover archived experimental findings from a recently rediscovered research repository.",
        "Research Repository Obsidian",
        4,
        5,
        1700,
        450,
        4,
        DiscoveryRewardConfig{ 75, 40 },
        MissionType::Intelligence
    );

    // Mission 166: The Unapproved Discovery
    missions.emplace_back(
        166,
        "The Unapproved Discovery",
        "Investigate anomaly documentation created before the corresponding discovery was officially authorized.",
        "Discovery Archive 28",
        4,
        6,
        1750,
        475,
        4,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 167: The Missing Research Division
    missions.emplace_back(
        167,
        "The Missing Research Division",
        "Recover correspondence attributed to a research division that does not appear in Foundation history.",
        "Directorate Annex 16",
        5,
        7,
        2050,
        525,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 168: Classification Withheld
    missions.emplace_back(
        168,
        "Classification Withheld",
        "Examine research findings repeatedly returned without an assigned anomaly classification.",
        "Classification Repository 42",
        4,
        6,
        1800,
        500,
        4,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 169: The Abandoned Directive
    missions.emplace_back(
        169,
        "The Abandoned Directive",
        "Investigate an obsolete research directive referenced by several recently completed experiments.",
        "Directive Archive 03",
        5,
        7,
        2250,
        600,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 170: Research Without Origin
    missions.emplace_back(
        170,
        "Research Without Origin",
        "Recover the original documentation for a research program whose findings predate its establishment.",
        "Restricted Research Complex Genesis",
        6,
        9,
        2700,
        700,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // ========================================================
    //                  REALITY INCONSISTENCIES
    // ========================================================

    // Mission 171: The Contradictory World
    missions.emplace_back(
        171,
        "The Contradictory World",
        "Investigate environmental observations that remain individually valid but collectively impossible.",
        "Reality Assessment Zone 07",
        4,
        5,
        1550,
        400,
        4,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 172: The Missing Principle
    missions.emplace_back(
        172,
        "The Missing Principle",
        "Examine a localized phenomenon where an established physical principle appears temporarily absent.",
        "Physical Research Sector 38",
        4,
        6,
        1750,
        475,
        4,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 173: Reality Reconciliation
    missions.emplace_back(
        173,
        "Reality Reconciliation",
        "Compare environmental records describing incompatible versions of the same geographical region.",
        "Reality Monitoring Station 12",
        3,
        5,
        1350,
        375,
        3,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 174: The Unresolved Constant
    missions.emplace_back(
        174,
        "The Unresolved Constant",
        "Investigate a region where fundamental measurements change without producing observable environmental effects.",
        "Reality Research Annex Axiom",
        5,
        7,
        2200,
        575,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 175: The World Between Records
    missions.emplace_back(
        175,
        "The World Between Records",
        "Investigate evidence of an environment that exists only within discrepancies between independent observations.",
        "Reality Survey Zone Interstice",
        6,
        8,
        2600,
        675,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 176: The Unacknowledged Event
    missions.emplace_back(
        176,
        "The Unacknowledged Event",
        "Investigate physical evidence of an event that every independent record explicitly denies occurred.",
        "Reality Assessment Sector 44",
        4,
        6,
        1800,
        475,
        4,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 177: Conditional Existence
    missions.emplace_back(
        177,
        "Conditional Existence",
        "Examine an object whose physical existence depends upon unrelated experimental results.",
        "Ontological Laboratory 16",
        5,
        7,
        2250,
        600,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 178: The Inconsistent Observer
    missions.emplace_back(
        178,
        "The Inconsistent Observer",
        "Investigate instruments that record different versions of the same observer under identical conditions.",
        "Observation Complex 38",
        4,
        5,
        1650,
        450,
        4,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 179: Reality Without Agreement
    missions.emplace_back(
        179,
        "Reality Without Agreement",
        "Survey a region where independently verified physical observations cannot coexist within a single model.",
        "Reality Research Sector Discord",
        6,
        8,
        2750,
        725,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 180: The Unstable Definition
    missions.emplace_back(
        180,
        "The Unstable Definition",
        "Investigate a phenomenon whose properties change whenever researchers establish a formal definition.",
        "Ontological Research Complex Veritas",
        6,
        9,
        2900,
        750,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // ========================================================
    //              CLASSIFIED FOUNDATION HISTORY
    // ========================================================

    // Mission 181: The Original Charter
    missions.emplace_back(
        181,
        "The Original Charter",
        "Recover an early Foundation charter containing organizational objectives absent from later revisions.",
        "Founding Archive 01",
        3,
        5,
        1350,
        375,
        3,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 182: Directorate Unknown
    missions.emplace_back(
        182,
        "Directorate Unknown",
        "Investigate historical correspondence issued by a directorate without an identifiable administrative record.",
        "Directorate Repository 07",
        4,
        6,
        1750,
        475,
        4,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 183: The First Facility
    missions.emplace_back(
        183,
        "The First Facility",
        "Survey an installation identified as the Foundation's original facility by conflicting historical documents.",
        "Founding Site Alpha",
        5,
        7,
        2300,
        600,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 184: Personnel Record Zero
    missions.emplace_back(
        184,
        "Personnel Record Zero",
        "Examine an early personnel registry containing an entry without a name or assigned specialization.",
        "Personnel Repository Prime",
        3,
        5,
        1450,
        400,
        3,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 185: Historical Audit
    missions.emplace_back(
        185,
        "Historical Audit",
        "Reconcile inconsistencies between archived financial records and documented Foundation operations.",
        "Administrative Vault 21",
        3,
        4,
        1500,
        350,
        3,
        DiscoveryRewardConfig{ 75, 40 },
        MissionType::Intelligence
    );

    // Mission 186: The Forgotten Mandate
    missions.emplace_back(
        186,
        "The Forgotten Mandate",
        "Recover a founding directive referenced throughout early research records but absent from current policy.",
        "Directive Repository 01",
        4,
        6,
        1900,
        500,
        4,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 187: The Unrecorded Administration
    missions.emplace_back(
        187,
        "The Unrecorded Administration",
        "Investigate administrative decisions attributed to a period without documented Foundation leadership.",
        "Governance Archive 13",
        4,
        6,
        1850,
        525,
        4,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 188: The Earlier Foundation
    missions.emplace_back(
        188,
        "The Earlier Foundation",
        "Examine artifacts bearing an obsolete Foundation insignia absent from its recognized design history.",
        "Historical Repository Antecedent",
        5,
        7,
        2400,
        650,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 189: The Unrecognized Founder
    missions.emplace_back(
        189,
        "The Unrecognized Founder",
        "Investigate references to an unidentified founder appearing throughout otherwise unrelated historical records.",
        "Founding Records Vault 09",
        5,
        8,
        2600,
        700,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 190: Before the Beginning
    missions.emplace_back(
        190,
        "Before the Beginning",
        "Recover evidence of Foundation research conducted before its earliest documented organizational activity.",
        "Historical Research Complex Origin",
        6,
        9,
        3000,
        800,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // ========================================================
    //                BLACK ARCHIVE INVESTIGATIONS
    // ========================================================

    // Mission 191: The Black Index
    missions.emplace_back(
        191,
        "The Black Index",
        "Investigate an index referencing restricted documents that cannot be located in any authorized archive.",
        "Black Archive Annex 01",
        4,
        5,
        1800,
        500,
        4,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 192: Clearance Undefined
    missions.emplace_back(
        192,
        "Clearance Undefined",
        "Examine documents assigned an authorization classification absent from Foundation security records.",
        "Authorization Vault Obscura",
        4,
        6,
        2000,
        550,
        4,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 193: The Redacted Library
    missions.emplace_back(
        193,
        "The Redacted Library",
        "Investigate an archive whose documents contain references exclusively to their own missing passages.",
        "Black Repository 17",
        5,
        7,
        2350,
        650,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 194: Access Never Granted
    missions.emplace_back(
        194,
        "Access Never Granted",
        "Review archival access records documenting authorized research by unidentified personnel.",
        "Restricted Documentation Center 00",
        3,
        5,
        1500,
        425,
        3,
        DiscoveryRewardConfig{ 90, 65 },
        MissionType::Intelligence
    );

    // Mission 195: The Missing Conclusion
    missions.emplace_back(
        195,
        "The Missing Conclusion",
        "Recover the final sections of unrelated research reports that terminate at precisely the same sentence.",
        "Black Archive Sector 23",
        4,
        6,
        2100,
        575,
        4,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 196: Operation Palimpsest
    missions.emplace_back(
        196,
        "Operation Palimpsest",
        "Examine successive versions of classified documents whose original contents remain visible beneath every revision.",
        "Restricted Archive Palimpsest",
        5,
        7,
        2500,
        675,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 197: The Uncatalogued Truth
    missions.emplace_back(
        197,
        "The Uncatalogued Truth",
        "Investigate research findings repeatedly removed from archival indexes despite remaining physically present.",
        "Black Repository Veritas",
        5,
        8,
        2700,
        725,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 198: Archive Without End
    missions.emplace_back(
        198,
        "Archive Without End",
        "Survey a repository whose catalog continues expanding without receiving additional research materials.",
        "Black Archive Complex Infinite",
        6,
        9,
        3000,
        800,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 199: The Final Redaction
    missions.emplace_back(
        199,
        "The Final Redaction",
        "Investigate a classified document whose remaining text describes the circumstances of its own disappearance.",
        "Restricted Repository Oblivion",
        7,
        10,
        3250,
        850,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
    );

    // Mission 200: Beyond Authorization
    missions.emplace_back(
        200,
        "Beyond Authorization",
        "Investigate an archive containing evidence that the Foundation's highest authorization level is not its final one.",
        "Black Archive Terminus",
        8,
        12,
        3500,
        1000,
        5,
        DiscoveryRewardConfig{ 100, 80 },
        MissionType::Intelligence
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
