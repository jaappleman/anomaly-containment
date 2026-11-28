
#pragma once

// ============================================================
// INCLUDES
// ============================================================

#include <cstddef>
#include <string>
#include <vector>

#include "AnomalyDossier.h"


namespace Archive
{
    // ========================================================
    // ANOMALY DATABASE
    // Manages archived anomaly dossiers, searches, and records.
    // ========================================================

    class AnomalyDatabase
    {
    private:

        // ----------------------------------------------------
        // DATABASE STORAGE
        // ----------------------------------------------------

        std::vector<AnomalyDossier> dossiers;
        int databaseRevision = 1;


        // ----------------------------------------------------
        // INTERNAL DATABASE UTILITIES
        // ----------------------------------------------------

        void incrementDatabaseRevision();


    public:

        // ====================================================
        // DOSSIER MANAGEMENT
        // ====================================================

        // Add a new dossier to the archive.
        bool addDossier(const AnomalyDossier& dossier);

        // Update an existing dossier.
        bool updateDossier(const AnomalyDossier& updatedDossier);

        // Remove a dossier using its unique ID.
        bool removeDossier(const std::string& id);

        // Remove all dossiers from the database.
        void clearDatabase();

        // Reset the database and its contents.
        void resetDatabase();


        // ====================================================
        // VALIDATION
        // ====================================================

        // Validate required dossier information.
        bool isValidDossier(const AnomalyDossier& dossier) const;


        // ====================================================
        // EXISTENCE CHECKS
        // ====================================================

        // Check whether a dossier ID exists.
        bool dossierExists(const std::string& id) const;

        // Check whether a primary designation exists.
        bool designationExists(const std::string& designation) const;

        // Check whether an alias exists.
        // Multiple dossiers may share the same alias.
        bool aliasExists(const std::string& alias) const;


        // ====================================================
        // DATABASE INFORMATION
        // ====================================================

        // Retrieve the total number of dossiers.
        std::size_t getDossierCount() const;

        // Retrieve the current database revision.
        int getDatabaseRevision() const;

        // Check whether the database contains no dossiers.
        bool isEmpty() const;


        // ====================================================
        // SEARCH AND RETRIEVAL
        // ====================================================

        // Find dossiers by their primary designation.
        std::vector<const AnomalyDossier*> findDossiersByDesignation(
            const std::string& designation) const;

        // Find dossiers by an informal alias.
        std::vector<const AnomalyDossier*> findDossiersByAlias(
            const std::string& alias) const;

        // Search IDs, designations, and aliases.
        std::vector<const AnomalyDossier*> searchDossiers(
            const std::string& searchTerm) const;

        // Find a single dossier using its unique ID.
        const AnomalyDossier* findDossierById(
            const std::string& id) const;

        // Retrieve an independent copy of a dossier.
        bool getDossierCopy(
            const std::string& id,
            AnomalyDossier& output) const;


        // ====================================================
        // CLASSIFICATION FILTERS
        // ====================================================

        // Find dossiers by threat level.
        std::vector<const AnomalyDossier*> findDossiersByThreatLevel(
            ThreatLevel level) const;

        // Find dossiers by containment difficulty.
        std::vector<const AnomalyDossier*> findDossiersByContainmentDifficulty(
            ContainmentDifficulty difficulty) const;

        // Find dossiers by stability rating.
        std::vector<const AnomalyDossier*> findDossiersByStability(
            StabilityRating stability) const;

        // Count dossiers by threat level.
        std::size_t getDossierCountByThreatLevel(
            ThreatLevel level) const;

        // Count dossiers by containment difficulty.
        std::size_t getDossierCountByContainmentDifficulty(
            ContainmentDifficulty difficulty) const;

        // Count dossiers by stability rating.
        std::size_t getDossierCountByStability(
            StabilityRating stability) const;


        // ====================================================
        // COLLECTION ACCESS
        // ====================================================

        // Access all dossiers through a read-only collection.
        const std::vector<AnomalyDossier>& getAllDossiers() const;


        // ====================================================
        // SORTING
        // ====================================================

        // Sort dossiers alphabetically by designation.
        void sortDossiersByDesignation();

        // Sort dossiers by unique ID.
        void sortDossiersById();

    };

} // namespace Archive
