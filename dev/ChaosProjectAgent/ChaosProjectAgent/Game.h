
#pragma once

// ============================================================
// Game.h
// Purpose: Defines the Game class, which manages the main
//          game loop, player interaction, menu navigation,
//          and communication with the Facility system.
// ============================================================

// ======================== Includes ==========================

#include <string>
#include "Facility.h"
#include "AnomalyDatabase.h"
#include "MissionDatabase.h"

// ===================== Testing Namespace ====================

namespace Testing
{
    void testDiscoveredAnomalyRegistration(
        int& tests_passed, int& tests_failed);
    void testAnomalyResearchRewards(
        int& tests_passed, int& tests_failed);
}

// ===================== Class Declaration ====================


class Game
{
private:
    // =================== Game State =========================

    bool isRunning;

    // ================= Facility Management ==================

    Facility facility;

    // ================== Archive Database ====================

    Archive::AnomalyDatabase archiveDatabase;

    // ===================== Mission Management =====================

    MissionDatabase missionDatabase;

    // ================= Discovery Management ==================

    bool registerDiscoveredAnomaly(const Anomaly& anomaly);
    
    // ================== Discovery Testing ====================
    
    friend void Testing::testDiscoveredAnomalyRegistration(
        int& tests_passed, int& tests_failed);
    friend void Testing::testAnomalyResearchRewards(
        int& tests_passed, int& tests_failed);

public:
    // ===================== Constructor ======================

    Game();

    // ===================== Game Loop ========================

    void run();

    // ===================== Menu Functions =====================

    void displayMainMenu();
    void runSecretConsole();
    void displayDossierMenu();
    void displayCollectedDossiers();
    void displayIndividualDossier(const std::string& anomalyID);
    void displayDossierArtwork(const std::string& anomalyID);

    // ================= Facility Displays ====================

    void displayFacilityStatus();
    void displayAnomalyRegistry();
    void displayStaffRoster();

    // ================= Player Actions =======================

    void performAnomalyMaintenance();
    void manageFacilityUpgrades();
    void manageAnomalyResearch();
    void manageFacilityDepartments();
    void manageFieldOperations();
    void processCompletedAnomalyResearch();
    void advanceDay();
    void hireStaff();
    void dismissStaff();

    // ===================== Mission Board =====================

    void displayMissionBoard();
    void displayActiveMissions() const;
    void selectMission();
    void processMissionProgress();
    void processCompletedMissions();

    // ================= Mission Staff Selection =================

    void displayAvailableMissionStaff() const;
    void assignMissionStaff(Mission* mission);
    void abandonMissionAssignment(int missionID);
    bool hasRequiredMissionStaff(const Mission* mission) const;

    
};
