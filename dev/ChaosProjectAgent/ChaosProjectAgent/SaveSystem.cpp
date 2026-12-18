
// ============================================================
// SaveSystem.cpp
// Purpose: Implements file input and output for persistent
//          anomaly//containment game state.
// ============================================================

// ======================== Includes ==========================

#include "Anomaly.h"
#include "AnomalyDatabase.h"
#include "AX000Message.h"
#include "AX000MessageDatabase.h"
#include "CommunicationSchedule.h"
#include "ContainmentSpecialist.h"
#include "Engineer.h"
#include "Facility.h"
#include "FacilityDepartmentProject.h"
#include "FacilityProject.h"
#include "FacilityUpgrade.h"
#include "Helper.h"
#include "MedicalOfficer.h"
#include "Mission.h"
#include "MissionDatabase.h"
#include "MissionSpecialist.h"
#include "Researcher.h"
#include "SaveSystem.h"
#include "SecretConsole.h"
#include "SecurityOfficer.h"
#include "Staff.h"
#include "Technician.h"
#include "Tech.h"
#include "TechDatabase.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <limits>
#include <memory>
#include <sstream>
#include <string>
#include <system_error>
#include <utility>
#include <vector>
#include <Windows.h>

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

        if (staff_type == "Engineer")
        {
            return std::make_unique<Engineer>(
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
    // Save facility state using a default mission database.
    bool saveFacility(
        const Facility& facility,
        const std::string& file_path
    )
    {
        const MissionDatabase missionDatabase;

        return saveFacility(
            facility,
            missionDatabase,
            file_path
        );
    }

    // Save the facility and mission database.
    bool saveFacility(
        const Facility& facility,
        const MissionDatabase& mission_database,
        const std::string& file_path)
    {
        const SecretConsole secretConsole;

        return saveFacility(
            facility,
            mission_database,
            secretConsole,
            false,
            file_path
        );
    }

    // Save the complete persistent gameplay state.
    bool saveFacility(
        const Facility& facility,
        const MissionDatabase& mission_database,
        const SecretConsole& secret_console,
        bool asphodel_unlocked,
        const std::string& file_path)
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
        
        // Construct a temporary path beside the primary save file.
        std::filesystem::path temporaryPath = savePath;
        temporaryPath += ".tmp";

        // Inspect the temporary save destination.
        std::error_code pathError;

        const auto temporaryStatus =
            std::filesystem::symlink_status(
                temporaryPath,
                pathError
            );

        // Allow a nonexistent temporary file.
        if (pathError &&
            temporaryStatus.type() !=
            std::filesystem::file_type::not_found)
        {
            return false;
        }

        // Reject existing destinations that are not regular files.
        if (std::filesystem::exists(temporaryStatus) &&
            !std::filesystem::is_regular_file(temporaryStatus))
        {
            return false;
        }

        // Open the temporary file without modifying the primary save.
        std::ofstream saveFile(
            temporaryPath,
            std::ios::out | std::ios::trunc
        );

        // Verify that the temporary file opened successfully.
        if (!saveFile.is_open())
        {
            return false;
        }

        // Write the save-file identification and version.
        saveFile << "ANOMALY_CONTAINMENT_SAVE\n";
        saveFile << "VERSION|2\n";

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
        constexpr int upgradeCount = 8;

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

        // ================= Mission Registry ========================

        // Retrieve all registered mission definitions and states.
        const std::vector<Mission>& missions =
            mission_database.getMissions();

        // Write the mission registry section.
        saveFile << "[MISSIONS]\n";

        // Record the number of missions.
        saveFile << "COUNT|" << missions.size() << '\n';

        // Serialize each mission's persistent state.
        for (const Mission& mission : missions)
        {
            // Retrieve personnel assigned to this mission.
            const std::vector<int> assignedStaff =
                facility.getMissionAssignedStaffIDs(
                    mission.getMissionID()
                );

            // Write the mission state and assigned personnel count.
            saveFile << mission.getMissionID()
                << '|'
                << mission.getDaysRemaining()
                << '|'
                << (mission.getIsActive() ? 1 : 0)
                << '|'
                << (mission.getIsCompleted() ? 1 : 0)
                << '|'
                << static_cast<int>(mission.getOutcome())
                << '|'
                << (mission.getRewardsProcessed() ? 1 : 0)
                << '|'
                << assignedStaff.size();

            // Write the IDs of assigned personnel.
            for (int staffID : assignedStaff)
            {
                saveFile << '|' << staffID;
            }

            saveFile << '\n';
        }

        // Mark the end of the mission registry section.
        saveFile << "[END_MISSIONS]\n";

        // ================= Restricted Communications ===============

        saveFile << "[COMMUNICATIONS]\n";

        // Preserve restricted console access.
        saveFile << "CONSOLE_ACCESSED|"
            << (secret_console.hasBeenAccessed() ? 1 : 0)
            << '\n';

        // Preserve Asphodel's unlock state.
        saveFile << "ASPHODEL_UNLOCKED|"
            << (asphodel_unlocked ? 1 : 0)
            << '\n';

        // Retrieve the registered communication transmissions.
        const std::vector<AX000Message>& messages =
            secret_console.messageDatabase.getMessages();

        // Record the number of registered transmissions.
        saveFile << "COUNT|" << messages.size() << '\n';

        // Preserve each transmission's delivery and read states.
        for (const AX000Message& message : messages)
        {
            saveFile << message.getMessageID()
                << '|'
                << (message.getIsDelivered() ? 1 : 0)
                << '|'
                << (message.getHasBeenRead() ? 1 : 0)
                << '\n';
        }

        saveFile << "[END_COMMUNICATIONS]\n";

        // ================= Technology Registry =====================

        // Retrieve all registered facility technologies.
        const std::vector<Tech>& technologies =
            facility.getTechnologies();

        // Write the technology registry section.
        saveFile << "[TECHNOLOGIES]\n";

        // Record the number of registered technologies.
        saveFile << "COUNT|" << technologies.size() << '\n';

        // Serialize each technology's persistent development state.
        for (const Tech& tech : technologies)
        {
            // Retrieve personnel assigned to this technology.
            const std::vector<int> assignedStaff =
                facility.getTechAssignedStaffIDs(
                    tech.getTechID()
                );

            // Write development progress, status, and assignment count.
            saveFile << tech.getTechID()
                << '|'
                << tech.getDevelopmentProgress()
                << '|'
                << (tech.getIsUnderDevelopment() ? 1 : 0)
                << '|'
                << (tech.getIsUnlocked() ? 1 : 0)
                << '|'
                << assignedStaff.size();

            // Preserve the IDs of assigned Engineers.
            for (int staffID : assignedStaff)
            {
                saveFile << '|' << staffID;
            }

            saveFile << '\n';
        }

        // Mark the end of the technology registry section.
        saveFile << "[END_TECHNOLOGIES]\n";

        // ================= Atomic Save Commit ======================

        // Flush and close the temporary save file.
        saveFile.flush();
        saveFile.close();

        // Discard the temporary record if writing failed.
        if (saveFile.fail())
        {
            std::error_code cleanupError;

            std::filesystem::remove(
                temporaryPath,
                cleanupError
            );

            return false;
        }

        // Replace the primary save only after successful writing.
        const BOOL replacementSuccessful = MoveFileExW(
            temporaryPath.c_str(),
            savePath.c_str(),
            MOVEFILE_REPLACE_EXISTING |
            MOVEFILE_WRITE_THROUGH
        );

        // Preserve the existing save if replacement fails.
        if (!replacementSuccessful)
        {
            std::error_code cleanupError;

            std::filesystem::remove(
                temporaryPath,
                cleanupError
            );

            return false;
        }

        // Confirm successful archival of the gameplay state.
        return true;
    }

    // Load facility state using a temporary mission database.
    bool loadFacility(
        Facility& facility,
        const std::string& file_path
    )
    {
        MissionDatabase missionDatabase;

        return loadFacility(
            facility,
            missionDatabase,
            file_path
        );
    }

    // Restore the facility and mission database.
    bool loadFacility(
        Facility& facility,
        MissionDatabase& mission_database,
        const std::string& file_path)
    {
        SecretConsole secretConsole;
        bool asphodelUnlocked = false;

        return loadFacility(
            facility,
            mission_database,
            secretConsole,
            asphodelUnlocked,
            file_path
        );
    }

    // Restore the complete persistent gameplay state.
    bool loadFacility(
        Facility& facility,
        MissionDatabase& mission_database,
        SecretConsole& secret_console,
        bool& asphodel_unlocked,
        const std::string& file_path)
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

        // Read the saved file format version.
        if (!std::getline(saveFile, line))
        {
            return false;
        }

        // Support both original and technology-enabled saves.
        int saveVersion = 0;

        if (line == "VERSION|1")
        {
            saveVersion = 1;
        }
        else if (line == "VERSION|2")
        {
            saveVersion = 2;
        }
        else
        {
            // Reject unsupported save-file versions.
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
        constexpr int upgradeCount = 8;
        int savedUpgradeCount = 0;

        // Accept the original or expanded upgrade registry.
        if (!readResource("COUNT", savedUpgradeCount) ||
            (savedUpgradeCount != 4 &&
                savedUpgradeCount != upgradeCount))
        {
            return false;
        }

        // Temporarily store completed upgrade levels.
        std::vector<int> savedUpgradeLevels(upgradeCount, -1);

        // Initialize advanced upgrades when loading a four-upgrade save.
        if (savedUpgradeCount == 4)
        {
            for (int i = 4; i < upgradeCount; ++i)
            {
                savedUpgradeLevels[i] = 0;
            }
        }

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
                upgradeType >= savedUpgradeCount ||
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
            activeUpgradeCount > savedUpgradeCount)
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
                saved.upgradeType >= savedUpgradeCount)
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

        // ================= Mission Registry ========================

        // Validate the mission registry section header.
        if (!std::getline(saveFile, line) ||
            line != "[MISSIONS]")
        {
            return false;
        }

        // Create a temporary mission database for restoration.
        MissionDatabase restoredMissionDatabase;

        // Read and validate the number of saved missions.
        int savedMissionCount = 0;

        if (!readResource("COUNT", savedMissionCount) ||
            savedMissionCount != static_cast<int>(
                restoredMissionDatabase.getMissions().size()))
        {
            return false;
        }

        // Track restored mission IDs and personnel assignments.
        std::vector<int> restoredMissionIDs;
        std::vector<MissionAssignment> savedMissionAssignments;

        // Read each saved mission record.
        for (int i = 0; i < savedMissionCount; ++i)
        {
            if (!std::getline(saveFile, line) ||
                line.empty() ||
                line.back() == '|')
            {
                return false;
            }

            std::stringstream record(line);

            int missionID = 0;
            int daysRemaining = 0;
            int activeState = 0;
            int completedState = 0;
            int outcomeState = 0;
            int rewardsProcessed = 0;
            int assignedStaffCount = 0;

            // Read an individual integer field.
            auto readField = [&](int& value)
                {
                    std::string field;

                    return std::getline(record, field, '|') &&
                        Helper::TryParseInteger(field, value);
                };

            // Parse the mission's persistent fields.
            if (!readField(missionID) ||
                !readField(daysRemaining) ||
                !readField(activeState) ||
                !readField(completedState) ||
                !readField(outcomeState) ||
                !readField(rewardsProcessed) ||
                !readField(assignedStaffCount))
            {
                return false;
            }

            // Validate Boolean fields.
            if ((activeState != 0 && activeState != 1) ||
                (completedState != 0 && completedState != 1) ||
                (rewardsProcessed != 0 && rewardsProcessed != 1))
            {
                return false;
            }

            // Validate the mission outcome.
            if (outcomeState < static_cast<int>(MissionOutcome::Pending) ||
                outcomeState > static_cast<int>(MissionOutcome::CriticalIncident))
            {
                return false;
            }

            // Retrieve the corresponding mission definition.
            Mission* mission =
                restoredMissionDatabase.getMissionByID(missionID);

            if (mission == nullptr)
            {
                return false;
            }

            // Reject duplicate mission records.
            if (std::find(
                restoredMissionIDs.begin(),
                restoredMissionIDs.end(),
                missionID) != restoredMissionIDs.end())
            {
                return false;
            }

            // Restore and validate the mission's lifecycle state.
            if (!mission->restoreMissionState(
                daysRemaining,
                activeState == 1,
                completedState == 1,
                static_cast<MissionOutcome>(outcomeState),
                rewardsProcessed == 1))
            {
                return false;
            }

            // Started missions require a completed Operations Center.
            if ((activeState == 1 || completedState == 1) &&
                !savedDepartments[0])
            {
                return false;
            }

            // Active and unprocessed completed missions retain personnel.
            const bool requiresPersonnel =
                activeState == 1 ||
                (completedState == 1 && rewardsProcessed == 0);

            const int expectedStaffCount =
                requiresPersonnel ? mission->getRequiredStaff() : 0;

            // Validate the assigned personnel count.
            if (assignedStaffCount != expectedStaffCount ||
                assignedStaffCount < 0 ||
                assignedStaffCount > staffCount)
            {
                return false;
            }

            MissionAssignment assignment{};
            assignment.missionID = missionID;

            // Read assigned personnel IDs.
            for (int j = 0; j < assignedStaffCount; ++j)
            {
                int staffID = 0;

                if (!readField(staffID) || staffID <= 0)
                {
                    return false;
                }

                assignment.assignedStaffIDs.push_back(staffID);
            }

            // Reject unexpected additional fields.
            std::string extraField;

            if (std::getline(record, extraField, '|'))
            {
                return false;
            }

            // Store missions that retain personnel assignments.
            if (requiresPersonnel)
            {
                savedMissionAssignments.push_back(
                    std::move(assignment)
                );
            }

            restoredMissionIDs.push_back(missionID);
        }

        // Validate the mission registry section ending.
        if (!std::getline(saveFile, line) ||
            line != "[END_MISSIONS]")
        {
            return false;
        }

        // ================= Restricted Communications ===============

        // Verify the restricted communications section.
        if (!std::getline(saveFile, line) ||
            line != "[COMMUNICATIONS]")
        {
            return false;
        }

        // Store the saved restricted access flags.
        int savedConsoleAccessed = 0;
        int savedAsphodelUnlocked = 0;

        // Read and validate restricted access flags.
        if (!readResource("CONSOLE_ACCESSED", savedConsoleAccessed) ||
            !readResource("ASPHODEL_UNLOCKED", savedAsphodelUnlocked))
        {
            return false;
        }

        if ((savedConsoleAccessed != 0 && savedConsoleAccessed != 1) ||
            (savedAsphodelUnlocked != 0 && savedAsphodelUnlocked != 1))
        {
            return false;
        }

        // Construct an independent restricted console.
        SecretConsole restoredSecretConsole;

        restoredSecretConsole.restoreAccessState(
            savedConsoleAccessed == 1
        );

        // Retrieve the current transmission registry size.
        const int expectedMessageCount = static_cast<int>(
            restoredSecretConsole.messageDatabase.getMessages().size()
            );

        // Preserve compatibility with the original message registry.
        constexpr int legacyMessageCount = 4;

        // Read and validate the saved transmission count.
        int savedMessageCount = 0;

        if (!readResource("COUNT", savedMessageCount) ||
            (savedMessageCount != legacyMessageCount &&
                savedMessageCount != expectedMessageCount))
        {
            return false;
        }

        // Identify saves created before the narrative expansion.
        const bool legacyCommunicationRegistry =
            savedMessageCount == legacyMessageCount;

        // Track restored message IDs to prevent duplicate records.
        std::vector<int> restoredMessageIDs;

        // Reconstruct individual transmission states.
        for (int i = 0; i < savedMessageCount; ++i)
        {
            if (!std::getline(saveFile, line) ||
                line.empty() ||
                line.back() == '|')
            {
                return false;
            }

            std::stringstream record(line);

            int messageID = 0;
            int deliveredState = 0;
            int readState = 0;

            // Read and validate an integer record field.
            auto readField = [&](int& value)
                {
                    std::string field;

                    return std::getline(record, field, '|') &&
                        Helper::TryParseInteger(field, value);
                };

            // Read the transmission record.
            if (!readField(messageID) ||
                !readField(deliveredState) ||
                !readField(readState))
            {
                return false;
            }

            // Reject invalid Boolean values.
            if ((deliveredState != 0 && deliveredState != 1) ||
                (readState != 0 && readState != 1))
            {
                return false;
            }

            // Reject unexpected record fields.
            std::string extraField;

            if (std::getline(record, extraField, '|'))
            {
                return false;
            }

            // Reject duplicate transmission records.
            if (std::find(
                restoredMessageIDs.begin(),
                restoredMessageIDs.end(),
                messageID) != restoredMessageIDs.end())
            {
                return false;
            }

            // Legacy communication saves may only contain
            // the original four transmission IDs.
            if (legacyCommunicationRegistry &&
                (messageID < 1 || messageID > legacyMessageCount))
            {
                return false;
            }

            // Retrieve the original transmission definition.
            AX000Message* message =
                restoredSecretConsole.messageDatabase.getMessageByID(
                    messageID
                );

            if (message == nullptr)
            {
                return false;
            }

            // Delivered messages require previous console access.
            if (deliveredState == 1 && savedConsoleAccessed == 0)
            {
                return false;
            }

            // AX008 transmissions require Asphodel to be unlocked.
            if (deliveredState == 1 &&
                message->getSenderID() == "AX008" &&
                savedAsphodelUnlocked == 0)
            {
                return false;
            }

            // Restore the validated transmission state.
            if (!message->restoreMessageState(
                deliveredState == 1,
                readState == 1))
            {
                return false;
            }

            restoredMessageIDs.push_back(messageID);
        }

        // Verify the end of the restricted communications section.
        if (!std::getline(saveFile, line) ||
            line != "[END_COMMUNICATIONS]")
        {
            return false;
        }

        // ================= Technology Registry =====================

        // Initialize the master technology catalog.
        TechDatabase techDatabase;
        techDatabase.initializeCatalog();

        // Temporarily store saved technology development states.
        std::vector<SavedTechnologyState> savedTechnologies;

        // Technology records are available in Version 2 saves.
        if (saveVersion >= 2)
        {
            // Validate the technology registry section header.
            if (!std::getline(saveFile, line) ||
                line != "[TECHNOLOGIES]")
            {
                return false;
            }

            // Read and validate the number of saved technologies.
            int savedTechCount = 0;

            if (!readResource("COUNT", savedTechCount) ||
                savedTechCount < 0 ||
                savedTechCount > techDatabase.getCatalogSize())
            {
                return false;
            }

            // Read each saved technology record.
            for (int i = 0; i < savedTechCount; ++i)
            {
                // Reject empty records and trailing separators.
                if (!std::getline(saveFile, line) ||
                    line.empty() ||
                    line.back() == '|')
                {
                    return false;
                }

                std::stringstream record(line);

                SavedTechnologyState saved{};

                int developmentState = 0;
                int unlockedState = 0;
                int assignedStaffCount = 0;

                // Read and validate an integer record field.
                auto readField = [&](int& value)
                    {
                        std::string field;

                        return std::getline(record, field, '|') &&
                            Helper::TryParseInteger(field, value);
                    };

                // Read the technology's persistent fields.
                if (!readField(saved.techID) ||
                    !readField(saved.developmentProgress) ||
                    !readField(developmentState) ||
                    !readField(unlockedState) ||
                    !readField(assignedStaffCount))
                {
                    return false;
                }

                // Reject invalid Boolean values.
                if ((developmentState != 0 &&
                    developmentState != 1) ||
                    (unlockedState != 0 &&
                        unlockedState != 1))
                {
                    return false;
                }

                // Reject unrecognized technology IDs.
                if (!techDatabase.containsTech(saved.techID))
                {
                    return false;
                }

                // Validate the assigned personnel count.
                if (assignedStaffCount < 0 ||
                    assignedStaffCount > staffCount)
                {
                    return false;
                }

                // Convert validated status fields to Boolean values.
                saved.isUnderDevelopment = (developmentState == 1);
                saved.isUnlocked = (unlockedState == 1);

                // Read assigned Engineer IDs.
                for (int j = 0; j < assignedStaffCount; ++j)
                {
                    int staffID = 0;

                    if (!readField(staffID) || staffID <= 0)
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

                // Store the parsed technology record.
                savedTechnologies.push_back(std::move(saved));
            }

            // Validate the technology registry section ending.
            if (!std::getline(saveFile, line) ||
                line != "[END_TECHNOLOGIES]")
            {
                return false;
            }
        }

        // ================= Narrative Continuity Validation ==========

        // Validate a scheduled transmission against its delivery rules.
        auto validateTransmission =
            [&](const CommunicationSchedule::TransmissionRule& rule)
            {
                // Retrieve the registered transmission.
                const AX000Message* message =
                    restoredSecretConsole.messageDatabase.getMessageByID(
                        rule.messageID
                    );

                // Reject missing transmission definitions.
                if (message == nullptr)
                {
                    return false;
                }

                // Undelivered transmissions require no further validation.
                if (!message->getIsDelivered())
                {
                    return true;
                }

                // Reject transmissions delivered before their scheduled day.
                if (savedDay < rule.earliestDay)
                {
                    return false;
                }

                // Verify the Asphodel unlock requirement.
                if (rule.requiresAsphodel &&
                    savedAsphodelUnlocked == 0)
                {
                    return false;
                }

                // Verify the preceding transmission when required.
                if (rule.prerequisiteMessageID != 0)
                {
                    const AX000Message* prerequisite =
                        restoredSecretConsole.messageDatabase.getMessageByID(
                            rule.prerequisiteMessageID
                        );

                    if (prerequisite == nullptr ||
                        !prerequisite->getIsDelivered() ||
                        !prerequisite->getHasBeenRead())
                    {
                        return false;
                    }
                }

                return true;
            };

        // Validate Appleman's communication sequence.
        for (const auto& rule : CommunicationSchedule::applemanRules)
        {
            if (!validateTransmission(rule))
            {
                return false;
            }
        }

        // Validate Asphodel's communication sequence.
        for (const auto& rule : CommunicationSchedule::asphodelRules)
        {
            if (!validateTransmission(rule))
            {
                return false;
            }
        }

        // Asphodel's unlock requires AX008 in the anomaly registry.
        if (savedAsphodelUnlocked == 1)
        {
            bool asphodelRegistered = false;

            for (const Anomaly& anomaly : savedAnomalies)
            {
                if (anomaly.getAnomalyId() == 8)
                {
                    asphodelRegistered = true;
                    break;
                }
            }

            if (!asphodelRegistered)
            {
                return false;
            }
        }

        // Advanced upgrades require a completed Facility Expansion.
        if (!savedDepartments[9])
        {
            // Reject completed advanced upgrades without authorization.
            for (int i = 4; i < upgradeCount; ++i)
            {
                if (savedUpgradeLevels[i] > 0)
                {
                    return false;
                }
            }

            // Reject active advanced upgrade construction.
            for (const SavedUpgradeProject& project : savedUpgradeProjects)
            {
                if (project.upgradeType >= 4)
                {
                    return false;
                }
            }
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

        // Restore mission personnel assignments.
        if (!restoredFacility.restoreMissionAssignments(
            savedMissionAssignments))
        {
            return false;
        }

        // Initialize the restored facility's technology registry.
        restoredFacility.initializeTechnologies(techDatabase);

        // Restore technology development states and Engineer assignments.
        if (!restoredFacility.restoreTechnologies(
            savedTechnologies))
        {
            return false;
        }

        // Commit the validated persistent gameplay state.
        facility = std::move(restoredFacility);
        mission_database = std::move(restoredMissionDatabase);
        secret_console = std::move(restoredSecretConsole);
        asphodel_unlocked = (savedAsphodelUnlocked == 1);

        return true;

    }
}
