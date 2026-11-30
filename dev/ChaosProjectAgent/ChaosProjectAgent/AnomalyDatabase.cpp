
#include "AnomalyDatabase.h"
#include <algorithm>


namespace Archive
{
    // ========================================================
    // DOSSIER MANAGEMENT
    // ========================================================

    // --------------------------------------------------------
    // ADD DOSSIER
    // --------------------------------------------------------

    bool AnomalyDatabase::addDossier(const AnomalyDossier& dossier)
    {
        if (!isValidDossier(dossier))
        {
            return false;
        }

        if (dossierExists(dossier.id) ||
            designationExists(dossier.designation))
        {
            return false;
        }

        dossiers.push_back(dossier);
        incrementDatabaseRevision();

        return true;
    }


    // --------------------------------------------------------
    // UPDATE DOSSIER
    // --------------------------------------------------------

    bool AnomalyDatabase::updateDossier(const AnomalyDossier& updatedDossier)
    {
        if (!isValidDossier(updatedDossier))
        {
            return false;
        }

        for (auto& dossier : dossiers)
        {
            if (dossier.id == updatedDossier.id)
            {
                for (const auto& existingDossier : dossiers)
                {
                    if (existingDossier.id != updatedDossier.id &&
                        existingDossier.designation == updatedDossier.designation)
                    {
                        return false;
                    }
                }

                dossier = updatedDossier;
                incrementDatabaseRevision();

                return true;
            }
        }

        return false;
    }


    // --------------------------------------------------------
    // REMOVE DOSSIER
    // --------------------------------------------------------

    bool AnomalyDatabase::removeDossier(const std::string& id)
    {
        for (auto it = dossiers.begin(); it != dossiers.end(); ++it)
        {
            if (it->id == id)
            {
                dossiers.erase(it);
                incrementDatabaseRevision();

                return true;
            }
        }

        return false;
    }


    // --------------------------------------------------------
    // CLEAR DATABASE
    // --------------------------------------------------------

    void AnomalyDatabase::clearDatabase()
    {
        if (!dossiers.empty())
        {
            dossiers.clear();
            incrementDatabaseRevision();
        }
    }


    // --------------------------------------------------------
    // RESET DATABASE
    // --------------------------------------------------------

    void AnomalyDatabase::resetDatabase()
    {
        if (!dossiers.empty())
        {
            dossiers.clear();
            incrementDatabaseRevision();
        }
    }


    // ========================================================
    // VALIDATION
    // ========================================================

    // --------------------------------------------------------
    // DOSSIER VALIDATION
    // --------------------------------------------------------

    bool AnomalyDatabase::isValidDossier(const AnomalyDossier& dossier) const
    {
        if (dossier.id.empty())
        {
            return false;
        }

        if (dossier.designation.empty())
        {
            return false;
        }

        return true;
    }


    // ========================================================
    // EXISTENCE CHECKS
    // ========================================================

    // --------------------------------------------------------
    // DOSSIER ID
    // --------------------------------------------------------

    bool AnomalyDatabase::dossierExists(const std::string& id) const
    {
        for (const auto& dossier : dossiers)
        {
            if (dossier.id == id)
            {
                return true;
            }
        }

        return false;
    }


    // --------------------------------------------------------
    // DESIGNATION
    // --------------------------------------------------------

    bool AnomalyDatabase::designationExists(const std::string& designation) const
    {
        for (const auto& dossier : dossiers)
        {
            if (dossier.designation == designation)
            {
                return true;
            }
        }

        return false;
    }


    // --------------------------------------------------------
    // ALIAS
    // --------------------------------------------------------

    bool AnomalyDatabase::aliasExists(const std::string& alias) const
    {
        for (const auto& dossier : dossiers)
        {
            for (const auto& existingAlias : dossier.aliases)
            {
                if (existingAlias == alias)
                {
                    return true;
                }
            }
        }

        return false;
    }


    // ========================================================
    // INTERNAL DATABASE UTILITIES
    // ========================================================

    // --------------------------------------------------------
    // INCREMENT DATABASE REVISION
    // --------------------------------------------------------

    void AnomalyDatabase::incrementDatabaseRevision()
    {
        ++databaseRevision;
    }


    // ========================================================
    // DATABASE INFORMATION
    // ========================================================

    // --------------------------------------------------------
    // DOSSIER COUNT
    // --------------------------------------------------------

    std::size_t AnomalyDatabase::getDossierCount() const
    {
        return dossiers.size();
    }


    // --------------------------------------------------------
    // DATABASE REVISION
    // --------------------------------------------------------

    int AnomalyDatabase::getDatabaseRevision() const
    {
        return databaseRevision;
    }


    // --------------------------------------------------------
    // EMPTY DATABASE CHECK
    // --------------------------------------------------------

    bool AnomalyDatabase::isEmpty() const
    {
        return dossiers.empty();
    }


    // ========================================================
    // SEARCH AND RETRIEVAL
    // ========================================================

    // --------------------------------------------------------
    // FIND BY DESIGNATION
    // --------------------------------------------------------

    std::vector<const AnomalyDossier*> AnomalyDatabase::findDossiersByDesignation(
        const std::string& designation) const
    {
        std::vector<const AnomalyDossier*> results;

        for (const auto& dossier : dossiers)
        {
            if (dossier.designation == designation)
            {
                results.push_back(&dossier);
            }
        }

        return results;
    }


    // --------------------------------------------------------
    // FIND BY ALIAS
    // --------------------------------------------------------

    std::vector<const AnomalyDossier*> AnomalyDatabase::findDossiersByAlias(
        const std::string& alias) const
    {
        std::vector<const AnomalyDossier*> results;

        for (const auto& dossier : dossiers)
        {
            for (const auto& currentAlias : dossier.aliases)
            {
                if (currentAlias == alias)
                {
                    results.push_back(&dossier);
                    break;
                }
            }
        }

        return results;
    }


    // --------------------------------------------------------
    // TEXT SEARCH
    // Searches IDs, designations, and aliases.
    // --------------------------------------------------------

    std::vector<const AnomalyDossier*> AnomalyDatabase::searchDossiers(
        const std::string& searchTerm) const
    {
        std::vector<const AnomalyDossier*> results;

        for (const auto& dossier : dossiers)
        {
            if (dossier.id.find(searchTerm) != std::string::npos ||
                dossier.designation.find(searchTerm) != std::string::npos)
            {
                results.push_back(&dossier);
                continue;
            }

            for (const auto& alias : dossier.aliases)
            {
                if (alias.find(searchTerm) != std::string::npos)
                {
                    results.push_back(&dossier);
                    break;
                }
            }
        }

        return results;
    }


    // --------------------------------------------------------
    // FIND BY ID
    // --------------------------------------------------------

    const AnomalyDossier* AnomalyDatabase::findDossierById(
        const std::string& id) const
    {
        for (const auto& dossier : dossiers)
        {
            if (dossier.id == id)
            {
                return &dossier;
            }
        }

        return nullptr;
    }


    // --------------------------------------------------------
    // GET DOSSIER COPY
    // --------------------------------------------------------

    bool AnomalyDatabase::getDossierCopy(
        const std::string& id,
        AnomalyDossier& output) const
    {
        for (const auto& dossier : dossiers)
        {
            if (dossier.id == id)
            {
                output = dossier;
                return true;
            }
        }

        return false;
    }


    // ========================================================
    // CLASSIFICATION FILTERS
    // ========================================================

    // --------------------------------------------------------
    // FILTER BY THREAT LEVEL
    // --------------------------------------------------------

    std::vector<const AnomalyDossier*> AnomalyDatabase::findDossiersByThreatLevel(
        ThreatLevel level) const
    {
        std::vector<const AnomalyDossier*> results;

        for (const auto& dossier : dossiers)
        {
            if (dossier.threatLevel == level)
            {
                results.push_back(&dossier);
            }
        }

        return results;
    }


    // --------------------------------------------------------
    // FILTER BY CONTAINMENT DIFFICULTY
    // --------------------------------------------------------

    std::vector<const AnomalyDossier*> AnomalyDatabase::findDossiersByContainmentDifficulty(
        ContainmentDifficulty difficulty) const
    {
        std::vector<const AnomalyDossier*> results;

        for (const auto& dossier : dossiers)
        {
            if (dossier.containmentDifficulty == difficulty)
            {
                results.push_back(&dossier);
            }
        }

        return results;
    }


    // --------------------------------------------------------
    // FILTER BY STABILITY
    // --------------------------------------------------------

    std::vector<const AnomalyDossier*> AnomalyDatabase::findDossiersByStability(
        StabilityRating stability) const
    {
        std::vector<const AnomalyDossier*> results;

        for (const auto& dossier : dossiers)
        {
            if (dossier.stability == stability)
            {
                results.push_back(&dossier);
            }
        }

        return results;
    }


    // --------------------------------------------------------
    // COUNT BY THREAT LEVEL
    // --------------------------------------------------------

    std::size_t AnomalyDatabase::getDossierCountByThreatLevel(
        ThreatLevel level) const
    {
        std::size_t count = 0;

        for (const auto& dossier : dossiers)
        {
            if (dossier.threatLevel == level)
            {
                ++count;
            }
        }

        return count;
    }


    // --------------------------------------------------------
    // COUNT BY CONTAINMENT DIFFICULTY
    // --------------------------------------------------------

    std::size_t AnomalyDatabase::getDossierCountByContainmentDifficulty(
        ContainmentDifficulty difficulty) const
    {
        std::size_t count = 0;

        for (const auto& dossier : dossiers)
        {
            if (dossier.containmentDifficulty == difficulty)
            {
                ++count;
            }
        }

        return count;
    }


    // --------------------------------------------------------
    // COUNT BY STABILITY
    // --------------------------------------------------------

    std::size_t AnomalyDatabase::getDossierCountByStability(
        StabilityRating stability) const
    {
        std::size_t count = 0;

        for (const auto& dossier : dossiers)
        {
            if (dossier.stability == stability)
            {
                ++count;
            }
        }

        return count;
    }


    // ========================================================
    // COLLECTION ACCESS
    // ========================================================

    // --------------------------------------------------------
    // GET ALL DOSSIERS
    // --------------------------------------------------------

    const std::vector<AnomalyDossier>& AnomalyDatabase::getAllDossiers() const
    {
        return dossiers;
    }


    // ========================================================
    // SORTING
    // ========================================================

    // --------------------------------------------------------
    // SORT BY DESIGNATION
    // --------------------------------------------------------

    void AnomalyDatabase::sortDossiersByDesignation()
    {
        if (std::is_sorted(dossiers.begin(), dossiers.end(),
            [](const AnomalyDossier& a, const AnomalyDossier& b)
            {
                return a.designation < b.designation;
            }))
        {
            return;
        }

        std::sort(dossiers.begin(), dossiers.end(),
            [](const AnomalyDossier& a, const AnomalyDossier& b)
            {
                return a.designation < b.designation;
            });

        incrementDatabaseRevision();
    }


    // --------------------------------------------------------
    // SORT BY ID
    // --------------------------------------------------------

    void AnomalyDatabase::sortDossiersById()
    {
        if (std::is_sorted(dossiers.begin(), dossiers.end(),
            [](const AnomalyDossier& a, const AnomalyDossier& b)
            {
                return a.id < b.id;
            }))
        {
            return;
        }

        std::sort(dossiers.begin(), dossiers.end(),
            [](const AnomalyDossier& a, const AnomalyDossier& b)
            {
                return a.id < b.id;
            });

        incrementDatabaseRevision();
    }

} // namespace Archive
