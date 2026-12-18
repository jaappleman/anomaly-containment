#pragma once
#include <string>

// ============================================================
// SecretConsole.h
// Purpose: Defines the SecretConsole class, which manages
//          restricted terminal access, anomaly communications,
//          transmission delivery, and message notifications.
// ============================================================

// ======================== Includes ==========================

#include "AX000MessageDatabase.h"

// ===================== Class Declaration ====================

class SecretConsole
{
private:
    // =================== Console State ======================

    // Track whether the Secret Console has been accessed.
    bool secretConsoleAccessed = false;

    // Record that the Secret Console has been accessed.
    void markAsAccessed();

    // ================= Communication Displays ===================

    // Display unread transmissions or previously read messages.
    void displayMessages(bool showUnreadMessages);

    // ================= Classified Record Displays =================

    // Display static classified records using shared navigation.
    void displayClassifiedRecord(
        const std::string& title,
        const std::string& doctrine,
        const std::string& content
    );

    // ================= Transmission Delivery ====================

    // Process Asphodel's initial communication transmission.
    void processAsphodelCommunication(bool asphodelUnlocked);

public:
    // ===================== Constructor ======================

    SecretConsole();

    // ================= Console Access Management ============

    // Determine whether the Secret Console has been accessed.
    bool hasBeenAccessed() const;

    // Restore the saved restricted console access state.
    void restoreAccessState(bool saved_accessed);

    // ================= Console Navigation =======================

    // Open the restricted terminal interface.
    void run(bool asphodelUnlocked);

    // ================= Communication Monitor ====================

    // Display unread communication notifications beneath the main menu.
    void displayCommunicationMonitor() const;

    // ================= Transmission Scheduling ==================

    // Process scheduled communications from both anomalies.
    void processDailyCommunications(
        int currentDay,
        bool asphodelUnlocked = false
    );

    // ================= Communication Management =============

    // Store and manage anomaly communication transmissions.
    AX000MessageDatabase messageDatabase;
};