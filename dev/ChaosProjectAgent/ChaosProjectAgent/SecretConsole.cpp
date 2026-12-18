// ============================================================
// SecretConsole.cpp
// Purpose: Implements restricted terminal access, anomaly
//          communications, and transmission management.
// ============================================================

// ======================== Includes ==========================

#include "CommunicationSchedule.h"
#include "Helper.h"
#include "SecretConsole.h"
#include "Sound.h"
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include <conio.h>

// ======================= Constructor ========================

// Initialize the Secret Console.
SecretConsole::SecretConsole() = default;

// ================= Console Access Management ===============

// Record that the Secret Console has been accessed.
void SecretConsole::markAsAccessed()
{
    secretConsoleAccessed = true;
}

// Determine whether the Secret Console has been accessed.
bool SecretConsole::hasBeenAccessed() const
{
    return secretConsoleAccessed;
}

// Restore the saved restricted console access state.
void SecretConsole::restoreAccessState(bool saved_accessed)
{
    secretConsoleAccessed = saved_accessed;
}

// ================= Transmission Delivery ====================

// Process Asphodel's initial communication transmission.
void SecretConsole::processAsphodelCommunication(
    bool asphodelUnlocked)
{
    // Deliver AX008's initial transmission when both
    // the anomaly and Secret Console have been unlocked.
    if (asphodelUnlocked &&
        hasBeenAccessed())
    {
        AX000Message* ax008Message =
            messageDatabase.getMessageByID(4);

        // Deliver AX008's message if it has not already been delivered.
        if (ax008Message != nullptr &&
            ax008Message->getSenderID() == "AX008" &&
            !ax008Message->getIsDelivered())
        {
            messageDatabase.deliverMessage(4);
        }
    }
}

// ================= Console Navigation =======================

// Open the restricted terminal interface.
void SecretConsole::run(bool asphodelUnlocked)
{
    // Record that the restricted terminal has been accessed.
    markAsAccessed();

    // Process Asphodel's initial communication transmission.
    processAsphodelCommunication(asphodelUnlocked);

    // Define the restricted terminal panel position.
    constexpr short panelStart = 60;

    // Display the classified terminal access screen.
    Helper::ClearConsoleWindow();
    Helper::MoveCursor(0, 0);

    Helper::RestrictedTerminalSplash();

    // Wait for the director to acknowledge the interface.
    std::cout << Helper::CRIMSON
        << "Press any key to access the restricted terminal..."
        << Helper::RESET;

    _getch();

    // Clear the splash screen before loading the terminal.
    Helper::ClearConsoleWindow();

    // Display the persistent C.H.A.O.S. icon in the left-hand panel.
    Helper::MoveCursor(0, 0);

    std::cout << Helper::CRIMSON;

    Helper::ChaosBlank();

    std::cout << Helper::RESET;

    // Keep the restricted terminal open until the player returns.
    while (true)
    {
        // Clear the previous restricted terminal display.
        Helper::ClearRightPanel();

        // Apply the restricted terminal color scheme.
        std::cout << Helper::CRIMSON;

        // Display the restricted terminal heading.
        Helper::MoveCursor(panelStart, 0);

        std::cout << "====================================="
            << " C.H.A.O.S. INTERNAL TERMINAL "
            << "====";

        // Display the Foundation's restricted access doctrine.
        Helper::MoveCursor(panelStart, 1);

        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "Not all knowledge is authorized."
            << Helper::RESET
            << Helper::CRIMSON;

        Helper::MoveCursor(panelStart, 2);
        std::cout << "RESTRICTED ACCESS";

        // Display the restricted terminal options.
        Helper::MoveCursor(panelStart, 4);
        std::cout << "[1] System Diagnostics";

        Helper::MoveCursor(panelStart, 5);
        std::cout << "[2] Incoming Communications";

        Helper::MoveCursor(panelStart, 6);
        std::cout << "[3] Message Archive";

        Helper::MoveCursor(panelStart, 7);
        std::cout << "[SPACE] Return";

        // Display the restricted terminal warning.
        Helper::MoveCursor(panelStart, 9);
        std::cout << "====================================================================";

        Helper::MoveCursor(panelStart, 10);
        std::cout << "WARNING: UNLISTED INTERFACE DETECTED";

        Helper::MoveCursor(panelStart, 11);
        std::cout << "====================================================================";

        // Display the selection prompt.
        Helper::MoveCursor(panelStart, 13);
        std::cout << "Select an option: ";

        // Read the selection with Spacebar navigation enabled.
        const int choice = Helper::ReadMenuChoice(true);

        // Restore the default color before processing the selection.
        std::cout << Helper::RESET;

        switch (choice)
        {
        case 1:
        {
            // Play restricted terminal confirmation audio.
            Sound::Play("Sounds/valid.wav");

            // Clear the previous terminal menu.
            Helper::ClearRightPanel();

            // Display the system diagnostics.
            std::cout << Helper::CRIMSON;

            Helper::MoveCursor(panelStart, 0);

            std::cout << "=============================================="
                << " SYSTEM DIAGNOSTICS "
                << "====";

            // Display the Foundation's verification doctrine.
            Helper::MoveCursor(panelStart, 1);

            std::cout << Helper::STEEL_BLUE
                << Helper::ITALIC
                << "Trust nothing. Verify everything."
                << Helper::RESET
                << Helper::CRIMSON;

            Helper::MoveCursor(panelStart, 2);
            std::cout << "Facility connection: ACTIVE";

            Helper::MoveCursor(panelStart, 3);
            std::cout << "Archive connection: ACTIVE";

            Helper::MoveCursor(panelStart, 4);
            std::cout << "Security protocols: ACTIVE";

            Helper::MoveCursor(panelStart, 5);
            std::cout << "Unresolved discrepancy: 1";

            Helper::MoveCursor(panelStart, 6);
            std::cout << "Terminal status: OPERATIONAL";

            // Display return navigation.
            Helper::MoveCursor(panelStart, 8);
            std::cout << "[SPACE] Return";

            Helper::MoveCursor(panelStart, 9);
            std::cout << "====================================================================";

            // Wait for the player to return.
            while (true)
            {
                Helper::MoveCursor(panelStart, 11);
                std::cout << std::string(110, ' ');

                Helper::MoveCursor(panelStart, 11);
                std::cout << "Select an option: ";

                if (Helper::ReadMenuChoice(true) == 0)
                {
                    Sound::Play("Sounds/keypress.wav");
                    break;
                }

                Sound::Play("Sounds/invalid.wav");

                Helper::MoveCursor(panelStart, 12);
                std::cout << "Invalid selection. Press SPACE to return.";
            }

            std::cout << Helper::RESET;

            break;
        }

        case 2:
        {
            // Check whether unread transmissions are available.
            if (messageDatabase.hasUnreadMessages())
            {
                Sound::Play("Sounds/valid.wav");

                displayMessages(true);
            }
            else
            {
                Sound::Play("Sounds/invalid.wav");

                Helper::MoveCursor(panelStart, 15);

                std::cout << Helper::CRIMSON
                    << "ERROR: NO NEW COMMUNICATIONS AVAILABLE.";

                Helper::MoveCursor(panelStart, 17);
                std::cout << "Press ENTER to continue...";

                Helper::PauseConsoleWindow(true);

                std::cout << Helper::RESET;
            }

            break;
        }

        case 3:
            // Delegate archive availability validation to the message viewer.
            displayMessages(false);
            break;

        case 0:
            // Play dedicated return navigation audio.
            Sound::Play("Sounds/keypress.wav");

            // Restore the default console color.
            std::cout << Helper::RESET;

            // Game::processMenuAction handles facility restoration.
            return;

        default:
            // Play restricted terminal rejection audio.
            Sound::Play("Sounds/invalid.wav");

            Helper::MoveCursor(panelStart, 15);

            std::cout << Helper::CRIMSON
                << "Invalid selection.";

            Helper::MoveCursor(panelStart, 17);
            std::cout << "Press ENTER to continue...";

            Helper::PauseConsoleWindow(true);

            std::cout << Helper::RESET;

            break;
        }
    }
}

// ================= Communication Displays ===================

// Display unread transmissions or previously read messages.
void SecretConsole::displayMessages(bool showUnreadMessages)
{
    // Define the restricted terminal panel position.
    constexpr short panelStart = 60;

    // Define the institutional interface divider.
    const std::string divider(68, '=');

    // Track whether the archive is being opened for the first time.
    bool initialDisplay = true;

    // Store validation feedback between menu refreshes.
    bool invalidSelection = false;

    while (true)
    {
        // Clear only the right panel to preserve the C.H.A.O.S. icon.
        Helper::ClearRightPanel();

        short displayRow = 0;

        // Retrieve all stored transmissions.
        const std::vector<AX000Message>& messages =
            messageDatabase.getMessages();

        // Count transmissions belonging to the selected section.
        int matchingMessageCount = 0;

        for (const AX000Message& message : messages)
        {
            if (message.getIsDelivered() &&
                message.getHasBeenRead() != showUnreadMessages)
            {
                matchingMessageCount++;
            }
        }

        // ================= Communications Header =================

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::CRIMSON
            << "========== C.H.A.O.S. INTERNAL COMMUNICATIONS =========="
            << Helper::RESET;

        displayRow++;

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::CRIMSON
            << (showUnreadMessages
                ? "RESTRICTED ACCESS // INCOMING TRANSMISSIONS"
                : "RESTRICTED ACCESS // MESSAGE ARCHIVE")
            << Helper::RESET;

        displayRow++;

        // Display communications system metadata.
        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << "CHANNEL STATUS   : "
            << Helper::EMERALD
            << "ACTIVE"
            << Helper::RESET;

        Helper::MoveCursor(panelStart, displayRow++);
        std::cout << "AUDIT TRAIL      : DISABLED";

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout
            << (showUnreadMessages
                ? "PENDING MESSAGES : "
                : "ARCHIVED MESSAGES: ")
            << matchingMessageCount;

        displayRow++;

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::CRIMSON
            << divider
            << Helper::RESET;

        // ================= Transmission Registry =================

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << "ID";

        Helper::MoveCursor(panelStart + 9, displayRow - 1);
        std::cout << "ORIGIN";

        Helper::MoveCursor(panelStart + 18, displayRow - 1);
        std::cout << "SUBJECT";

        Helper::MoveCursor(panelStart + 56, displayRow - 1);
        std::cout << "STATUS";

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::CRIMSON
            << std::string(68, '-')
            << Helper::RESET;

        // Display only messages belonging to this section.
        for (const AX000Message& message : messages)
        {
            if (!message.getIsDelivered())
            {
                continue;
            }

            if (showUnreadMessages && message.getHasBeenRead())
            {
                continue;
            }

            if (!showUnreadMessages && !message.getHasBeenRead())
            {
                continue;
            }

            // Apply the sender's signature color.
            Helper::MoveCursor(panelStart, displayRow);

            if (message.getSenderID() == "AX000")
            {
                std::cout << Helper::TANGERINE;
            }
            else if (message.getSenderID() == "AX008")
            {
                std::cout << Helper::VIOLET;
            }
            else
            {
                std::cout << Helper::CRIMSON;
            }

            // Display the selectable message ID.
            std::cout << "["
                << std::right
                << std::setfill('0')
                << std::setw(3)
                << message.getMessageID()
                << std::setfill(' ')
                << "]";

            // Display the transmission origin.
            Helper::MoveCursor(panelStart + 9, displayRow);

            std::cout << message.getSenderID();

            // Display the transmission subject.
            Helper::MoveCursor(panelStart + 18, displayRow);

            std::cout << message.getMessageTitle();

            // Display the transmission status.
            Helper::MoveCursor(panelStart + 56, displayRow++);

            std::cout
                << (showUnreadMessages ? "UNREAD" : "ARCHIVED")
                << Helper::RESET;
        }

        // Display the appropriate empty-state message.
        if (matchingMessageCount == 0)
        {
            Helper::MoveCursor(panelStart, displayRow++);

            if (showUnreadMessages)
            {
                std::cout << "No unread transmissions.";
            }
            else
            {
                if (initialDisplay)
                {
                    Sound::Play("Sounds/invalid.wav");
                }

                std::cout << "No messages have been archived.";
            }
        }

        // Confirm successful initial archive access.
        if (initialDisplay &&
            !showUnreadMessages &&
            matchingMessageCount > 0)
        {
            Sound::Play("Sounds/valid.wav");
        }

        initialDisplay = false;

        // ================= Communications Footer =================

        displayRow++;

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::CRIMSON
            << divider
            << Helper::RESET;

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout
            << "This session will not appear in facility records.";

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::CRIMSON
            << "SESSION // 000";

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << divider
            << Helper::RESET;

        displayRow++;

        // Display return navigation.
        Helper::MoveCursor(panelStart, displayRow++);
        std::cout << "[SPACE] Return";

        // Display persistent validation feedback.
        if (invalidSelection)
        {
            Helper::MoveCursor(panelStart, displayRow++);

            std::cout << Helper::SCARLET
                << "Invalid or unavailable message."
                << Helper::RESET;
        }

        Helper::MoveCursor(panelStart, displayRow++);
        std::cout << "Select a transmission: ";

        // Read input with Spacebar navigation enabled.
        const int messageID = Helper::ReadMenuChoice(true);

        invalidSelection = false;

        // Return to the restricted terminal.
        if (messageID == 0)
        {
            Sound::Play("Sounds/keypress.wav");

            std::cout << Helper::RESET;

            return;
        }

        // Retrieve the selected transmission.
        AX000Message* message =
            messageDatabase.getMessageByID(messageID);

        // Verify that the selected transmission is available.
        if (message == nullptr ||
            !message->getIsDelivered() ||
            (showUnreadMessages && message->getHasBeenRead()) ||
            (!showUnreadMessages && !message->getHasBeenRead()))
        {
            Sound::Play("Sounds/invalid.wav");

            invalidSelection = true;

            continue;
        }

        // Play the transmission access sound.
        Sound::Play("Sounds/opendisplay.wav");

        // ================= Transmission Viewer ===================

        // Clear the message list while preserving the C.H.A.O.S. icon.
        Helper::ClearRightPanel();

        displayRow = 0;

        // Determine the sender's signature color.
        const auto senderColor =
            message->getSenderID() == "AX000"
            ? Helper::TANGERINE
            : message->getSenderID() == "AX008"
            ? Helper::VIOLET
            : Helper::CRIMSON;

        // Display the institutional communications heading.
        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::CRIMSON
            << "========== C.H.A.O.S. INTERNAL COMMUNICATIONS ==========";

        displayRow++;

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout
            << "RESTRICTED TRANSMISSION // DIRECTOR ACCESS ONLY";

        displayRow++;

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << divider
            << Helper::RESET;

        // ================= Transmission Metadata =================

        displayRow++;

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << "TRANSMISSION ID : MSG-"
            << std::right
            << std::setfill('0')
            << std::setw(3)
            << message->getMessageID()
            << std::setfill(' ');

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << "ORIGIN          : "
            << senderColor
            << message->getSenderID()
            << Helper::RESET;

        // Display the transmission subject.
        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << "SUBJECT         : "
            << senderColor
            << message->getMessageTitle()
            << Helper::RESET;

        Helper::MoveCursor(panelStart, displayRow++);
        std::cout << "RECIPIENT       : FACILITY DIRECTOR";

        Helper::MoveCursor(panelStart, displayRow++);
        std::cout << "CHANNEL         : UNREGISTERED";

        Helper::MoveCursor(panelStart, displayRow++);
        std::cout << "AUTHENTICATION  : UNKNOWN";

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << "ARCHIVE STATUS  : "
            << senderColor
            << (message->getHasBeenRead() ? "ARCHIVED" : "UNREAD")
            << Helper::RESET;

        displayRow++;

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::CRIMSON
            << divider
            << Helper::RESET;

        // ================= Transmission Content ==================

        displayRow++;

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << senderColor
            << "BEGIN TRANSMISSION";

        displayRow++;

        // Render the original message without altering its content.
        displayRow = Helper::RenderPositionedText(
            message->getMessageText(),
            panelStart,
            displayRow
        );

        displayRow++;

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << senderColor
            << "END TRANSMISSION"
            << Helper::RESET;

        displayRow++;

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::CRIMSON
            << divider
            << Helper::RESET;

        // ================= Transmission Archive ==================

        // Mark incoming transmissions as read when opened.
        if (showUnreadMessages)
        {
            message->markAsRead();

            Helper::MoveCursor(panelStart, displayRow++);

            std::cout
                << "SYSTEM: Transmission marked as read.";
        }

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout
            << "SYSTEM: Transmission retained in local archive.";

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::CRIMSON
            << "SESSION // 000";

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << divider
            << Helper::RESET;

        displayRow++;

        // Display return navigation.
        Helper::MoveCursor(panelStart, displayRow++);
        std::cout << "[SPACE] Return";

        // Wait for the player to return to the message list.
        while (true)
        {
            Helper::MoveCursor(panelStart, displayRow);
            std::cout << std::string(110, ' ');

            Helper::MoveCursor(panelStart, displayRow);
            std::cout << "Select an option: ";

            if (Helper::ReadMenuChoice(true) == 0)
            {
                Sound::Play("Sounds/keypress.wav");

                break;
            }

            Sound::Play("Sounds/invalid.wav");

            Helper::MoveCursor(panelStart, displayRow + 1);

            std::cout << Helper::SCARLET
                << "Invalid selection. Press SPACE to return."
                << Helper::RESET;
        }

        // Restore the default console color before refreshing the list.
        std::cout << Helper::RESET;
    }
}

// ================= Communication Monitor ====================

// Display unread communication notifications beneath the main menu.
void SecretConsole::displayCommunicationMonitor() const
{
    // Check whether either sender has unread transmissions.
    bool ax000Unread = false;
    bool ax008Unread = false;

    for (const AX000Message& message :
        messageDatabase.getMessages())
    {
        if (!message.getIsDelivered() ||
            message.getHasBeenRead())
        {
            continue;
        }

        if (message.getSenderID() == "AX000")
        {
            ax000Unread = true;
        }
        else if (message.getSenderID() == "AX008")
        {
            ax008Unread = true;
        }
    }

    // Position the monitor directly beneath the menu prompt.
    COORD menuPosition = Helper::GetCursorPosition();

    Helper::MoveCursor(0, menuPosition.Y + 1);

    // Display AX000 notifications in orange.
    if (ax000Unread)
    {
        std::cout << Helper::TANGERINE
            << "[NEW MESSAGE] AX000"
            << Helper::RESET << "\n";
    }

    // Display AX008 notifications in violet.
    if (ax008Unread)
    {
        std::cout << Helper::VIOLET
            << "[NEW MESSAGE] AX008"
            << Helper::RESET << "\n";
    }

    // Restore the cursor to the main menu input position.
    // This ensures the next player input appears beside the prompt.
    Helper::MoveCursor(menuPosition.X, menuPosition.Y);
}

// ================= Transmission Scheduling ==================

// Process scheduled anomaly communications.
void SecretConsole::processDailyCommunications(
    int currentDay,
    bool asphodelUnlocked)
{
    // Communications require previous restricted terminal access.
    if (!hasBeenAccessed())
    {
        return;
    }

    // Evaluate an individual transmission's delivery requirements.
    auto processTransmission =
        [&](const CommunicationSchedule::TransmissionRule& rule)
        {
            // Verify the earliest permitted delivery day.
            if (currentDay < rule.earliestDay)
            {
                return;
            }

            // Verify Asphodel's unlock requirement.
            if (rule.requiresAsphodel && !asphodelUnlocked)
            {
                return;
            }

            // Retrieve the scheduled transmission.
            AX000Message* message =
                messageDatabase.getMessageByID(rule.messageID);

            // Reject missing or previously delivered transmissions.
            if (message == nullptr ||
                message->getIsDelivered())
            {
                return;
            }

            // Verify the preceding transmission when required.
            if (rule.prerequisiteMessageID != 0)
            {
                const AX000Message* prerequisite =
                    messageDatabase.getMessageByID(
                        rule.prerequisiteMessageID
                    );

                // Require the preceding transmission to be
                // both delivered and read.
                if (prerequisite == nullptr ||
                    !prerequisite->getIsDelivered() ||
                    !prerequisite->getHasBeenRead())
                {
                    return;
                }
            }

            // Deliver the eligible transmission.
            messageDatabase.deliverMessage(rule.messageID);
        };

    // Process Appleman's independent communication sequence.
    for (const auto& rule : CommunicationSchedule::applemanRules)
    {
        processTransmission(rule);
    }

    // Process Asphodel's independent communication sequence.
    for (const auto& rule : CommunicationSchedule::asphodelRules)
    {
        processTransmission(rule);
    }
}