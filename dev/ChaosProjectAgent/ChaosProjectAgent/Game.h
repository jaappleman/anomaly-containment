
#pragma once

// ============================================================
// Game.h
// Purpose: Defines the Game class, which manages the main
//          game loop, player interaction, menu navigation,
//          and communication with the Facility system.
// ============================================================

// ======================== Includes ==========================

#include "Facility.h"
#include "SecretConsole.h"
#include "StaffInterface.h"
#include "AnomalyDatabase.h"
#include "AnomalyDiscovery.h"
#include "AnomalyInterface.h"
#include "FacilityInterface.h"
#include "FieldOps.h"
#include "TechDatabase.h"
#include "TechInterface.h"
#include <string>
#include <vector>
#include <Windows.h>

// ================= Forward Declarations =====================

// Forward declaration of the Anomaly class.
class Anomaly;

// ===================== Class Declaration ====================

class Game
{
private:
    // =================== Game State =========================

    bool isRunning;

    // Tracks whether AX008 has been secretly unlocked.
    bool asphodelUnlocked = false;

    // ================= Console Management ===================

    void restoreMainMenu(COORD& promptPosition);
    void clearMainMenuPrompt(const COORD& promptPosition);
    void restoreMainMenuPrompt(const COORD& promptPosition);

    // ================= Menu Management ======================

    void processMenuAction(int choice, COORD& promptPosition);
    void displayCampaignBanner();
    void displayShutDownBanner();
    void displayContinuityTop();
    void displayContinuityMid();

    // ================= Facility Management ==================

    Facility facility;

    StaffInterface staffInterface;
    AnomalyInterface anomalyInterface;
    FacilityInterface facilityInterface;

    // ================= Anomaly Management ===================

    // Owns the persistent master anomaly catalog.
    AnomalyDatabase anomalyDatabase;

    // ================= Technology Management ================

    // Owns the persistent master technology catalog.
    TechDatabase techDatabase;

    // Manages technology development and technology interfaces.
    TechInterface techInterface;

    // ================= Anomaly Discovery ====================

    // Coordinates anomaly discovery and acquisition.
    AnomalyDiscovery anomalyDiscovery;

    // ================= Field Operations ======================

    // Manages mission selection, staffing, and daily mission processing.
    FieldOperations fieldOperations;

    // ================= Daily Mission Results =================

    // Retains individual mission reports from the latest day.
    std::vector<std::string> dailyMissionResults;

    // Tracks the operational day associated with the results.
    int missionResultsDay = 0;

    // Separate captured output into individual mission reports.
    void cacheDailyMissionResults(const std::string& report);

    // Display the latest completed missions with pagination.
    void displayDailyMissionResults();

    // ================= Secret Console =======================

    SecretConsole secretConsole;

    // ================= Discovery Management ==================

    bool registerDiscoveredAnomaly(const Anomaly& anomaly);
    void unlockAsphodel();

    // ================= Persistence Management ================

    // Tracks whether the current campaign was restored from a save.
    bool campaignRestored = false;

    // Save the complete current gameplay state.
    bool saveGame();

    // Restore the complete saved gameplay state.
    bool loadGame();

    // Check whether a campaign save file exists.
    bool hasSavedGame() const;

    // Display the campaign selection interface.
    void displayCampaignSelection() const;

    // Display the restored campaign operational briefing.
    void displayContinuityBriefing() const;

    // Process campaign selection before entering gameplay.
    bool selectCampaign();

public:
    // ===================== Constructor ======================

    Game();

    // ===================== Game Interface ===================

    void run();
    void displayMainMenu();
    void advanceDay();
};
