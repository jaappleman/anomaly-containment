#include "SaveSystem.h"
#include "Helper.h"
#include "Anomaly.h"
#include <vector>
#include <string>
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

    // Load facility resources from a saved game file.
    bool loadFacility(
        Facility& facility,
        const std::string& file_path
    )
    {
        // Open the saved game file for reading.
        std::ifstream saveFile(file_path);

        if (!saveFile.is_open())
        {
            return false;
        }

        // Store each line read from the save file.
        std::string line;

        // Validate the save-file identification.
        if (!std::getline(saveFile, line) ||
            line != "ANOMALY_CONTAINMENT_SAVE")
        {
            return false;
        }

        // Validate the supported save-file version.
        if (!std::getline(saveFile, line) ||
            line != "VERSION|1")
        {
            return false;
        }

        // Validate the facility section header.
        if (!std::getline(saveFile, line) ||
            line != "[FACILITY]")
        {
            return false;
        }

        // Store resource values before modifying the facility.
        int savedDay = 0;
        int savedPower = 0;
        int savedCredits = 0;
        int savedStability = 0;
        int savedResearch = 0;

        // Read and validate an individual resource record.
        auto readResource = [&](const std::string& key, int& value)
            {
                if (!std::getline(saveFile, line))
                {
                    return false;
                }

                // Construct the expected record prefix.
                const std::string prefix = key + "|";

                // Verify that the record begins with the expected key.
                if (line.compare(0, prefix.size(), prefix) != 0)
                {
                    return false;
                }

                // Extract and validate the integer value.
                return Helper::TryParseInteger(
                    line.substr(prefix.size()),
                    value
                );
            };

        // Read all five facility resource records.
        if (!readResource("DAY", savedDay) ||
            !readResource("POWER", savedPower) ||
            !readResource("CREDITS", savedCredits) ||
            !readResource("STABILITY", savedStability) ||
            !readResource("RESEARCH", savedResearch))
        {
            return false;
        }

        // Validate the facility section ending.
        if (!std::getline(saveFile, line) ||
            line != "[END_FACILITY]")
        {
            return false;
        }

        // Restore resources only after successful parsing.
        return facility.restoreResources(
            savedDay,
            savedPower,
            savedCredits,
            savedStability,
            savedResearch
        );
    }
}
