#include "SaveSystem.h"
#include <filesystem>
#include <system_error>

// ============================================================
// SaveSystem.cpp
// Purpose: Implements file input and output for persistent
//          anomaly//containment game state.
// ============================================================

#include "SaveSystem.h"
#include "Facility.h"

#include <fstream>

namespace SaveSystem
{
    // Save the current facility state to a file.
    bool saveFacility(
        const Facility& facility,
        const std::string& file_path
    )
    {
        // Determine the directory containing the save file.
        const std::filesystem::path savePath(file_path);
        const std::filesystem::path saveDirectory =
            savePath.parent_path();

        // Create the save directory if necessary.
        if (!saveDirectory.empty())
        {
            std::error_code directoryError;

            std::filesystem::create_directories(
                saveDirectory,
                directoryError
            );

            // Stop if the directory could not be created.
            if (directoryError)
            {
                return false;
            }
        }
        
        // Open the destination file for writing.
        std::ofstream saveFile(file_path);

        // Verify that the file opened successfully.
        if (!saveFile.is_open())
        {
            return false;
        }

        // Write the save-file identification and version.
        saveFile << "ANOMALY_CONTAINMENT_SAVE\n";
        saveFile << "VERSION|1\n";

        // Write the facility resource section.
        saveFile << "[FACILITY]\n";

        saveFile << "DAY|"
            << facility.getCurrentDay() << '\n';

        saveFile << "POWER|"
            << facility.getPower() << '\n';

        saveFile << "CREDITS|"
            << facility.getCredits() << '\n';

        saveFile << "STABILITY|"
            << facility.getFacilityStability() << '\n';

        saveFile << "RESEARCH|"
            << facility.getResearchPoints() << '\n';

        // Mark the end of the facility resource section.
        saveFile << "[END_FACILITY]\n";

        // Close the file and verify successful writing.
        saveFile.close();

        return !saveFile.fail();
    }
}
