
// ============================================================
// main.cpp
// Purpose: Application entry point. Initializes the startup
//          sequence and launches the main game loop.
// ============================================================

// ======================== Includes ==========================

#include "Game.h"
#include "StartupSequence.h"

// ============================================================
//                       PROGRAM ENTRY
// ============================================================

int main()
{
    // Execute the Foundation startup sequence.
    StartupSequence::run();

    // Initialize and run the game.
    Game game;
    game.run();

    // Exit the application successfully.
    return 0;
}
