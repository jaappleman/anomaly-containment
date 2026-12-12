

// ============================================================
// SaveSystem.cpp
// Purpose: Implements file input and output for persistent
//          anomaly//containment game state.
// ============================================================

// ======================== Includes ==========================

#include "SaveSystem.h"
#include "Facility.h"
#include "Helper.h"
#include "Anomaly.h"
#include "AnomalyDatabase.h"
#include "Staff.h"
#include "Researcher.h"
#include "Technician.h"
#include "ContainmentSpecialist.h"
#include "SecurityOfficer.h"
#include "MedicalOfficer.h"
#include "MissionSpecialist.h"
#include <memory>
#include <algorithm>
#include <vector>
#include <string>
#include <filesystem>
#include <system_error>
#include <fstream>
#include <sstream>
#include <utility>
#include <limits>

// ================= Internal Helper Functions ===============

namespace
{
    // Reconstruct the appropriate derived staff object.
    std::unique_ptr<Staff> reconstructStaff(
        const std::string& staff_type,
        const std::string& staff_name,
        int hiring_cost,
        int skill_level
    )
    {
        if (staff_type == "Researcher")
        {
            return std::make_unique<Researcher>(
                staff_name, hiring_cost, skill_level, true
            );
        }

        if (staff_type == "Technician")
        {
            return std::make_unique<Technician>(
                staff_name, hiring_cost, skill_level, true
            );
        }

        if (staff_type == "Containment Specialist")
        {
            return std::make_unique<ContainmentSpecialist>(
                staff_name, hiring_cost, skill_level, true
            );
        }

        if (staff_type == "Security Officer")
        {
            return std::make_unique<SecurityOfficer>(
                staff_name, hiring_cost, skill_level, true
            );
        }

        if (staff_type == "Medical Officer")
        {
            return std::make_unique<MedicalOfficer>(
                staff_name, hiring_cost, skill_level, true
            );
        }

        if (staff_type == "Mission Specialist")
        {
            return std::make_unique<MissionSpecialist>(
                staff_name, hiring_cost, skill_level, true
            );
        }

        // Reject unrecognized staff specializations.
        return nullptr;
    }
}

// ===================== Save System ==========================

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

        // ================= Anomaly Registry ========================

        // Retrieve the facility's registered anomalies.
        const std::vector<Anomaly>& anomalies =
            facility.getAnomalies();

        // Write the anomaly registry section.
        saveFile << "[ANOMALIES]\n";

        // Record the number of registered anomalies.
        saveFile << "COUNT|" << anomalies.size() << '\n';

        // Write each anomaly's ID and current stability.
        for (const Anomaly& anomaly : anomalies)
        {
            saveFile << anomaly.getAnomalyId()
                << '|'
                << anomaly.getStability()
                << '\n';
        }

        // Mark the end of the anomaly registry section.
        saveFile << "[END_ANOMALIES]\n";

        // ================= Personnel Registry ======================

        // Retrieve non-owning pointers to registered staff.
        const std::vector<const Staff*> staffRoster =
            facility.getStaffRoster();

        // Write the personnel registry section.
        saveFile << "[STAFF]\n";

        // Record the number of registered staff.
        saveFile << "COUNT|" << staffRoster.size() << '\n';

        // Write each staff member's persistent information.
        for (const Staff* staff : staffRoster)
        {
            saveFile << staff->getStaffId()
                << '|'
                << staff->getStaffType()
                << '|'
                << staff->getStaffName()
                << '|'
                << staff->getHiringCost()
                << '|'
                << staff->getSkillLevel()
                << '|'
                << staff->getStaffCondition()
                << '\n';
        }

        // Mark the end of the personnel registry section.
        saveFile << "[END_STAFF]\n";

        // ================= Close file ========================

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

        // ================= Anomaly Registry ========================

        // Validate the anomaly registry section header.
        if (!std::getline(saveFile, line) ||
            line != "[ANOMALIES]")
        {
            return false;
        }

        // Initialize the master anomaly catalog.
        AnomalyDatabase anomalyDatabase;
        anomalyDatabase.initializeCatalog();

        // Read and validate the number of saved anomalies.
        int anomalyCount = 0;

        if (!readResource("COUNT", anomalyCount) ||
            anomalyCount < 0 ||
            anomalyCount > anomalyDatabase.getCatalogSize())
        {
            return false;
        }

        // Temporarily store reconstructed anomalies.
        std::vector<Anomaly> savedAnomalies;

        savedAnomalies.reserve(anomalyCount);

        // Read each saved anomaly record.
        for (int i = 0; i < anomalyCount; ++i)
        {
            if (!std::getline(saveFile, line))
            {
                return false;
            }

            // Locate the separator between ID and stability.
            const std::size_t separator = line.find('|');

            if (separator == std::string::npos)
            {
                return false;
            }

            int anomalyID = 0;
            int stability = 0;

            // Parse and validate the saved values.
            if (!Helper::TryParseInteger(
                line.substr(0, separator), anomalyID) ||
                !Helper::TryParseInteger(
                    line.substr(separator + 1), stability))
            {
                return false;
            }

            // Validate the saved stability.
            if (stability < 0 || stability > 100)
            {
                return false;
            }

            // Retrieve the master anomaly definition.
            const Anomaly* definition =
                anomalyDatabase.getAnomalyById(anomalyID);

            // Reject unrecognized anomaly IDs.
            if (definition == nullptr)
            {
                return false;
            }

            // Reject duplicate anomaly registrations.
            for (const Anomaly& anomaly : savedAnomalies)
            {
                if (anomaly.getAnomalyId() == anomalyID)
                {
                    return false;
                }
            }

            // Reconstruct the anomaly using its saved stability.
            savedAnomalies.emplace_back(
                anomalyID,
                definition->getAnomalyName(),
                definition->getAnomalyDescription(),
                stability
            );
        }

        // Validate the anomaly registry section ending.
        if (!std::getline(saveFile, line) ||
            line != "[END_ANOMALIES]")
        {
            return false;
        }

        // ================= Personnel Registry ======================

        // Validate the personnel registry section header.
        if (!std::getline(saveFile, line) ||
            line != "[STAFF]")
        {
            return false;
        }

        // Read the number of saved employees.
        int staffCount = 0;

        if (!readResource("COUNT", staffCount) ||
            staffCount < 0)
        {
            return false;
        }

        // Temporarily own the reconstructed personnel.
        std::vector<std::unique_ptr<Staff>> savedStaff;

        // Read each saved personnel record.
        for (int i = 0; i < staffCount; ++i)
        {
            if (!std::getline(saveFile, line))
            {
                return false;
            }

            // Separate the personnel record into individual fields.
            std::stringstream record(line);

            std::string idText;
            std::string staffType;
            std::string staffName;
            std::string costText;
            std::string skillText;
            std::string conditionText;

            if (!std::getline(record, idText, '|') ||
                !std::getline(record, staffType, '|') ||
                !std::getline(record, staffName, '|') ||
                !std::getline(record, costText, '|') ||
                !std::getline(record, skillText, '|') ||
                !std::getline(record, conditionText))
            {
                return false;
            }

            int staffID = 0;
            int hiringCost = 0;
            int skillLevel = 0;
            int condition = 0;

            // Parse the numerical personnel fields.
            if (!Helper::TryParseInteger(idText, staffID) ||
                !Helper::TryParseInteger(costText, hiringCost) ||
                !Helper::TryParseInteger(skillText, skillLevel) ||
                !Helper::TryParseInteger(conditionText, condition))
            {
                return false;
            }

            // Validate the saved personnel information.
            if (staffID <= 0 ||
                staffID >= (std::numeric_limits<int>::max)() - 1 ||
                staffName.empty() ||
                hiringCost < 0 ||
                skillLevel < Staff::MIN_SKILL_LEVEL ||
                skillLevel > Staff::MAX_SKILL_LEVEL ||
                condition < 0 ||
                condition > 100)
            {
                return false;
            }

            // Reject duplicate personnel IDs.
            for (const auto& staff : savedStaff)
            {
                if (staff->getStaffId() == staffID)
                {
                    return false;
                }
            }

            // Construct the correct derived staff object.
            std::unique_ptr<Staff> staff = reconstructStaff(
                staffType,
                staffName,
                hiringCost,
                skillLevel
            );

            // Reject unrecognized staff specializations.
            if (staff == nullptr)
            {
                return false;
            }

            // Restore the original employee ID and condition.
            if (!staff->restoreStaffState(staffID, condition))
            {
                return false;
            }

            // Transfer ownership into the temporary roster.
            savedStaff.push_back(std::move(staff));
        }

        // Validate the personnel registry section ending.
        if (!std::getline(saveFile, line) ||
            line != "[END_STAFF]")
        {
            return false;
        }

        // ================= State Restoration ========================

        // Restore the validated state into a temporary facility.
        Facility restoredFacility;

        if (!restoredFacility.restoreResources(
            savedDay,
            savedPower,
            savedCredits,
            savedStability,
            savedResearch))
        {
            return false;
        }

        if (!restoredFacility.restoreAnomalies(savedAnomalies))
        {
            return false;
        }

        // Apply the validated resources to the existing facility.
        facility.restoreResources(
            savedDay,
            savedPower,
            savedCredits,
            savedStability,
            savedResearch
        );

        // Replace the existing anomaly registry.
        if (!facility.restoreAnomalies(savedAnomalies))
        {
            return false;
        }

        // Transfer ownership of the reconstructed personnel.
        return facility.restoreStaffRoster(
            std::move(savedStaff)
        );

    }
}
