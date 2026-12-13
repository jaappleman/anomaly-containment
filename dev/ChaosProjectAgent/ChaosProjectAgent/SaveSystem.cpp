
// ============================================================
// SaveSystem.cpp
// Purpose: Implements file input and output for persistent
//          anomaly//containment game state.
// ============================================================

// ======================== Includes ==========================

#include "Anomaly.h"
#include "AnomalyDatabase.h"
#include "ContainmentSpecialist.h"
#include "Facility.h"
#include "FacilityDepartmentProject.h"
#include "FacilityProject.h"
#include "FacilityUpgrade.h"
#include "Helper.h"
#include "MedicalOfficer.h"
#include "MissionSpecialist.h"
#include "Researcher.h"
#include "SaveSystem.h"
#include "SecurityOfficer.h"
#include "Staff.h"
#include "Technician.h"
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

        // ================= Completed Upgrade Levels =================

// Write the completed upgrade levels.
        saveFile << "[UPGRADE_LEVELS]\n";

        // Record the current level of each upgrade.
        constexpr int upgradeCount = 4;

        saveFile << "COUNT|" << upgradeCount << '\n';

        for (int i = 0; i < upgradeCount; ++i)
        {
            saveFile << i
                << '|'
                << facility.getUpgradeLevel(i)
                << '\n';
        }

        saveFile << "[END_UPGRADE_LEVELS]\n";

        // ================= Active Upgrade Projects ==================

        // Retrieve the facility's active projects.
        const std::vector<const FacilityProject*> projects =
            facility.getActiveProjects();

        // Collect active facility upgrade projects.
        std::vector<const FacilityUpgrade*> activeUpgrades;

        for (const FacilityProject* project : projects)
        {
            const FacilityUpgrade* upgrade =
                dynamic_cast<const FacilityUpgrade*>(project);

            if (upgrade != nullptr)
            {
                activeUpgrades.push_back(upgrade);
            }
        }

        // Write the active upgrade section.
        saveFile << "[ACTIVE_UPGRADES]\n";

        saveFile << "COUNT|" << activeUpgrades.size() << '\n';

        // Serialize each active upgrade project.
        for (const FacilityUpgrade* upgrade : activeUpgrades)
        {
            const std::vector<int>& assignedStaff =
                upgrade->getAssignedStaffIds();

            saveFile << upgrade->getUpgradeType()
                << '|'
                << upgrade->getUpgradeLevel()
                << '|'
                << upgrade->getDaysRemaining()
                << '|'
                << assignedStaff.size();

            // Write the IDs of all assigned personnel.
            for (int staffID : assignedStaff)
            {
                saveFile << '|' << staffID;
            }

            saveFile << '\n';
        }

        saveFile << "[END_ACTIVE_UPGRADES]\n";

        // ================= Completed Departments ====================

// Write the permanent department construction states.
        saveFile << "[DEPARTMENTS]\n";

        constexpr int departmentCount = 10;

        saveFile << "COUNT|" << departmentCount << '\n';

        // Record whether each department has been constructed.
        for (int i = 0; i < departmentCount; ++i)
        {
            saveFile << i
                << '|'
                << (facility.isDepartmentBuilt(i) ? 1 : 0)
                << '\n';
        }

        saveFile << "[END_DEPARTMENTS]\n";

        // ================= Active Department Projects ===============

        // Retrieve active department construction projects.
        const std::vector<const FacilityDepartmentProject*> departments =
            facility.getActiveDepartmentProjects();

        // Write the active department construction section.
        saveFile << "[ACTIVE_DEPARTMENTS]\n";

        saveFile << "COUNT|" << departments.size() << '\n';

        // Serialize each active department construction project.
        for (const FacilityDepartmentProject* department : departments)
        {
            const std::vector<int>& assignedStaff =
                department->getAssignedStaffIds();

            saveFile << department->getDepartmentType()
                << '|'
                << department->getDaysRemaining()
                << '|'
                << assignedStaff.size();

            // Write the IDs of all assigned personnel.
            for (int staffID : assignedStaff)
            {
                saveFile << '|' << staffID;
            }

            saveFile << '\n';
        }

        saveFile << "[END_ACTIVE_DEPARTMENTS]\n";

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

        // ================= Completed Upgrade Levels =================

        // Validate the upgrade levels section header.
        if (!std::getline(saveFile, line) ||
            line != "[UPGRADE_LEVELS]")
        {
            return false;
        }

        // Validate the number of saved upgrade levels.
        constexpr int upgradeCount = 4;
        int savedUpgradeCount = 0;

        if (!readResource("COUNT", savedUpgradeCount) ||
            savedUpgradeCount != upgradeCount)
        {
            return false;
        }

        // Temporarily store completed upgrade levels.
        std::vector<int> savedUpgradeLevels(upgradeCount, -1);

        // Read each completed upgrade level.
        for (int i = 0; i < savedUpgradeCount; ++i)
        {
            if (!std::getline(saveFile, line))
            {
                return false;
            }

            const std::size_t separator = line.find('|');

            if (separator == std::string::npos)
            {
                return false;
            }

            int upgradeType = 0;
            int upgradeLevel = 0;

            // Parse the upgrade type and completed level.
            if (!Helper::TryParseInteger(
                line.substr(0, separator), upgradeType) ||
                !Helper::TryParseInteger(
                    line.substr(separator + 1), upgradeLevel))
            {
                return false;
            }

            // Validate the saved upgrade information.
            if (upgradeType < 0 ||
                upgradeType >= upgradeCount ||
                upgradeLevel < 0 ||
                upgradeLevel > 3)
            {
                return false;
            }

            // Reject duplicate upgrade level records.
            if (savedUpgradeLevels[upgradeType] != -1)
            {
                return false;
            }

            savedUpgradeLevels[upgradeType] = upgradeLevel;
        }

        // Validate the upgrade levels section ending.
        if (!std::getline(saveFile, line) ||
            line != "[END_UPGRADE_LEVELS]")
        {
            return false;
        }

        // ================= Active Upgrade Projects ==================

        // Validate the active upgrade section header.
        if (!std::getline(saveFile, line) ||
            line != "[ACTIVE_UPGRADES]")
        {
            return false;
        }

        // Read the number of active upgrade projects.
        int activeUpgradeCount = 0;

        if (!readResource("COUNT", activeUpgradeCount) ||
            activeUpgradeCount < 0 ||
            activeUpgradeCount > upgradeCount)
        {
            return false;
        }

        // Temporarily store active upgrade records.
        std::vector<SavedUpgradeProject> savedUpgradeProjects;

        // Read each active upgrade project.
        for (int i = 0; i < activeUpgradeCount; ++i)
        {
            if (!std::getline(saveFile, line))
            {
                return false;
            }

            // Reject records ending with an empty field.
            if (line.empty() || line.back() == '|')
            {
                return false;
            }

            std::stringstream record(line);

            std::string typeText;
            std::string levelText;
            std::string daysText;
            std::string staffCountText;

            // Extract the project's fixed fields.
            if (!std::getline(record, typeText, '|') ||
                !std::getline(record, levelText, '|') ||
                !std::getline(record, daysText, '|') ||
                !std::getline(record, staffCountText, '|'))
            {
                return false;
            }

            SavedUpgradeProject saved{};
            int assignedStaffCount = 0;

            // Parse the numerical project fields.
            if (!Helper::TryParseInteger(
                typeText, saved.upgradeType) ||
                !Helper::TryParseInteger(
                    levelText, saved.targetLevel) ||
                !Helper::TryParseInteger(
                    daysText, saved.daysRemaining) ||
                !Helper::TryParseInteger(
                    staffCountText, assignedStaffCount))
            {
                return false;
            }

            // Validate the upgrade type.
            if (saved.upgradeType < 0 ||
                saved.upgradeType >= upgradeCount)
            {
                return false;
            }

            // Validate the assigned personnel count.
            if (assignedStaffCount !=
                facility.getUpgradeRequiredStaff(saved.upgradeType) ||
                assignedStaffCount <= 0 ||
                assignedStaffCount > staffCount)
            {
                return false;
            }

            // Read each assigned staff ID.
            for (int j = 0; j < assignedStaffCount; ++j)
            {
                std::string staffIDText;
                int staffID = 0;

                if (!std::getline(record, staffIDText, '|') ||
                    !Helper::TryParseInteger(staffIDText, staffID) ||
                    staffID <= 0)
                {
                    return false;
                }

                saved.assignedStaffIds.push_back(staffID);
            }

            // Reject unexpected additional fields.
            std::string extraField;

            if (std::getline(record, extraField, '|'))
            {
                return false;
            }

            // Store the parsed upgrade project.
            savedUpgradeProjects.push_back(std::move(saved));
        }

        // Validate the active upgrade section ending.
        if (!std::getline(saveFile, line) ||
            line != "[END_ACTIVE_UPGRADES]")
        {
            return false;
        }

        // ================= Completed Departments ====================

// Validate the department registry section header.
        if (!std::getline(saveFile, line) ||
            line != "[DEPARTMENTS]")
        {
            return false;
        }

        // Validate the number of saved department records.
        constexpr int departmentCount = 10;
        int savedDepartmentCount = 0;

        if (!readResource("COUNT", savedDepartmentCount) ||
            savedDepartmentCount != departmentCount)
        {
            return false;
        }

        // Temporarily store department construction states.
        std::vector<bool> savedDepartments(departmentCount, false);

        // Track which department records have been encountered.
        std::vector<bool> recordedDepartments(departmentCount, false);

        // Read each department construction state.
        for (int i = 0; i < savedDepartmentCount; ++i)
        {
            if (!std::getline(saveFile, line))
            {
                return false;
            }

            const std::size_t separator = line.find('|');

            if (separator == std::string::npos)
            {
                return false;
            }

            int departmentType = 0;
            int builtState = 0;

            // Parse the department type and construction state.
            if (!Helper::TryParseInteger(
                line.substr(0, separator), departmentType) ||
                !Helper::TryParseInteger(
                    line.substr(separator + 1), builtState))
            {
                return false;
            }

            // Validate the department type and construction state.
            if (departmentType < 0 ||
                departmentType >= departmentCount ||
                (builtState != 0 && builtState != 1))
            {
                return false;
            }

            // Reject duplicate department records.
            if (recordedDepartments[departmentType])
            {
                return false;
            }

            recordedDepartments[departmentType] = true;
            savedDepartments[departmentType] = (builtState == 1);
        }

        // Validate the department registry section ending.
        if (!std::getline(saveFile, line) ||
            line != "[END_DEPARTMENTS]")
        {
            return false;
        }

        // ================= Active Department Projects ===============

        // Validate the active department section header.
        if (!std::getline(saveFile, line) ||
            line != "[ACTIVE_DEPARTMENTS]")
        {
            return false;
        }

        // Read the number of active department projects.
        int activeDepartmentCount = 0;

        if (!readResource("COUNT", activeDepartmentCount) ||
            activeDepartmentCount < 0 ||
            activeDepartmentCount > departmentCount)
        {
            return false;
        }

        // Temporarily store active department records.
        std::vector<SavedDepartmentProject> savedDepartmentProjects;

        // Read each active department project.
        for (int i = 0; i < activeDepartmentCount; ++i)
        {
            if (!std::getline(saveFile, line))
            {
                return false;
            }

            // Reject empty records and trailing separators.
            if (line.empty() || line.back() == '|')
            {
                return false;
            }

            std::stringstream record(line);

            std::string typeText;
            std::string daysText;
            std::string staffCountText;

            // Extract the project's fixed fields.
            if (!std::getline(record, typeText, '|') ||
                !std::getline(record, daysText, '|') ||
                !std::getline(record, staffCountText, '|'))
            {
                return false;
            }

            SavedDepartmentProject saved{};
            int assignedStaffCount = 0;

            // Parse the numerical project fields.
            if (!Helper::TryParseInteger(
                typeText, saved.departmentType) ||
                !Helper::TryParseInteger(
                    daysText, saved.daysRemaining) ||
                !Helper::TryParseInteger(
                    staffCountText, assignedStaffCount))
            {
                return false;
            }

            // Validate the department type.
            if (saved.departmentType < 0 ||
                saved.departmentType >= departmentCount)
            {
                return false;
            }

            // Validate the assigned personnel count.
            if (assignedStaffCount !=
                facility.getDepartmentRequiredStaff(saved.departmentType) ||
                assignedStaffCount <= 0 ||
                assignedStaffCount > staffCount)
            {
                return false;
            }

            // Read each assigned staff ID.
            for (int j = 0; j < assignedStaffCount; ++j)
            {
                std::string staffIDText;
                int staffID = 0;

                if (!std::getline(record, staffIDText, '|') ||
                    !Helper::TryParseInteger(staffIDText, staffID) ||
                    staffID <= 0)
                {
                    return false;
                }

                saved.assignedStaffIds.push_back(staffID);
            }

            // Reject unexpected additional fields.
            std::string extraField;

            if (std::getline(record, extraField, '|'))
            {
                return false;
            }

            // Store the parsed department project.
            savedDepartmentProjects.push_back(std::move(saved));
        }

        // Validate the active department section ending.
        if (!std::getline(saveFile, line) ||
            line != "[END_ACTIVE_DEPARTMENTS]")
        {
            return false;
        }

        // ================= State Restoration ========================

        // Reconstruct the saved state inside a temporary facility.
        Facility restoredFacility;

        // Restore facility resources.
        if (!restoredFacility.restoreResources(
            savedDay,
            savedPower,
            savedCredits,
            savedStability,
            savedResearch))
        {
            return false;
        }

        // Restore the anomaly registry.
        if (!restoredFacility.restoreAnomalies(savedAnomalies))
        {
            return false;
        }

        // Restore the personnel registry.
        if (!restoredFacility.restoreStaffRoster(
            std::move(savedStaff)))
        {
            return false;
        }

        // Restore completed upgrades and active construction.
        if (!restoredFacility.restoreFacilityUpgrades(
            savedUpgradeLevels,
            savedUpgradeProjects))
        {
            return false;
        }

        // Restore completed departments and active construction.
        if (!restoredFacility.restoreFacilityDepartments(
            savedDepartments,
            savedDepartmentProjects))
        {
            return false;
        }

        // Transfer the reconstructed state into the existing facility.
        facility = std::move(restoredFacility);

        return true;

    }
}
