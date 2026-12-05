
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
#include "MissionDatabase.h"
#include "AX000MessageDatabase.h"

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
    // Tracks whether AX008 has been secretly unlocked.
    bool asphodelUnlocked = false;
    // Tracks whether the player has accessed the Secret Console.
    bool secretConsoleAccessed = false;
    
    // ================= Developer Debug Tools =================

    // Display artwork from the full anomaly archive.
    void displayArtworkDebugConsole();

    // ================= Facility Management ==================

    Facility facility;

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
    // Display unread transmissions or previously read messages.
    void displayAX000Messages(bool showUnreadMessages);
    // Display persistent unread communication notifications.
    void displayCommunicationMonitor() const;
    
    // Display the collected anomaly viewer.
    void displayAnomalyViewer();

    // ================= Facility Displays ====================

    void displayFacilityStatus();
    void displayAnomalyRegistry();
    void displayStaffRoster();

    // Display anomaly information with smaller artwork.
    void displayAnomalyInformation(const std::string& anomalyID);
    // Display large anomaly artwork.
    void displayAnomalyArt(const std::string& anomalyID);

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

    // ================= AX000 Communication ==================

    AX000MessageDatabase ax000MessageDatabase;

    
};
