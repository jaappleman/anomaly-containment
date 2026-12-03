
#include "Anomaly.h"

// ============================================================
// Anomaly.cpp
// Purpose: Implements anomaly identification, stability
//          management, status reporting, and maintenance.
// ============================================================

// ======================== Includes ==========================

#include <iostream>
#include <algorithm>
#include <iomanip>
#include "Helper.h"

// ====================== Constructor =========================

Anomaly::Anomaly(
    int anomaly_id, 
    std::string anomaly_name,
    std::string anomaly_description, 
    int starting_stability)
    : anomalyId(anomaly_id),
    anomalyName(anomaly_name),
    anomalyDescription(anomaly_description),
    anomalyStability(std::clamp(starting_stability, 0, 100))
{
}





// Display anomaly information and current stability condition.
void Anomaly::displayInfo() const
{
    // Retrieve the current anomaly status.
    std::string status = getStatus();

    // Determine the display color based on anomaly status.
    std::string statusColor;

    if (status == "Stable")
    {
        statusColor = Helper::EMERALD;
    }
    else if (status == "Unstable")
    {
        statusColor = Helper::AMBER;
    }
    else
    {
        statusColor = Helper::SCARLET;
    }

    // Calculate the number of filled bar segments.
    const int barWidth = 20;
    int filledSegments = anomalyStability / 5;

    // Retrieve the current console row.
    COORD cursorPosition = Helper::GetCursorPosition();

    // Position the anomaly entry in the right panel.
    Helper::MoveCursor(60, cursorPosition.Y);

    // Display anomaly identification and name.
    std::cout << "Anomaly #" << anomalyId
        << ", ID: "
        << Helper::ICE_BLUE << "AX"
        << std::right
        << std::setfill('0')
        << std::setw(3)
        << anomalyId
        << std::setfill(' ')
        << Helper::RESET
        << ", Name: \"" << anomalyName << "\""
        << " | Stability: "
        << std::setw(3) << anomalyStability << "%, "
        << statusColor << status
        << Helper::RESET << " ["
        << statusColor;

    // Display filled stability bar segments.
    for (int i = 0; i < filledSegments; i++)
    {
        std::cout << '#';
    }

    // Display remaining unfilled segments.
    std::cout << Helper::LIGHT_GRAY;

    for (int i = filledSegments; i < barWidth; i++)
    {
        std::cout << ' ';
    }

    std::cout << Helper::RESET << "]\n";
}




// ================ Stability Management ======================

void Anomaly::adjustStability(int change_amount)
{
    anomalyStability = std::clamp(
        anomalyStability + change_amount, 0, 100);
}

void Anomaly::performMaintenance(int repair_amount)
{
    adjustStability(repair_amount);
}

// Apply daily stability decay based on anomaly status.
void Anomaly::applyDailyStabilityDecay()
{
    // Determine stability decay based on current anomaly status.
    if (getStatus() == "Stable")
    {
        anomalyStability -= 1;
    }
    else if (getStatus() == "Unstable")
    {
        anomalyStability -= 3;
    }
    else
    {
        anomalyStability -= 5;
    }

    // Prevent anomaly stability from dropping below zero.
    if (anomalyStability < 0)
    {
        anomalyStability = 0;
    }
}

// ======================= Getters ============================

int Anomaly::getStability() const
{
    return anomalyStability;
}

int Anomaly::getAnomalyId() const
{
    return anomalyId;
}

std::string Anomaly::getAnomalyName() const
{
    return anomalyName;
}

std::string Anomaly::getAnomalyDescription() const
{
    return anomalyDescription;
}

std::string Anomaly::getStatus() const
{
    if (anomalyStability >= 70)
    {
        return "Stable";
    }
    else if (anomalyStability >= 31)
    {
        return "Unstable";
    }
    else
    {
        return "Critical";
    }
}
