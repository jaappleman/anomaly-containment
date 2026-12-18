#pragma once

// ============================================================
// SaveSystem.h
// Purpose: Provides persistent storage and restoration of
//          anomaly//containment game state.
// ============================================================

#include <string>

// Forward declaration of the Facility class.
class Facility;

// Forward declaration of the mission database.
class MissionDatabase;

class SecretConsole;

namespace SaveSystem
{
    // Save the current facility state to a file.
    bool saveFacility(
        const Facility& facility,
        const std::string& file_path
    );

    // Save facility resources and mission states.
    bool saveFacility(
        const Facility& facility,
        const MissionDatabase& mission_database,
        const std::string& file_path
    );

    // Save the facility, missions, and restricted communications.
    bool saveFacility(
        const Facility& facility,
        const MissionDatabase& mission_database,
        const SecretConsole& secret_console,
        bool asphodel_unlocked,
        const std::string& file_path
    );

    // Load facility resources from a saved game file.
    bool loadFacility(
        Facility& facility,
        const std::string& file_path
    );

    // Load facility resources and mission states.
    bool loadFacility(
        Facility& facility,
        MissionDatabase& mission_database,
        const std::string& file_path
    );

    // Restore the complete persistent gameplay state.
    bool loadFacility(
        Facility& facility,
        MissionDatabase& mission_database,
        SecretConsole& secret_console,
        bool& asphodel_unlocked,
        const std::string& file_path
    );
}