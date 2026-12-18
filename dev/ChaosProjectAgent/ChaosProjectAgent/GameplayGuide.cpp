// ============================================================
// GameplayGuide.cpp
// Purpose: Implements the C.H.A.O.S. Operations Guide,
//          instructional content, page rendering, and
//          interactive navigation.
// ============================================================

// ======================== Includes ==========================

#include "GameplayGuide.h"
#include "Helper.h"
#include "Sound.h"

#include <iostream>
#include <string>

// ==================== Page Rendering ========================

// Render the selected gameplay guide page.
void GameplayGuide::displayPage(
    int page,
    bool invalidSelection
) const
{
    // Clear the previous right-hand panel content.
    Helper::ClearRightPanel();

    // Initialize the page rendering position.
    short displayRow = PANEL_TOP;

    // Display the shared operations guide heading.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << "==================================="
        << Helper::STEEL_BLUE
        << " C.H.A.O.S. OPERATIONS GUIDE "
        << Helper::RESET
        << "====";

    // Display the organizational designation.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout
        << "Containment, Hazard Assessment, Observation and Security";

    // Display the organizational motto.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "Order through understanding."
        << Helper::RESET;

    // Display the heading separator.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout
        << "====================================================================";

    // Leave a blank row beneath the shared heading.
    displayRow++;

    // Render the selected instructional page.
    switch (page)
    {
    case 0:
        displayIntroduction(displayRow);
        break;

    case 1:
        displayFoundationDoctrines(displayRow);
        break;

    case 2:
        displayInstitutionalAuthority(displayRow);
        break;

    case 3:
        displayAnomalyContainment(displayRow);
        break;

    case 4:
        displayFacilityResources(displayRow);
        break;

    case 5:
        displayPersonnelManagement(displayRow);
        break;

    case 6:
        displayFacilityDevelopment(displayRow);
        break;

    case 7:
        displayAnomalyResearch(displayRow);
        break;

    case 8:
        displayFieldOperations(displayRow);
        break;

    case 9:
        displayDailyOperations(displayRow);
        break;

    case 10:
        displayArchivalContinuity(displayRow);
        break;

    case 11:
        displayDirectorProcedures(displayRow);
        break;

    default:
        break;
    }

    // Display navigation beneath the instructional content.
    displayNavigation(page, displayRow, invalidSelection);
}

// ==================== Page Content ==========================

// Introduce the player to C.H.A.O.S. and facility operations.
void GameplayGuide::displayIntroduction(
    short& displayRow
) const
{
    // Display the introductory page heading.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "SECTION 01 // DIRECTOR ORIENTATION"
        << Helper::RESET;

    displayRow++;

    // Welcome the newly appointed Director.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << "Welcome, Director.";

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Your authorization has been accepted.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "You have been appointed Director of an operational";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "C.H.A.O.S. anomaly containment facility.";

    displayRow++;

    // Explain the organization's official mission.
    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Our mission is to identify, contain, observe, and study";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "phenomena that defy conventional scientific understanding.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Through disciplined research and responsible containment,";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "we seek to preserve the stability of the known world.";

    displayRow++;

    // Explain the Director's operational responsibilities.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "YOUR RESPONSIBILITIES"
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Maintain anomaly containment and stability.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Manage facility resources and personnel.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Develop facility infrastructure.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Advance scientific understanding through research.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Coordinate authorized Field Operations.";

    displayRow++;

    // Establish the importance of responsible decision-making.
    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Resources are limited. Every decision has consequences.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "The continued operation of this facility is your responsibility.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Enter menu numbers or IDs followed by ENTER.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Press SPACE at an empty submenu prompt to return.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Use P and N followed by ENTER to navigate paginated lists.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Unavailable page controls are dimmed.";

    displayRow++;

    // Display the closing orientation message.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "The unknown is our jurisdiction."
        << Helper::RESET;
}

// Establish the four foundational doctrines of C.H.A.O.S.
void GameplayGuide::displayFoundationDoctrines(
    short& displayRow
) const
{
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "SECTION 02 // FOUNDATION OPERATIONAL DOCTRINES"
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "The Foundation operates under four immutable doctrines.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "These principles govern every authorized operation.";

    displayRow++;

    // Doctrine I: Observation.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "DOCTRINE I // OBSERVE"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::WHITE
        << "Nothing escapes observation."
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Document the unexpected. Recognize deviations.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Never mistake the absence of evidence";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "for the absence of an anomaly.";

    displayRow++;

    // Doctrine II: Understanding.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "DOCTRINE II // UNDERSTAND"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::WHITE
        << "Knowledge is acquired. Certainty is earned."
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Question assumptions. Verify findings.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Understanding is a responsibility, not a privilege.";

    displayRow++;

    // Doctrine III: Containment.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "DOCTRINE III // CONTAIN"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::WHITE
        << "Containment precedes comprehension."
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Maintain operational stability.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Scientific advancement must never compromise containment.";

    displayRow++;

    // Doctrine IV: Continuity.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "DOCTRINE IV // ENDURE"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::WHITE
        << "Progress is temporary. Continuity is mandatory."
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Preserve operational knowledge. Prepare for uncertainty.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Ensure the continuation of the Foundation's mission.";

    displayRow++;

    // Reinforce the Foundation's central directive.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::SCARLET
        << Helper::BOLD
        << "THE FACILITY MUST PERSIST."
        << Helper::RESET;
}

// Establish the authority and responsibilities of a Facility Director.
void GameplayGuide::displayInstitutionalAuthority(
    short& displayRow
) const
{
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "SECTION 03 // INSTITUTIONAL AUTHORITY AND RESPONSIBILITY"
        << Helper::RESET;

    displayRow++;

    // Establish the limitations of directorial authority.
    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Your appointment confers authority.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "It does not confer certainty.";

    displayRow++;

    // Explain directorial accountability.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "DIRECTORIAL ACCOUNTABILITY"
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Every authorized operation becomes part of facility history.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Your decisions determine its stability, development,";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "and continued existence.";

    displayRow++;

    // Establish institutional responsibilities.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "INSTITUTIONAL RESPONSIBILITY"
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Personnel must be protected.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Resources must be preserved.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Anomalies must be contained.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Knowledge must be verified.";

    displayRow++;

    // Introduce Foundation information governance.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "INFORMATION GOVERNANCE"
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::AMBER
        << "Not all knowledge is authorized."
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Information may be incomplete, contradictory, or unreliable.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "An official designation does not guarantee understanding.";

    displayRow++;

    // Reinforce responsible decision-making.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::YELLOW
        << "DIRECTOR ADVISORY"
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "The Foundation does not require certainty.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "It requires responsible decisions in its absence.";

    displayRow++;

    // Display the closing institutional doctrine.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << Helper::ITALIC
        << "Individuals serve. The institution endures."
        << Helper::RESET;
}

// Explain anomalies and their containment requirements.
void GameplayGuide::displayAnomalyContainment(
    short& displayRow
) const
{
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "SECTION 04 // ANOMALIES AND CONTAINMENT"
        << Helper::RESET;

    displayRow++;

    // Define anomalous phenomena.
    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Anomalies are entities, objects, locations, or phenomena";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "that defy conventional scientific understanding.";

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Each registered anomaly is assigned a unique AX designation";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "and is subject to ongoing observation and containment.";

    displayRow++;

    // Explain anomaly stability.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "ANOMALY STABILITY CLASSIFICATIONS"
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::EMERALD
        << "STABLE       70 - 100%"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::AMBER
        << "UNSTABLE     31 - 69%"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::SCARLET
        << "CRITICAL      0 - 30%"
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Anomaly stability naturally deteriorates over time.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Base daily stability loss: Stable 1, Unstable 3, Critical 5.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Unlocked containment technology can reduce this loss.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Neglected anomalies may compromise facility operations.";

    displayRow++;

    // Explain available containment methods.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "CONTAINMENT PROCEDURES"
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Select [2] Anomaly Management to review registered anomalies.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Perform maintenance to restore anomaly stability.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "   Each maintenance action restores up to 25 stability points.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "   Maintenance costs 50 credits and 10 power per action.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "   Enter an anomaly number repeatedly to perform maintenance.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "   Resources and stability refresh after each action.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Select [3] View Anomaly Art to inspect collected anomalies.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Recruit Containment Specialists to support daily operations.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Develop containment infrastructure.";

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "Containment is a continuous responsibility."
        << Helper::RESET;
}

// Explain facility resources and government funding.
void GameplayGuide::displayFacilityResources(
    short& displayRow
) const
{
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "SECTION 05 // FACILITY RESOURCES AND FUNDING"
        << Helper::RESET;

    displayRow++;

    // Explain credits.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "CREDITS"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Credits finance personnel recruitment, anomaly maintenance,";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "facility upgrades, and department construction.";

    displayRow++;

    // Explain government funding.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "GOVERNMENT FUNDING"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Government funding is allocated at the beginning of each day.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Funding is determined by the number and stability of";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "registered anomalies under your supervision.";

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Higher anomaly stability results in greater daily funding.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Poor containment reduces the resources available to your facility.";

    displayRow++;

    // Explain power.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "POWER"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Power supports daily operations and anomaly maintenance.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Recruit Technicians and improve power infrastructure";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "to maintain a sustainable power supply.";

    displayRow++;

    // Explain facility stability.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "FACILITY STABILITY"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Facility stability represents overall operational integrity.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Security Officers help maintain facility stability.";

    displayRow++;

    // Explain research points.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "RESEARCH POINTS"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Research points fund technology development.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Unlocked technologies can provide recurring operational benefits.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Recruit Researchers and conduct Field Operations";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "to accumulate research points.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Successful missions grant full rewards; partial success grants half.";

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "Operational sustainability begins with responsible containment."
        << Helper::RESET;
}

// Explain personnel recruitment, specialization, and assignments.
void GameplayGuide::displayPersonnelManagement(
    short& displayRow
) const
{
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "SECTION 06 // PERSONNEL MANAGEMENT"
        << Helper::RESET;

    displayRow++;

    // Introduce personnel management.
    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Personnel are the operational foundation of your facility.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Select [4] Personnel Management to view, recruit, or dismiss staff.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Each specialization fulfills a distinct operational role.";

    displayRow++;

    // Explain personnel specializations.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "AUTHORIZED PERSONNEL SPECIALIZATIONS"
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "RESEARCHER";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Generates research points for scientific advancement.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "TECHNICIAN";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Supports facility power generation.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "CONTAINMENT SPECIALIST";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Maintains and restores anomaly stability.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "SECURITY OFFICER";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Supports overall facility stability.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "MEDICAL OFFICER";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Supports the recovery and condition of personnel.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "MISSION SPECIALIST";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Improves the effectiveness of Field Operations.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "ENGINEER";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Contributes development points to assigned technology projects.";

    displayRow++;

    // Explain personnel attributes.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "PERSONNEL ATTRIBUTES AND ASSIGNMENTS"
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Skill level influences the effectiveness of personnel.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Skill is generated during recruitment.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Staff condition represents their operational well-being.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Assigned personnel are unavailable for other duties.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Select available staff by ID when authorizing assignments.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Review personnel availability before authorizing projects.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Assigned personnel cannot be dismissed.";

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "An effective facility requires an effective workforce."
        << Helper::RESET;
}

// Explain facility upgrades and department construction.
void GameplayGuide::displayFacilityDevelopment(
    short& displayRow
) const
{
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "SECTION 07 // FACILITY DEVELOPMENT"
        << Helper::RESET;

    displayRow++;

    // Introduce facility development.
    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Your facility is designed for progressive expansion.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Infrastructure development improves operational capabilities";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "and provides access to additional systems.";

    displayRow++;

    // Explain facility upgrades.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "FACILITY UPGRADES"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Facility upgrades improve existing infrastructure.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Multiple upgrade levels allow continued development.";

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Power Infrastructure \t - Facility Expansion";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Containment Systems  \t - Research Laboratories";

    displayRow++;

    // Explain department construction.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "DEPARTMENT CONSTRUCTION"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Departments establish specialized operational capabilities.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Certain departments require prerequisite infrastructure.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Review construction requirements before authorizing development.";

    displayRow++;

    // Explain department status colors.
    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << Helper::EMERALD << "COMPLETED" << Helper::RESET
        << " - Construction finished.";
    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << Helper::ICE_BLUE << "AVAILABLE" << Helper::RESET
        << " - Prerequisites satisfied.";
    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << Helper::SCARLET << "LOCKED" << Helper::RESET
        << " - Outstanding prerequisites shown in amber.";
    displayRow++;

    // Explain the Operations Center prerequisite.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::YELLOW
        << "OPERATIONAL ADVISORY"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Completion of the Operations Center is required";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "before Field Operations can be authorized.";

    displayRow++;

    // Explain project requirements and progression.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "PROJECT AUTHORIZATION"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Development projects require:";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Sufficient credits. \t - Available personnel.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Time to complete construction.";

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Active projects progress as facility days advance.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Select available personnel and confirm the assignment.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Assigned personnel are released upon project completion.";

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "Progress requires preparation, investment, and patience."
        << Helper::RESET;
}

// Explain research resources and technology development.
void GameplayGuide::displayAnomalyResearch(
    short& displayRow
) const
{
    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << Helper::STEEL_BLUE
        << "SECTION 08 // RESEARCH AND TECHNOLOGY DEVELOPMENT"
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Containment alone does not constitute understanding.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Research transforms knowledge into operational capability.";

    displayRow++;

    // Explain research resources.
    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << Helper::STEEL_BLUE
        << "RESEARCH RESOURCES"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Researchers and eligible mission rewards generate research points.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Research points (RP) are spent when development begins.";

    displayRow++;

    // Explain technology development prerequisites.
    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << Helper::YELLOW
        << "OPERATIONAL ACCESS REQUIREMENT"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Complete the Engineering Workshop to authorize development.";

    displayRow++;

    // Explain technology authorization.
    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << Helper::STEEL_BLUE
        << "TECHNOLOGY AUTHORIZATION"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Select [8] Technology Management.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Review the technology's RP cost and development requirement.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Assign available Engineers and confirm development.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Multiple technologies may be developed concurrently.";

    displayRow++;

    // Explain development progression and Engineer bonuses.
    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << Helper::STEEL_BLUE
        << "DEVELOPMENT PROGRESSION"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Engineers contribute their skill level in DP each day.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Advanced Development grants +3 DP per assigned Engineer.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Development points (DP) accumulate until completion.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Active projects display progress and estimated days remaining.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Assigned Engineers are released upon completion.";

    displayRow++;

    // Explain cumulative passive technology benefits.
    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << Helper::STEEL_BLUE
        << "OPERATIONAL BENEFITS"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Unlocked technologies provide cumulative passive benefits.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Benefits begin on the following operational day.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Effects support power, stability, containment, research, or funding.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Review unlocked technologies to inspect cumulative benefits.";

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << Helper::STEEL_BLUE
        << "Understanding becomes capability."
        << Helper::RESET;
}

// Explain Field Operations and mission management.
void GameplayGuide::displayFieldOperations(
    short& displayRow
) const
{
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "SECTION 09 // FIELD OPERATIONS"
        << Helper::RESET;

    displayRow++;

    // Introduce Field Operations.
    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Field Operations extend the responsibilities of C.H.A.O.S. beyond";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "facility boundaries. These assignments support investigations, ";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "information recovery, and scientific exploration.";

    displayRow++;

    // Explain the access requirement.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::YELLOW
        << "OPERATIONAL ACCESS REQUIREMENT"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Complete the Operations Center to unlock Standard Operations.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Complete the Intelligence Division to unlock Intelligence Operations.";

    displayRow++;

    // Explain mission selection.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "MISSION BOARD"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Select [9] Field Operations and open the Mission Board.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Select Standard or Intelligence Operations to review assignments.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Mission objectives and location.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Required personnel and operational duration.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Mission difficulty and potential rewards.";

    displayRow++;

    // Explain personnel deployment.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "PERSONNEL DEPLOYMENT"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Select a mission and assign the exact number of available personnel.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Review the selected team and confirm deployment.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Mission Specialist proficiency is determined by their skill level.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Personnel remain assigned until completion or assignment cancellation.";

    displayRow++;

    // Explain mission progression and outcomes.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "MISSION PROGRESSION AND OUTCOMES"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Active missions progress as facility days advance.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Completed missions release their assigned personnel.";

    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::EMERALD
        << "SUCCESS            Full mission rewards."
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::YELLOW
        << "PARTIAL SUCCESS    Reduced mission rewards."
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::SCARLET
        << "FAILURE            No mission rewards."
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << Helper::SCARLET
        << "CRITICAL INCIDENT  No mission rewards."
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << Helper::STEEL_BLUE
        << "ANOMALY DISCOVERY AND ACQUISITION"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Eligible successful or partially successful missions may discover anomalies.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Mission categories draw discoveries from separate anomaly pools.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Discovery is not guaranteed. Acquired anomalies are registered automatically.";

    displayRow++;

    // Display the closing operational reminder.
    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Review active assignments and personnel availability regularly.";

    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "The unknown does not end at the containment perimeter."
        << Helper::RESET;
}

// Explain daily operations and conclude Director orientation.
void GameplayGuide::displayDailyOperations(
    short& displayRow
) const
{
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "SECTION 10 // DAILY OPERATIONS"
        << Helper::RESET;

    displayRow++;

    // Explain the passage of operational time.
    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Facility operations progress through individual operational days.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Advancing the day initiates the next operational cycle.";

    displayRow++;

    // Explain daily operational processing.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "DAILY OPERATIONAL PROCESSING"
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Government funding is allocated.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Facility power is consumed.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Anomaly stability deteriorates.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Available personnel perform their regular operational duties.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Active facility development projects progress.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Active technology development projects accumulate DP.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Previously unlocked technologies provide passive benefits.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " - Active Field Operations progress toward completion.";

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Review the Daily Operations Summary following each cycle.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Enter R at the main menu to review today's completed missions.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Mission results include outcomes, rewards, and personnel returns.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Use P and N to navigate multiple mission result pages.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Inspect newly acquired anomalies and plan maintenance as needed.";

    displayRow++;

    // Explain unscheduled operational events.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "UNSCHEDULED OPERATIONAL EVENTS"
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Each operational day carries a 10% chance of an unscheduled event.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Events may occur without warning and require no prerequisites.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Previously encountered events may occur again.";

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::EMERALD
        << " - Beneficial events "
        << Helper::RESET
        << "may improve facility resources or containment conditions.";

    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::SCARLET
        << " - Detrimental events "
        << Helper::RESET
        << "may compromise resources or operational stability.";

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Emergency broadcasts identify events and their operational consequences.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Consequences are applied automatically.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Press ENTER to acknowledge the broadcast and resume operations.";

    displayRow++;
}

// Explain campaign persistence and continuity procedures.
void GameplayGuide::displayArchivalContinuity(
    short& displayRow
) const
{
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "SECTION 11 // ARCHIVAL CONTINUITY PROTOCOL"
        << Helper::RESET;

    displayRow++;

    // Establish the importance of operational continuity.
    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Operational continuity is a fundamental requirement";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "of the Foundation.";

    displayRow++;

    // Explain automatic campaign saving.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "AUTOMATIC ARCHIVAL OPERATIONS"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Facility progress is automatically archived following";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "each operational day and upon authorized shutdown.";

    displayRow++;

    // Explain successful archival notifications.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::EMERALD
        << "[ CONTINUITY RECORD SECURED ]"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "The current facility state has been successfully archived.";

    displayRow++;

    // Explain unsuccessful archival notifications.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::SCARLET
        << "[ CONTINUITY RECORD FAILURE ]"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Current progress has not been archived.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Resolve the archival failure before terminating operations.";

    displayRow++;

    // Explain campaign restoration.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "CONTINUITY RESTORATION"
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Select Continue Game during campaign initialization";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "to restore an existing continuity record.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Technology progress, unlocks, and Engineer assignments are preserved.";

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Returning Directors receive an operational briefing";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "before resuming facility command.";

    displayRow++;

    // Explain authorized campaign resets.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::AMBER
        << "TIMELINE RESET AUTHORIZATION"
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Initiating a new campaign requires authorization";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "when an existing continuity record is detected.";

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Subsequent archival operations supersede the previous record.";

    displayRow++;

    // Reinforce the Doctrine of Continuity.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::GRAY
        << Helper::ITALIC
        << "Progress is temporary."
        << Helper::RESET;

    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::WHITE
        << Helper::ITALIC
        << "Continuity is mandatory."
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::SCARLET
        << Helper::BOLD
        << "THE FACILITY MUST PERSIST."
        << Helper::RESET;
}

// Explain recommended Director procedures and conclude orientation.
void GameplayGuide::displayDirectorProcedures(
    short& displayRow
) const
{
    // Display the final section heading.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "SECTION 12 // DIRECTOR PROCEDURES"
        << Helper::RESET;

    displayRow++;

    // Establish a recommended operational routine.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "RECOMMENDED DIRECTOR PROCEDURES"
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " 1. Review facility resources and operational stability.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " 2. Inspect registered anomalies and containment requirements.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " 3. Evaluate personnel condition and availability.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " 4. Review active construction, technology projects, and Field Operations.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " 5. Authorize necessary operational actions.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << " 6. Advance to the next operational day.";

    displayRow++;

    // Explain terminal operating conventions.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "TERMINAL OPERATING PROTOCOL"
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Command inputs are processed by the terminal.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Human authorization is assumed, not verified.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Approved selections are displayed when available.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Other inputs may be recognized by internal systems.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Some commands are intentionally undocumented.";

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::GRAY
        << Helper::ITALIC
        << "Not all available functions are listed."
        << Helper::RESET;

    displayRow++;

    // Display the final Director advisory.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::YELLOW
        << "FINAL DIRECTOR ADVISORY"
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Not every phenomenon can be anticipated.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Not every outcome can be controlled.";

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "Remain vigilant. Exercise discretion. Maintain containment.";

    displayRow++;

    // Conclude the orientation.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::EMERALD
        << "DIRECTOR ORIENTATION COMPLETE"
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);
    std::cout << "You are authorized to assume operational command.";

    displayRow++;

    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "Order through understanding."
        << Helper::RESET;
}

// ==================== Guide Interface =======================

// Display the interactive C.H.A.O.S. Operations Guide.
void GameplayGuide::display() const
{
    int currentPage = 0;
    bool invalidSelection = false;

    while (true)
    {
        displayPage(currentPage, invalidSelection);
        invalidSelection = false;

        std::string input;
        if (!Helper::ReadMenuInput(input, true))
        {
            return;
        }

        if (input == "0")
        {
            Sound::Play("Sounds/keypress.wav");
            Helper::ClearRightPanel();
            return;
        }

        const auto result = Helper::ProcessPaginationInput(
            input, currentPage, TOTAL_PAGES);

        if (result == Helper::PaginationResult::PageChanged)
        {
            Sound::Play("Sounds/pageturn.wav");
        }
        else
        {
            Sound::PlayReject();
            invalidSelection = true;
        }
    }
}

// ==================== Guide Navigation ======================

// Display page navigation controls and validation messages.
void GameplayGuide::displayNavigation(
    int currentPage,
    short& displayRow,
    bool invalidSelection
) const
{
    // Leave a blank row beneath the page content.
    displayRow++;

    // Display the navigation separator.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "===================================================================="
        << Helper::RESET;

    const auto pagination = Helper::CalculatePagination(
        TOTAL_PAGES, 1, currentPage);

    Helper::DisplayPaginationNavigation(
        pagination, PANEL_START, displayRow);

    // Display the closing navigation separator.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "===================================================================="
        << Helper::RESET;

    // Display the validation message when necessary.
    if (invalidSelection)
    {
        Helper::MoveCursor(PANEL_START, displayRow++);

        std::cout << Helper::SCARLET
            << "Invalid selection or page unavailable."
            << Helper::RESET;
    }

    // Display the navigation input prompt.
    Helper::MoveCursor(PANEL_START, displayRow++);

    std::cout << "Select an option: ";
}