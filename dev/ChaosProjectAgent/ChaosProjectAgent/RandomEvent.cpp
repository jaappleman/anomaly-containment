

// ============================================================
// RandomEvent.cpp
// Purpose: Processes unscheduled facility events, applies
//          immediate consequences, and displays emergency
//          broadcasts to the player.
// ============================================================

// ======================== Includes ==========================

#include "Anomaly.h"
#include "Facility.h"
#include "Helper.h"
#include "RandomEvent.h"
#include "Sound.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <sstream>

// ===================== Event Processing =====================

// Attempt to trigger a random facility event.
bool RandomEvent::processDailyEvent(Facility& facility)
{
    // Initialize the random number generator.
    static std::mt19937 generator(std::random_device{}());

    // Determine whether an event occurs today.
    std::uniform_int_distribution<int> eventRoll(1, 100);

    if (eventRoll(generator) > EVENT_CHANCE)
    {
        return false;
    }

    // Randomly select one of the available events.
    std::uniform_int_distribution<int> eventSelection(
        1, EVENT_COUNT);

    const int eventID = eventSelection(generator);

    // Store the emergency broadcast information.
    std::string eventName;
    std::string eventDescription;
    std::ostringstream consequences;

    // Construct the resource transaction source using
    // the selected event's unique ID and assigned name.
    const auto getEventSource = [&eventID, &eventName]()
    {
        return std::string("Random Event | ID: ") +
            std::to_string(eventID) +
            " | " +
            eventName;
    };

    // Limit individual anomaly entries in emergency broadcasts.
    constexpr int maxDisplayedAnomalies = 10;

    // Automatically display positive signs for resource gains.
    consequences << std::showpos;

    // Determine the classification of the event.
    const bool beneficialEvent = eventID <= 5;

    // Initialize the structured daily random event record.
    DailyRandomEvent eventRecord{};

    eventRecord.eventId = eventID;
    eventRecord.beneficial = beneficialEvent;

    // Apply the selected event's consequences.
    switch (eventID)
    {
    case 1:
    {
        eventName = "UNEXPECTED APPROPRIATION";

        eventDescription =
            "An unanticipated government funding allocation \n"
            "has been approved.\n\n"
            "No explanation accompanies the authorization.\n"
            "The originating department could not be identified.";

        const int previousCredits = facility.getCredits();

        facility.adjustCredits(
            250,
            getEventSource()
        );

        consequences << "Credits: "
            << facility.getCredits() - previousCredits;

        break;
    }

    case 2:
    {
        eventName = "RESIDUAL RESONANCE";

        eventDescription =
            "An unexplained energy fluctuation has replenished \n"
            "the facility's power reserves.\n\n"
            "Engineering personnel have confirmed that the \n"
            "energy originated from an unknown source.";

        const int previousPower = facility.getPower();

        facility.adjustPower(
            20,
            getEventSource()
        );

        consequences << "Power: "
            << facility.getPower() - previousPower;

        break;
    }

    case 3:
    {
        eventName = "SCIENTIFIC BREAKTHROUGH";

        eventDescription =
            "Previously unrelated research observations have \n"
            "produced an unexpected scientific advancement.\n\n"
            "Several theoretical models have been validated \n"
            "without conventional experimentation.";

        const int previousResearch =
            facility.getResearchPoints();

        facility.addResearchPoints(
            30,
            getEventSource()
        );

        consequences << "Research Points: "
            << facility.getResearchPoints() - previousResearch;

        break;
    }

    case 4:
    {
        eventName = "STRUCTURAL EQUILIBRIUM";

        eventDescription =
            "Facility monitoring systems report an unexplained \n"
            "improvement in structural integrity.\n\n"
            "Previously documented structural irregularities \n"
            "appear to have corrected themselves.";

        const int previousStability =
            facility.getFacilityStability();

        facility.adjustFacilityStability(
            15,
            getEventSource()
        );

        consequences << "Facility Stability: "
            << facility.getFacilityStability() - previousStability
            << " percentage points";

        break;
    }

    case 5:
    {
        eventName = "THE QUIET INTERVAL";

        eventDescription =
            "All registered anomalies have entered an unusual \n"
            "period of synchronized inactivity.\n\n"
            "Containment monitoring systems report improved \n"
            "stability throughout the facility.\n\n"
            "The reason for this collective behavior is unknown.";

        int affectedAnomalies = 0;

        // Apply the stability improvement to every registered anomaly.
        for (const Anomaly& registeredAnomaly :
            facility.getAnomalies())
        {
            Anomaly* anomaly = facility.findAnomalyById(
                registeredAnomaly.getAnomalyId());

            if (anomaly == nullptr)
            {
                continue;
            }

            const int previousStability =
                anomaly->getStability();

            anomaly->adjustStability(10);

            const int stabilityChange =
                anomaly->getStability() - previousStability;

            // Record the individual anomaly stability transaction.
            DailyRandomEventAnomalyChange change{};

            change.anomalyId = anomaly->getAnomalyId();
            change.anomalyName = anomaly->getAnomalyName();

            change.previousStability = previousStability;
            change.requestedChange = 10;
            change.actualChange = stabilityChange;
            change.currentStability = anomaly->getStability();

            eventRecord.anomalyChanges.push_back(change);

            // Skip anomalies whose stability did not change.
            if (stabilityChange == 0)
            {
                continue;
            }

            affectedAnomalies++;

            // Limit displayed entries to maxDisplayedAnomalies.
            if (affectedAnomalies <= maxDisplayedAnomalies)
            {
                consequences << std::noshowpos
                    << "AX"
                    << std::setfill('0')
                    << std::setw(3)
                    << anomaly->getAnomalyId()
                    << std::setfill(' ')
                    << " | "
                    << anomaly->getAnomalyName()
                    << " | Stability: "
                    << std::showpos
                    << stabilityChange
                    << " percentage points\n";
            }
        }

        // Summarize the total number of affected anomalies.
        consequences << std::noshowpos
            << "\nTotal Anomalies Improved: "
            << affectedAnomalies << "\n";

        // Notify the director when additional entries are omitted.
        if (affectedAnomalies > maxDisplayedAnomalies)
        {
            consequences
                << "Display limited to "
                << maxDisplayedAnomalies << " anomalies.\n"
                << "Stability improvements applied to all eligible \n"
                << "registered anomalies.\n";
        }

        break;
    }

    case 6:
    {
        eventName = "EMERGENCY EXPENDITURE";

        eventDescription =
            "An unexpected infrastructure fault has required \n"
            "immediate emergency expenditure.\n\n"
            "The necessary funds have been withdrawn from \n"
            "the facility's operational budget.";

        const int previousCredits = facility.getCredits();

        facility.adjustCredits(
            -150,
            getEventSource()
        );

        consequences << "Credits: "
            << facility.getCredits() - previousCredits;

        break;
    }

    case 7:
    {
        eventName = "THE BLACKOUT";

        eventDescription =
            "An unidentified electrical disturbance has \n"
            "depleted the facility's power reserves.\n\n"
            "Engineering personnel report that several \n"
            "monitoring systems briefly recorded impossible \n"
            "electrical readings.";

        const int previousPower = facility.getPower();

        facility.adjustPower(
            -20,
            getEventSource()
        );

        consequences << "Power: "
            << facility.getPower() - previousPower;

        break;
    }

    case 8:
    {
        eventName = "CORRUPTED RECORDS";

        eventDescription =
            "Several research archives now contain \n"
            "contradictory and unintelligible information.\n\n"
            "Affected records have been quarantined.\n"
            "Recovery of the original information has failed.";

        const int previousResearch =
            facility.getResearchPoints();

        // Prevent the event from removing unavailable points.
        const int researchLost =
            (std::min)(20, previousResearch);

        if (researchLost > 0)
        {
            facility.spendResearchPoints(
                researchLost,
                getEventSource()
            );
        }

        consequences << "Research Points: "
            << facility.getResearchPoints() - previousResearch;

        break;
    }

    case 9:
    {
        eventName = "STRUCTURAL DISPLACEMENT";

        eventDescription =
            "Internal facility measurements no longer \n"
            "correspond to the original architectural plans.\n\n"
            "Several corridors have inexplicably changed \n"
            "dimensions.\n\n"
            "The origin of this phenomenon remains unknown.";

        const int previousStability =
            facility.getFacilityStability();

        facility.adjustFacilityStability(
            -15,
            getEventSource()
        );

        consequences << "Facility Stability: "
            << facility.getFacilityStability() - previousStability
            << " percentage points";

        break;
    }

    case 10:
    {
        eventName = "CONTAINMENT RESONANCE";

        eventDescription =
            "An unidentified frequency has propagated \n"
            "throughout the containment sectors.\n\n"
            "Monitoring equipment has registered a simultaneous \n"
            "deterioration in anomaly stability.\n\n"
            "The source of the transmission remains unidentified.";

        int affectedAnomalies = 0;

        // Apply the stability penalty to every registered anomaly.
        for (const Anomaly& registeredAnomaly :
            facility.getAnomalies())
        {
            Anomaly* anomaly = facility.findAnomalyById(
                registeredAnomaly.getAnomalyId());

            if (anomaly == nullptr)
            {
                continue;
            }

            const int previousStability =
                anomaly->getStability();

            anomaly->adjustStability(-10);

            const int stabilityChange =
                anomaly->getStability() - previousStability;

            // Record the individual anomaly stability transaction.
            DailyRandomEventAnomalyChange change{};

            change.anomalyId = anomaly->getAnomalyId();
            change.anomalyName = anomaly->getAnomalyName();

            change.previousStability = previousStability;
            change.requestedChange = -10;
            change.actualChange = stabilityChange;
            change.currentStability = anomaly->getStability();

            eventRecord.anomalyChanges.push_back(change);

            // Skip anomalies whose stability did not change.
            if (stabilityChange == 0)
            {
                continue;
            }

            affectedAnomalies++;

            // Limit displayed entries to maxDisplayedAnomalies.
            if (affectedAnomalies <= maxDisplayedAnomalies)
            {
                consequences << std::noshowpos
                    << "AX"
                    << std::setfill('0')
                    << std::setw(3)
                    << anomaly->getAnomalyId()
                    << std::setfill(' ')
                    << " | "
                    << anomaly->getAnomalyName()
                    << " | Stability: "
                    << std::showpos
                    << stabilityChange
                    << " percentage points\n";
            }
        }

        // Summarize the total number of affected anomalies.
        consequences << std::noshowpos
            << "\nTotal Anomalies Destabilized: "
            << affectedAnomalies << "\n";

        // Notify the director when additional entries are omitted.
        if (affectedAnomalies > maxDisplayedAnomalies)
        {
            consequences
                << "Display limited to "
                << maxDisplayedAnomalies << " anomalies.\n"
                << "Stability penalties applied to all eligible \n"
                << "registered anomalies.\n";
        }

        break;
    }

    default:
        return false;
    }

    // Capture the completed emergency broadcast information.
    eventRecord.eventName = eventName;
    eventRecord.eventDescription = eventDescription;
    eventRecord.consequences = consequences.str();

    // Preserve the event in the daily operations record.
    facility.recordDailyRandomEvent(eventRecord);

    // ================= Emergency Broadcast ==================

    // Define the broadcast panel position.
    constexpr short panelStart = 60;
    short displayRow = 0;

    // Clear the facility interface.
    Helper::ClearConsoleWindow();
    Helper::MoveCursor(0, 0);

    // Play the emergency broadcast audio.
    Sound::Play("Sounds/emergency.wav");

    // Display the emergency warning artwork.
    Helper::EmergencyBroadcastIcon();

    // Display the emergency broadcast heading.
    Helper::MoveCursor(panelStart, displayRow++);

    std::cout << Helper::CRIMSON
        << "================== C.H.A.O.S. EMERGENCY BROADCAST =================="
        << Helper::RESET;

    // Display the Foundation's emergency operations doctrine.
    Helper::MoveCursor(panelStart, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << Helper::ITALIC
        << "Order is maintained, not guaranteed."
        << Helper::RESET;

    // Display the terminal override notification.
    Helper::MoveCursor(panelStart, displayRow++);

    std::cout << Helper::CRIMSON
        << "WARNING: AUTOMATED TERMINAL OVERRIDE ACTIVE"
        << Helper::RESET;

    displayRow++;

    // Display broadcast metadata.
    Helper::MoveCursor(panelStart, displayRow++);
    std::cout << "BROADCAST CLASSIFICATION : INTERNAL";

    Helper::MoveCursor(panelStart, displayRow++);
    std::cout << "OPERATIONAL DAY          : "
        << facility.getCurrentDay();

    Helper::MoveCursor(panelStart, displayRow++);
    std::cout << "EVENT DESIGNATION        : EVENT-"
        << std::right
        << std::setfill('0')
        << std::setw(2)
        << eventID
        << std::setfill(' ');

    Helper::MoveCursor(panelStart, displayRow++);
    std::cout << "TRANSMISSION STATUS      : "
        << Helper::EMERALD
        << "VERIFIED"
        << Helper::RESET;

    displayRow++;

    // Display the broadcast separator.
    Helper::MoveCursor(panelStart, displayRow++);

    std::cout << Helper::CRIMSON
        << "===================================================================="
        << Helper::RESET;

    displayRow++;

    // Display the event classification.
    Helper::MoveCursor(panelStart, displayRow++);

    std::cout
        << (beneficialEvent ? Helper::EMERALD : Helper::SCARLET)
        << (beneficialEvent
            ? "[ BENEFICIAL EVENT ]"
            : "[ DETRIMENTAL EVENT ]")
        << Helper::RESET;

    displayRow++;

    // Display the event title.
    Helper::MoveCursor(panelStart, displayRow++);

    std::cout
        << (beneficialEvent ? Helper::EMERALD : Helper::SCARLET)
        << eventName
        << Helper::RESET;

    displayRow++;

    // Address the facility director.
    Helper::MoveCursor(panelStart, displayRow++);
    std::cout << "Director,";

    displayRow++;

    // Render the event description in the right-hand panel.
    displayRow = Helper::RenderPositionedText(
        eventDescription,
        panelStart,
        displayRow);

    displayRow++;

    // Display the operational consequences heading.
    Helper::MoveCursor(panelStart, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "OPERATIONAL CONSEQUENCES"
        << Helper::RESET;

    Helper::MoveCursor(panelStart, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << "--------------------------------------------------------------------"
        << Helper::RESET;

    // Render the actual event consequences.
    std::cout
        << (beneficialEvent ? Helper::EMERALD : Helper::SCARLET);

    displayRow = Helper::RenderPositionedText(
        consequences.str(),
        panelStart,
        displayRow);

    std::cout << Helper::RESET;

    displayRow++;

    // Display the emergency broadcast footer.
    Helper::MoveCursor(panelStart, displayRow++);

    std::cout << Helper::CRIMSON
        << "===================================================================="
        << Helper::RESET;

    Helper::MoveCursor(panelStart, displayRow++);

    std::cout << Helper::CRIMSON
        << "C.H.A.O.S. // ORDER THROUGH UNDERSTANDING"
        << Helper::RESET;

    Helper::MoveCursor(panelStart, displayRow++);

    std::cout << Helper::CRIMSON
        << "===================================================================="
        << Helper::RESET;

    displayRow++;

    // Wait for the director to acknowledge the transmission.
    Helper::MoveCursor(panelStart, displayRow++);

    std::cout << "Press ENTER to acknowledge transmission...";

    Helper::PauseConsoleWindow(true);

    // Clear the broadcast before restoring the facility interface.
    Helper::ClearConsoleWindow();

    // Report that a random event occurred.
    return true;
}