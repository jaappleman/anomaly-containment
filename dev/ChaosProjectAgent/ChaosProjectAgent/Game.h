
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
#include "FieldOperations.h"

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

    // ================= Facility Management ==================

    Facility facility;

    StaffInterface staffInterface;
    AnomalyInterface anomalyInterface;
    FacilityInterface facilityInterface;

    // ================= Anomaly Management ===================

    // Owns the persistent master anomaly catalog.
    AnomalyDatabase anomalyDatabase;

    // ================= Anomaly Discovery ====================

    // Coordinates anomaly discovery and acquisition.
    AnomalyDiscovery anomalyDiscovery;

    // ================= Field Operations ======================

    // Manages mission selection, staffing, and daily mission processing.
    FieldOperations fieldOperations;

    // ================= Secret Console =======================

    SecretConsole secretConsole;

    // ================= Discovery Management ==================

    bool registerDiscoveredAnomaly(const Anomaly& anomaly);
    void unlockAsphodel();

    // ================= Persistence Management ================

    // Save the complete current gameplay state.
    bool saveGame();

public:
    // ===================== Constructor ======================

    Game();

    // ===================== Game Interface ===================

    void run();
    void displayMainMenu();
    void advanceDay();
};
