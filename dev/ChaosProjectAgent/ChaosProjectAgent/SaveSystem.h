#pragma once

// ============================================================
// SaveSystem.h
// Purpose: Provides persistent storage and restoration of
//          anomaly//containment game state.
// ============================================================

#include <string>

// Forward declaration of the Facility class.
class Facility;

namespace SaveSystem
{
    // Save the current facility state to a file.
    bool saveFacility(
        const Facility& facility,
        const std::string& file_path
    );

    // Load facility resources from a saved game file.
    bool loadFacility(
        Facility& facility,
        const std::string& file_path
    );
}