
// ============================================================
// INCLUDES
// ============================================================

#include <iostream>
#include <algorithm>

#include "AnomalyDossierDisplay.h"
#include "SubjectIcon.h"


namespace Archive
{
    // ========================================================
    // CLASSIFICATION TEXT CONVERSION
    // ========================================================

    inline std::string getThreatLevelText(ThreatLevel level)
    {
        switch (level)
        {
        case ThreatLevel::UNASSESSED:    return "Unassessed";
        case ThreatLevel::LOW:           return "Low";
        case ThreatLevel::MODERATE:      return "Moderate";
        case ThreatLevel::HIGH:          return "High";
        case ThreatLevel::SEVERE:        return "Severe";
        case ThreatLevel::CATASTROPHIC:  return "Catastrophic";
        default:                         return "Unknown";
        }
    }


    inline std::string getContainmentDifficultyText(ContainmentDifficulty difficulty)
    {
        switch (difficulty)
        {
        case ContainmentDifficulty::UNASSESSED: return "Unassessed";
        case ContainmentDifficulty::LOW:        return "Low";
        case ContainmentDifficulty::MODERATE:   return "Moderate";
        case ContainmentDifficulty::HIGH:        return "High";
        case ContainmentDifficulty::CRITICAL:    return "Critical";
        case ContainmentDifficulty::EXTREME:     return "Extreme";
        default:                                 return "Unknown";
        }
    }


    inline std::string getStabilityText(StabilityRating stability)
    {
        switch (stability)
        {
        case StabilityRating::UNASSESSED:    return "Unassessed";
        case StabilityRating::STABLE:        return "Stable";
        case StabilityRating::MOSTLY_STABLE: return "Mostly Stable";
        case StabilityRating::VOLATILE:      return "Volatile";
        case StabilityRating::UNSTABLE:      return "Unstable";
        case StabilityRating::CRITICAL:      return "Critical";
        default:                             return "Unknown";
        }
    }


    // ========================================================
    // RESEARCH VISIBILITY HELPER
    // ========================================================

    // Check whether a dossier category has been revealed through research.
    bool isFieldRevealed(const AnomalyDossier& dossier, const std::string& field)
    {
        return std::find(
            dossier.revealedFields.begin(),
            dossier.revealedFields.end(),
            field
        ) != dossier.revealedFields.end();
    }


    // ========================================================
    // ANOMALY DOSSIER DISPLAY
    // ========================================================

    void displayDossier(const AnomalyDossier& dossier)
    {
        std::cout << "\n" << Helper::STEEL_BLUE;
        std::cout << "===================================================\n";
        std::cout << "                    ANOMALY DOSSIER\n";
        std::cout << "===================================================\n\n" << Helper::RESET;

        // Display anomaly artwork.
        Subject::displayIcon(dossier.id);

        // Display identification.
        std::cout << "\n=========================== " << Helper::STEEL_BLUE << "IDENTIFICATION" << Helper::RESET << " ========\n";

        std::cout << "Designation: " << dossier.designation << "\n";
        std::cout << "Anomaly ID:  " << dossier.id << "\n";

        // Display aliases.
        std::cout << "Aliases:     ";

        if (dossier.aliases.empty())
        {
            std::cout << "None recorded\n";
        }
        else
        {
            std::cout << "\n";

            for (const std::string& alias : dossier.aliases)
            {
                std::cout << "  - " << alias << "\n";
            }
        }

        // Display discovery information.
        
        std::cout << "\n==================== " << Helper::STEEL_BLUE << "DISCOVERY INFORMATION" << Helper::RESET << " ========\n";

        std::cout << "Discovery Location: "
            << (dossier.discoveryLocation.empty()
                ? "Unknown"
                : dossier.discoveryLocation) << "\n";

        std::cout << "Discovery Date:     "
            << (dossier.discoveryDate.empty()
                ? "Unknown"
                : dossier.discoveryDate) << "\n";

        // Display classification.
        
        std::cout << "\n=========================== " << Helper::STEEL_BLUE << "CLASSIFICATION" << Helper::RESET << " ========\n";

        std::cout << "Threat Level: "
            << getThreatLevelText(dossier.threatLevel) << "\n";

        std::cout << "Containment Difficulty: "
            << getContainmentDifficultyText(dossier.containmentDifficulty) << "\n";

        std::cout << "Stability Rating: "
            << getStabilityText(dossier.stability) << "\n";

        // Display description and behavior.
       
        std::cout << "\n================= " << Helper::STEEL_BLUE << "DESCRIPTION AND BEHAVIOR" << Helper::RESET << " ========\n";

        std::cout << "\nPhysical Description:\n";
        std::cout << (dossier.physicalDescription.empty()
            ? "No description recorded."
            : dossier.physicalDescription) << "\n";

        std::cout << "\nBehavior:\n";
        std::cout << (dossier.behavior.empty()
            ? "No behavior recorded."
            : dossier.behavior) << "\n";

        std::cout << "\nAnomalous Properties:\n";
        std::cout << (dossier.anomalousProperties.empty()
            ? "No properties recorded."
            : dossier.anomalousProperties) << "\n";

        std::cout << "\nActivation Conditions:\n";
        std::cout << (dossier.activationConditions.empty()
            ? "Unknown."
            : dossier.activationConditions) << "\n";

        std::cout << "\nRange of Influence:\n";
        std::cout << (dossier.rangeOfInfluence.empty()
            ? "Unknown."
            : dossier.rangeOfInfluence) << "\n";

        // Display containment information.
       
        std::cout << "\n================== " << Helper::STEEL_BLUE << "CONTAINMENT INFORMATION" << Helper::RESET << " ========\n";

        std::cout << "\nContainment Location:\n";
        std::cout << (dossier.containmentLocation.empty()
            ? "Unknown."
            : dossier.containmentLocation) << "\n";

        std::cout << "\nContainment Procedure:\n";
        std::cout << (dossier.containmentProcedure.empty()
            ? "No procedure recorded."
            : dossier.containmentProcedure) << "\n";

        std::cout << "\nContainment Requirements:\n";
        std::cout << (dossier.containmentRequirements.empty()
            ? "No requirements recorded."
            : dossier.containmentRequirements) << "\n";

        // Required equipment.
        std::cout << "\nRequired Equipment:\n";

        if (dossier.requiredEquipment.empty())
        {
            std::cout << "  None recorded.\n";
        }
        else
        {
            for (const std::string& equipment : dossier.requiredEquipment)
            {
                std::cout << "  - " << equipment << "\n";
            }
        }

        std::cout << "\nEnvironmental Restrictions:\n";
        std::cout << (dossier.environmentalRestrictions.empty()
            ? "None recorded."
            : dossier.environmentalRestrictions) << "\n";

        std::cout << "\nBreach Consequences:\n";
        std::cout << (dossier.breachConsequences.empty()
            ? "Unknown."
            : dossier.breachConsequences) << "\n";

        // Display personnel and interaction information.
       
        std::cout << "\n================ " << Helper::STEEL_BLUE << "PERSONNEL AND INTERACTION" << Helper::RESET << " ========\n";

        // Assigned personnel.
        std::cout << "\nAssigned Personnel:\n";

        if (dossier.assignedPersonnel.empty())
        {
            std::cout << "  None assigned.\n";
        }
        else
        {
            for (const std::string& personnel : dossier.assignedPersonnel)
            {
                std::cout << "  - " << personnel << "\n";
            }
        }

        std::cout << "\nAccess Restrictions:\n";
        std::cout << (dossier.accessRestrictions.empty()
            ? "None recorded."
            : dossier.accessRestrictions) << "\n";

        std::cout << "\nInteraction Protocols:\n";
        std::cout << (dossier.interactionProtocols.empty()
            ? "None recorded."
            : dossier.interactionProtocols) << "\n";

        std::cout << "\nPersonnel Effects:\n";
        std::cout << (dossier.personnelEffects.empty()
            ? "None recorded."
            : dossier.personnelEffects) << "\n";

        std::cout << "\nResearch Restrictions:\n";
        std::cout << (dossier.researchRestrictions.empty()
            ? "None recorded."
            : dossier.researchRestrictions) << "\n";

        // Display research and incident history.
  
        std::cout << "\n========== " << Helper::STEEL_BLUE << "RESEARCH AND INCIDENT HISTORY" << Helper::RESET << " ==========\n";

        // Research findings.
        std::cout << "\nResearch Findings:\n";

        if (dossier.researchFindings.empty())
        {
            std::cout << "  No findings recorded.\n";
        }
        else
        {
            for (const std::string& finding : dossier.researchFindings)
            {
                std::cout << "  - " << finding << "\n";
            }
        }

        // Testing history.
        std::cout << "\nTesting History:\n";

        if (dossier.testingHistory.empty())
        {
            std::cout << "  No testing history recorded.\n";
        }
        else
        {
            for (const std::string& test : dossier.testingHistory)
            {
                std::cout << "  - " << test << "\n";
            }
        }

        // Known incidents.
        std::cout << "\nKnown Incidents:\n";

        if (dossier.knownIncidents.empty())
        {
            std::cout << "  No incidents recorded.\n";
        }
        else
        {
            for (const std::string& incident : dossier.knownIncidents)
            {
                std::cout << "  - " << incident << "\n";
            }
        }

        std::cout << "\nIncident Severity:\n";
        std::cout << (dossier.incidentSeverity.empty()
            ? "Unassessed."
            : dossier.incidentSeverity) << "\n";

        // Previous containment breaches.
        std::cout << "\nPrevious Containment Breaches:\n";

        if (dossier.previousContainmentBreaches.empty())
        {
            std::cout << "  None recorded.\n";
        }
        else
        {
            for (const std::string& breach : dossier.previousContainmentBreaches)
            {
                std::cout << "  - " << breach << "\n";
            }
        }

        // Display operational information.
        std::cout << "\n================== " << Helper::STEEL_BLUE << "OPERATIONAL INFORMATION" << Helper::RESET << " ========\n";

        std::cout << "\nMaintenance Requirements:\n";
        std::cout << (dossier.maintenanceRequirements.empty()
            ? "None recorded."
            : dossier.maintenanceRequirements) << "\n";

        std::cout << "\nMonitoring Requirements:\n";
        std::cout << (dossier.monitoringRequirements.empty()
            ? "None recorded."
            : dossier.monitoringRequirements) << "\n";

        std::cout << "\nContainment Status:\n";
        std::cout << (dossier.containmentStatus.empty()
            ? "Unknown."
            : dossier.containmentStatus) << "\n";

        std::cout << "\nFacility Impact:\n";
        std::cout << (dossier.facilityImpact.empty()
            ? "None recorded."
            : dossier.facilityImpact) << "\n";

        std::cout << "\nResource Costs:\n";
        std::cout << (dossier.resourceCosts.empty()
            ? "Not assessed."
            : dossier.resourceCosts) << "\n";

        // Display unknown properties and research questions.
        std::cout << "\n== " << Helper::STEEL_BLUE << "UNCONFIRMED PROPERTIES AND RESEARCH QUESTIONS" << Helper::RESET << " ==\n";

        // Unconfirmed properties.
        std::cout << "\nUnconfirmed Properties:\n";

        if (dossier.unconfirmedProperties.empty())
        {
            std::cout << "  None recorded.\n";
        }
        else
        {
            for (const std::string& property : dossier.unconfirmedProperties)
            {
                std::cout << "  - " << property << "\n";
            }
        }

        // Suspected abilities.
        std::cout << "\nSuspected Abilities:\n";

        if (dossier.suspectedAbilities.empty())
        {
            std::cout << "  None recorded.\n";
        }
        else
        {
            for (const std::string& ability : dossier.suspectedAbilities)
            {
                std::cout << "  - " << ability << "\n";
            }
        }

        // Unresolved research questions.
        std::cout << "\nUnresolved Research Questions:\n";

        if (dossier.unresolvedQuestions.empty())
        {
            std::cout << "  None recorded.\n";
        }
        else
        {
            for (const std::string& question : dossier.unresolvedQuestions)
            {
                std::cout << "  - " << question << "\n";
            }
        }

        // Display administrative notes.
        
        std::cout << "\n===================== " << Helper::STEEL_BLUE << "ADMINISTRATIVE NOTES" << Helper::RESET << " ========\n";

        // Director's notes.
        std::cout << "\nDirector's Notes:\n";

        if (dossier.directorsNotes.empty())
        {
            std::cout << "  No notes recorded.\n";
        }
        else
        {
            for (const std::string& note : dossier.directorsNotes)
            {
                std::cout << "  - " << note << "\n";
            }
        }

        std::cout << "\nClassification Notes:\n";
        std::cout << (dossier.classificationNotes.empty()
            ? "None recorded."
            : dossier.classificationNotes) << "\n";

        // Additional information.
        std::cout << "\nAdditional Information:\n";

        if (dossier.additionalInformation.empty())
        {
            std::cout << "  None recorded.\n";
        }
        else
        {
            for (const std::string& information : dossier.additionalInformation)
            {
                std::cout << "  - " << information << "\n";
            }
        }

        // Display record administration.
        
        std::cout << "\n==================== " << Helper::STEEL_BLUE << "RECORD ADMINISTRATION" << Helper::RESET << " ========\n";

        std::cout << "\nRecord Author: "
            << (dossier.recordAuthor.empty()
                ? "Unknown"
                : dossier.recordAuthor) << "\n";

        std::cout << "Last Updated: "
            << (dossier.lastUpdated.empty()
                ? "Unknown"
                : dossier.lastUpdated) << "\n";

        std::cout << "Authorization Level: "
            << (dossier.authorizationLevel.empty()
                ? "Unassigned"
                : dossier.authorizationLevel) << "\n";

        std::cout << "Record Status: "
            << (dossier.recordStatus.empty()
                ? "Unassigned"
                : dossier.recordStatus) << "\n";

        // Record versioning.
        
        std::cout << "\n======================== " << Helper::STEEL_BLUE << "RECORD VERSIONING" << Helper::RESET << " ========\n";

        std::cout << "Revision Number: " << dossier.revisionNumber << "\n";

        // Display anomaly artwork.
        Subject::displayIcon(dossier.id);

        // Dossier footer.
       
        std::cout << Helper::STEEL_BLUE << "\n=====================================================\n";
        std::cout << "                 END OF ANOMALY DOSSIER\n";
        std::cout << "=====================================================\n\n" << Helper::RESET;
    }


    // ========================================================
    // RESEARCH-AWARE DOSSIER DISPLAY
    // ========================================================

    void displayResearchDossier(const AnomalyDossier& dossier)
    {
        std::cout << "\n" << Helper::ICE_BLUE;
        
        std::cout << "=====================================================\n";
        std::cout << "                 ANOMALY DOSSIER\n";
        std::cout << "=====================================================\n\n" << Helper::RESET;

        // Display anomaly artwork.
        Subject::displayIcon(dossier.id);

        // Display identification.
        if (isFieldRevealed(dossier, DossierFields::Identification))
        {
           
            std::cout << "\n=========================== IDENTIFICATION ========\n";

            std::cout << "Designation: " << dossier.designation << "\n";
            std::cout << "Anomaly ID:  " << dossier.id << "\n";

            // Display aliases.
            std::cout << "Aliases:     ";

            if (dossier.aliases.empty())
            {
                std::cout << "None recorded\n";
            }
            else
            {
                std::cout << "\n";

                for (const std::string& alias : dossier.aliases)
                {
                    std::cout << "  - " << alias << "\n";
                }
            }
        }

        // Display discovery information.
        if (isFieldRevealed(dossier, DossierFields::Discovery))
        {
            
            std::cout << "\n==================== DISCOVERY INFORMATION ========\n";

            std::cout << "Discovery Location: "
                << (dossier.discoveryLocation.empty()
                    ? "Unknown"
                    : dossier.discoveryLocation) << "\n";

            std::cout << "Discovery Date:     "
                << (dossier.discoveryDate.empty()
                    ? "Unknown"
                    : dossier.discoveryDate) << "\n";
        }

        // Display classification.
        if (isFieldRevealed(dossier, DossierFields::Classification))
        {
            
            std::cout << "\n=========================== CLASSIFICATION ========\n";

            std::cout << "Threat Level: "
                << getThreatLevelText(dossier.threatLevel) << "\n";

            std::cout << "Containment Difficulty: "
                << getContainmentDifficultyText(dossier.containmentDifficulty) << "\n";

            std::cout << "Stability Rating: "
                << getStabilityText(dossier.stability) << "\n";
        }

        // Display description and behavior.
        if (isFieldRevealed(dossier, DossierFields::Description))
        {
            std::cout << "\n================= DESCRIPTION AND BEHAVIOR ========\n";

            std::cout << "\nPhysical Description:\n";
            std::cout << (dossier.physicalDescription.empty()
                ? "No description recorded."
                : dossier.physicalDescription) << "\n";

            std::cout << "\nBehavior:\n";
            std::cout << (dossier.behavior.empty()
                ? "No behavior recorded."
                : dossier.behavior) << "\n";

            std::cout << "\nAnomalous Properties:\n";
            std::cout << (dossier.anomalousProperties.empty()
                ? "No properties recorded."
                : dossier.anomalousProperties) << "\n";

            std::cout << "\nActivation Conditions:\n";
            std::cout << (dossier.activationConditions.empty()
                ? "Unknown."
                : dossier.activationConditions) << "\n";

            std::cout << "\nRange of Influence:\n";
            std::cout << (dossier.rangeOfInfluence.empty()
                ? "Unknown."
                : dossier.rangeOfInfluence) << "\n";
        }

        // Display containment information.
        if (isFieldRevealed(dossier, DossierFields::Containment))
        {
            
            std::cout << "\n================== CONTAINMENT INFORMATION ========\n";

            std::cout << "\nContainment Location:\n";
            std::cout << (dossier.containmentLocation.empty()
                ? "Unknown."
                : dossier.containmentLocation) << "\n";

            std::cout << "\nContainment Procedure:\n";
            std::cout << (dossier.containmentProcedure.empty()
                ? "No procedure recorded."
                : dossier.containmentProcedure) << "\n";

            std::cout << "\nContainment Requirements:\n";
            std::cout << (dossier.containmentRequirements.empty()
                ? "No requirements recorded."
                : dossier.containmentRequirements) << "\n";

            // Required equipment.
            std::cout << "\nRequired Equipment:\n";

            if (dossier.requiredEquipment.empty())
            {
                std::cout << "  None recorded.\n";
            }
            else
            {
                for (const std::string& equipment : dossier.requiredEquipment)
                {
                    std::cout << "  - " << equipment << "\n";
                }
            }

            std::cout << "\nEnvironmental Restrictions:\n";
            std::cout << (dossier.environmentalRestrictions.empty()
                ? "None recorded."
                : dossier.environmentalRestrictions) << "\n";

            std::cout << "\nBreach Consequences:\n";
            std::cout << (dossier.breachConsequences.empty()
                ? "Unknown."
                : dossier.breachConsequences) << "\n";
        }

        // Display personnel and interaction information.
        if (isFieldRevealed(dossier, DossierFields::Personnel))
        {
            
            std::cout << "\n================ PERSONNEL AND INTERACTION ========\n";

            // Assigned personnel.
            std::cout << "\nAssigned Personnel:\n";

            if (dossier.assignedPersonnel.empty())
            {
                std::cout << "  None assigned.\n";
            }
            else
            {
                for (const std::string& personnel : dossier.assignedPersonnel)
                {
                    std::cout << "  - " << personnel << "\n";
                }
            }

            std::cout << "\nAccess Restrictions:\n";
            std::cout << (dossier.accessRestrictions.empty()
                ? "None recorded."
                : dossier.accessRestrictions) << "\n";

            std::cout << "\nInteraction Protocols:\n";
            std::cout << (dossier.interactionProtocols.empty()
                ? "None recorded."
                : dossier.interactionProtocols) << "\n";

            std::cout << "\nPersonnel Effects:\n";
            std::cout << (dossier.personnelEffects.empty()
                ? "None recorded."
                : dossier.personnelEffects) << "\n";

            std::cout << "\nResearch Restrictions:\n";
            std::cout << (dossier.researchRestrictions.empty()
                ? "None recorded."
                : dossier.researchRestrictions) << "\n";
        }

        // Display research and incident history.
        if (isFieldRevealed(dossier, DossierFields::ResearchHistory))
        {
           
            std::cout << "\n============ RESEARCH AND INCIDENT HISTORY ========\n";

            // Research findings.
            std::cout << "\nResearch Findings:\n";

            if (dossier.researchFindings.empty())
            {
                std::cout << "  No findings recorded.\n";
            }
            else
            {
                for (const std::string& finding : dossier.researchFindings)
                {
                    std::cout << "  - " << finding << "\n";
                }
            }

            // Testing history.
            std::cout << "\nTesting History:\n";

            if (dossier.testingHistory.empty())
            {
                std::cout << "  No testing history recorded.\n";
            }
            else
            {
                for (const std::string& test : dossier.testingHistory)
                {
                    std::cout << "  - " << test << "\n";
                }
            }

            // Known incidents.
            std::cout << "\nKnown Incidents:\n";

            if (dossier.knownIncidents.empty())
            {
                std::cout << "  No incidents recorded.\n";
            }
            else
            {
                for (const std::string& incident : dossier.knownIncidents)
                {
                    std::cout << "  - " << incident << "\n";
                }
            }

            std::cout << "\nIncident Severity:\n";
            std::cout << (dossier.incidentSeverity.empty()
                ? "Unassessed."
                : dossier.incidentSeverity) << "\n";

            // Previous containment breaches.
            std::cout << "\nPrevious Containment Breaches:\n";

            if (dossier.previousContainmentBreaches.empty())
            {
                std::cout << "  None recorded.\n";
            }
            else
            {
                for (const std::string& breach : dossier.previousContainmentBreaches)
                {
                    std::cout << "  - " << breach << "\n";
                }
            }
        }

        // Display operational information.
        if (isFieldRevealed(dossier, DossierFields::Operations))
        {
            std::cout << "\n================== OPERATIONAL INFORMATION ========\n";

            std::cout << "\nMaintenance Requirements:\n";
            std::cout << (dossier.maintenanceRequirements.empty()
                ? "None recorded."
                : dossier.maintenanceRequirements) << "\n";

            std::cout << "\nMonitoring Requirements:\n";
            std::cout << (dossier.monitoringRequirements.empty()
                ? "None recorded."
                : dossier.monitoringRequirements) << "\n";

            std::cout << "\nContainment Status:\n";
            std::cout << (dossier.containmentStatus.empty()
                ? "Unknown."
                : dossier.containmentStatus) << "\n";

            std::cout << "\nFacility Impact:\n";
            std::cout << (dossier.facilityImpact.empty()
                ? "None recorded."
                : dossier.facilityImpact) << "\n";

            std::cout << "\nResource Costs:\n";
            std::cout << (dossier.resourceCosts.empty()
                ? "Not assessed."
                : dossier.resourceCosts) << "\n";
        }

        // Display unknown properties and research questions.
        if (isFieldRevealed(dossier, DossierFields::UnknownProperties))
        {
            std::cout << "\n== UNCONFIRMED PROPERTIES AND RESEARCH QUESTIONS ==\n";

            // Unconfirmed properties.
            std::cout << "\nUnconfirmed Properties:\n";

            if (dossier.unconfirmedProperties.empty())
            {
                std::cout << "  None recorded.\n";
            }
            else
            {
                for (const std::string& property : dossier.unconfirmedProperties)
                {
                    std::cout << "  - " << property << "\n";
                }
            }

            // Suspected abilities.
            std::cout << "\nSuspected Abilities:\n";

            if (dossier.suspectedAbilities.empty())
            {
                std::cout << "  None recorded.\n";
            }
            else
            {
                for (const std::string& ability : dossier.suspectedAbilities)
                {
                    std::cout << "  - " << ability << "\n";
                }
            }

            // Unresolved research questions.
            std::cout << "\nUnresolved Research Questions:\n";

            if (dossier.unresolvedQuestions.empty())
            {
                std::cout << "  None recorded.\n";
            }
            else
            {
                for (const std::string& question : dossier.unresolvedQuestions)
                {
                    std::cout << "  - " << question << "\n";
                }
            }
        }

        // Display administrative notes.
        if (isFieldRevealed(dossier, DossierFields::Administration))
        {
            std::cout << "\n===================== ADMINISTRATIVE NOTES ========\n";

            // Director's notes.
            std::cout << "\nDirector's Notes:\n";

            if (dossier.directorsNotes.empty())
            {
                std::cout << "  No notes recorded.\n";
            }
            else
            {
                for (const std::string& note : dossier.directorsNotes)
                {
                    std::cout << "  - " << note << "\n";
                }
            }

            std::cout << "\nClassification Notes:\n";
            std::cout << (dossier.classificationNotes.empty()
                ? "None recorded."
                : dossier.classificationNotes) << "\n";

            // Additional information.
            std::cout << "\nAdditional Information:\n";

            if (dossier.additionalInformation.empty())
            {
                std::cout << "  None recorded.\n";
            }
            else
            {
                for (const std::string& information : dossier.additionalInformation)
                {
                    std::cout << "  - " << information << "\n";
                }
            }
        }

        // Display record administration.
        if (isFieldRevealed(dossier, DossierFields::RecordAdministration))
        {
            std::cout << "\n==================== RECORD ADMINISTRATION ========\n";

            std::cout << "\nRecord Author: "
                << (dossier.recordAuthor.empty()
                    ? "Unknown"
                    : dossier.recordAuthor) << "\n";

            std::cout << "Last Updated: "
                << (dossier.lastUpdated.empty()
                    ? "Unknown"
                    : dossier.lastUpdated) << "\n";

            std::cout << "Authorization Level: "
                << (dossier.authorizationLevel.empty()
                    ? "Unassigned"
                    : dossier.authorizationLevel) << "\n";

            std::cout << "Record Status: "
                << (dossier.recordStatus.empty()
                    ? "Unassigned"
                    : dossier.recordStatus) << "\n";

            // Record versioning.
            
            std::cout << "\n======================== RECORD VERSIONING ========\n";

            std::cout << "Revision Number: " << dossier.revisionNumber << "\n";
        }

        // Dossier footer.
        
        std::cout << "\n===================================================\n";
        std::cout << "              END OF ANOMALY DOSSIER\n";
        std::cout << "=====================================================\n\n";
    }

} // namespace Archive
