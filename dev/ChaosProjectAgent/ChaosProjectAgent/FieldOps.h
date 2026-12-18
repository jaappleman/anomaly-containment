
#pragma once

// ============================================================
// FieldOps.h
// Purpose: Manages mission selection, personnel assignment,
//          mission progression, and completed mission rewards.
// ============================================================

// ======================== Includes ==========================

#include "MissionDatabase.h"

// ================= Forward Declarations =====================

class Facility;
class Mission;
class AnomalyDiscovery;
class Anomaly;

enum class MissionType;

// ===================== Class Declaration ====================

class FieldOperations
{
private:
    // ================= Facility Integration =================

    // Reference to the existing Facility instance.
    Facility& facility;

    // ================= Anomaly Discovery ====================

    // Reference to the centralized anomaly discovery service.
    AnomalyDiscovery& anomalyDiscovery;

    // ================= Mission Management ===================

    // Owns the mission catalog and individual mission states.
    MissionDatabase missionDatabase;

    // ================= Mission Interface ====================

    void displayMissionBoard(MissionType mission_type);
    void displayActiveMissions() const;
    void selectMission(MissionType mission_type);

    // ================= Mission Staff Management =============

    void displayAvailableMissionStaff() const;
    void assignMissionStaff(Mission* mission);
    void abandonMissionAssignment(int missionID);
    bool hasRequiredMissionStaff(const Mission* mission) const;

    // ================= Mission Discovery Processing ==========

    // Evaluate mission discovery and select an eligible anomaly.
    const Anomaly* processMissionDiscovery(
        const Mission& mission
    ) const;

public:
    // ===================== Constructor ======================

    FieldOperations(
        Facility& facility_reference,
        AnomalyDiscovery& anomaly_discovery
    );

    // Provide access to the mission database.
    MissionDatabase& getMissionDatabase();

    // Provide read-only access to the mission database.
    const MissionDatabase& getMissionDatabase() const;

    // ================= Field Operations =====================

    void manageFieldOperations();

    // ================= Daily Mission Processing =============

    void processMissionProgress();
    void processCompletedMissions();

};

