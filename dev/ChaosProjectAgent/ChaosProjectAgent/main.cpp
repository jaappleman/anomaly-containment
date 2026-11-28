// ============================================================
// main.cpp
// Purpose: Program entry point and automated system tests.
// ============================================================

// ======================== Includes ==========================

#include <iostream>

// Core game systems
#include "Game.h"
#include "Facility.h"

// Utilities and visual assets
#include "Helper.h"
#include "Subject.h"
#include "Testing.h"

// ============================================================
//                       PROGRAM ENTRY
// ============================================================

int main()
{
    // ==========================================
    //      CONSOLE INTERFACE INITIALIZATION
    // ==========================================

    /// future implementation

    // ==========================================
    //                TITLE BANNERS
    // ==========================================

    Helper::AnomalyBanner();

    // Wait for player input before continuing.
    Helper::PauseConsoleWindow();

    // Clear the title screen.
    Helper::ClearConsoleWindow();

    // ==========================================
    //     UNCOMMENT TO RUN ALL SYSTEM TESTS
    // ==========================================

    /// Testing::runAllTests();

    // ==========================================
    //             PROGRAM EXIT
    // ==========================================

    Game game;
    game.run();

    return 0;
}