
#pragma once

// ============================================================
// INCLUDES
// ============================================================

#include <string>
#include <vector>


namespace Archive
{
    // ========================================================
    // CLASSIFICATION ENUMERATIONS
    // ========================================================

    // --------------------------------------------------------
    // THREAT LEVEL
    // Describes the potential danger posed by an anomaly.
    // --------------------------------------------------------

    enum class ThreatLevel
    {
        UNASSESSED,
        LOW,
        MODERATE,
        HIGH,
        SEVERE,
        CATASTROPHIC
    };


    // --------------------------------------------------------
    // CONTAINMENT DIFFICULTY
    // Describes the difficulty of maintaining containment.
    // --------------------------------------------------------

    enum class ContainmentDifficulty
    {
        UNASSESSED,
        LOW,
        MODERATE,
        HIGH,
        CRITICAL,
        EXTREME
    };


    // --------------------------------------------------------
    // STABILITY RATING
    // Describes the current stability of an anomaly.
    // --------------------------------------------------------

    enum class StabilityRating
    {
        UNASSESSED,
        STABLE,
        MOSTLY_STABLE,
        VOLATILE,
        UNSTABLE,
        CRITICAL
    };

    
    // ========================================================
    // DOSSIER RESEARCH FIELD IDENTIFIERS
    // ========================================================

    namespace DossierFields
    {
        constexpr char Identification[] = "Identification";
        constexpr char Discovery[] = "Discovery";
        constexpr char Classification[] = "Classification";
        constexpr char Description[] = "Description";
        constexpr char Containment[] = "Containment";
        constexpr char Personnel[] = "Personnel";
        constexpr char ResearchHistory[] = "ResearchHistory";
        constexpr char Operations[] = "Operations";
        constexpr char UnknownProperties[] = "UnknownProperties";
        constexpr char Administration[] = "Administration";
        constexpr char RecordAdministration[] = "RecordAdministration";
    }


    // ========================================================
    // ANOMALY DOSSIER
    // Central documentation record for an archived anomaly.
    // ========================================================

    struct AnomalyDossier
    {
        // ----------------------------------------------------
        // IDENTIFICATION
        // Unique identifiers, designations, and discovery data.
        // ----------------------------------------------------

        std::string id;
        std::string designation;
        std::vector<std::string> aliases;
        std::string discoveryLocation;
        std::string discoveryDate;


        // ----------------------------------------------------
        // CLASSIFICATION
        // Official threat, containment, and stability ratings.
        // ----------------------------------------------------

        ThreatLevel threatLevel = ThreatLevel::UNASSESSED;
        ContainmentDifficulty containmentDifficulty = ContainmentDifficulty::UNASSESSED;
        StabilityRating stability = StabilityRating::UNASSESSED;


        // ----------------------------------------------------
        // DESCRIPTION AND BEHAVIOR
        // Physical characteristics and anomalous activity.
        // ----------------------------------------------------

        std::string physicalDescription;
        std::string behavior;
        std::string anomalousProperties;
        std::string activationConditions;
        std::string rangeOfInfluence;


        // ----------------------------------------------------
        // CONTAINMENT INFORMATION
        // Procedures, requirements, and breach consequences.
        // ----------------------------------------------------

        std::string containmentLocation;
        std::string containmentProcedure;
        std::string containmentRequirements;
        std::vector<std::string> requiredEquipment;
        std::string environmentalRestrictions;
        std::string breachConsequences;


        // ----------------------------------------------------
        // PERSONNEL AND INTERACTION
        // Assigned personnel, access, and interaction protocols.
        // ----------------------------------------------------

        std::vector<std::string> assignedPersonnel;
        std::string accessRestrictions;
        std::string interactionProtocols;
        std::string personnelEffects;
        std::string researchRestrictions;


        // ----------------------------------------------------
        // RESEARCH AND INCIDENT HISTORY
        // Research findings, testing, and historical incidents.
        // ----------------------------------------------------

        std::vector<std::string> researchFindings;
        std::vector<std::string> testingHistory;
        std::vector<std::string> knownIncidents;
        std::string incidentSeverity;
        std::vector<std::string> previousContainmentBreaches;


        // ----------------------------------------------------
        // OPERATIONAL INFORMATION
        // Maintenance, monitoring, and facility requirements.
        // ----------------------------------------------------

        std::string maintenanceRequirements;
        std::string monitoringRequirements;
        std::string containmentStatus;
        std::string facilityImpact;
        std::string resourceCosts;


        // ----------------------------------------------------
        // UNKNOWN PROPERTIES AND RESEARCH QUESTIONS
        // Unconfirmed characteristics and unresolved findings.
        // ----------------------------------------------------

        std::vector<std::string> unconfirmedProperties;
        std::vector<std::string> suspectedAbilities;
        std::vector<std::string> unresolvedQuestions;


        // ----------------------------------------------------
        // ADMINISTRATIVE NOTES
        // Internal documentation and director observations.
        // ----------------------------------------------------

        std::vector<std::string> directorsNotes;
        std::string classificationNotes;
        std::vector<std::string> additionalInformation;


        // ----------------------------------------------------
        // RECORD ADMINISTRATION
        // Authorship, authorization, and record status.
        // ----------------------------------------------------

        std::string recordAuthor;
        std::string lastUpdated;
        std::string authorizationLevel;
        std::string recordStatus;

        // ----------------------------------------------------
        // RESEARCH DISCOVERY
        // Tracks information categories revealed through research.
        // ----------------------------------------------------

        std::vector<std::string> revealedFields;


        // ----------------------------------------------------
        // RECORD VERSIONING
        // Tracks revisions made to this individual dossier.
        // ----------------------------------------------------

        int revisionNumber = 1;
    };

} // namespace Archive
