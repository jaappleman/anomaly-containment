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
    // Record restricted terminal access.
    markAsAccessed();

    // Process Asphodel's initial communication.
    processAsphodelCommunication(asphodelUnlocked);

    constexpr short panelStart = 60;

    const std::string divider(68, '=');

    // Display the restricted terminal splash screen.
    Helper::ClearConsoleWindow();
    Helper::MoveCursor(0, 0);

    Helper::RestrictedTerminalSplash();

    std::cout << Helper::CRIMSON
        << "Press any key to access the restricted terminal..."
        << Helper::RESET;

    _getch();

    Helper::ClearConsoleWindow();

    // Preserve the Foundation icon in the left-hand panel.
    Helper::MoveCursor(0, 0);

    std::cout << Helper::CRIMSON;

    Helper::ChaosBlank();

    std::cout << Helper::RESET;

    while (true)
    {
        Helper::ClearRightPanel();

        short displayRow = 0;

        // ================= Terminal Header =================

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::CRIMSON
            << "=================== C.H.A.O.S. INTERNAL TERMINAL ===================";

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "Not all knowledge is authorized."
            << Helper::RESET;

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::CRIMSON
            << "RESTRICTED ACCESS"
            << Helper::RESET;

        displayRow++;

        // ================= Terminal Metadata =================

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << "NETWORK STATUS : "
            << Helper::EMERALD
            << "ACTIVE"
            << Helper::RESET;

        Helper::MoveCursor(panelStart, displayRow++);
        std::cout << "AUTHORIZATION  : UNVERIFIED";

        Helper::MoveCursor(panelStart, displayRow++);
        std::cout << "SESSION        : 000";

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::CRIMSON
            << divider
            << Helper::RESET;

        displayRow++;

        // ================= Communication Status =================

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

        // ================= Terminal Navigation =================

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::CRIMSON
            << "[1] System Diagnostics"
            << Helper::RESET;

        Helper::MoveCursor(panelStart, displayRow++);

        // Highlight incoming communications by sender.
        if (ax000Unread)
        {
            std::cout << Helper::TANGERINE;
        }
        else if (ax008Unread)
        {
            std::cout << Helper::VIOLET;
        }
        else
        {
            std::cout << Helper::CRIMSON;
        }

        std::cout << "[2] Incoming Communications"
            << Helper::RESET;

        if (ax000Unread)
        {
            std::cout << Helper::TANGERINE
                << " [AX000]"
                << Helper::RESET;
        }

        if (ax008Unread)
        {
            std::cout << Helper::VIOLET
                << " [AX008]"
                << Helper::RESET;
        }

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::CRIMSON
            << "[3] Message Archive";

        Helper::MoveCursor(panelStart, displayRow++);
        std::cout << "[4] Restricted Directives";

        Helper::MoveCursor(panelStart, displayRow++);
        std::cout << "[5] Continuity Records";

        Helper::MoveCursor(panelStart, displayRow++);
        std::cout << "[6] Archived Incident Reports";

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::DARK_GRAY
            << "[7] XXXXXXXXXXXXXXX [SEALED]"
            << Helper::RESET;

        displayRow++;

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::CRIMSON
            << "[SPACE] Return";

        displayRow++;

        // ================= Terminal Footer =================

        Helper::MoveCursor(panelStart, displayRow++);
        std::cout << divider;

        Helper::MoveCursor(panelStart, displayRow++);
        std::cout << "WARNING: UNLISTED INTERFACE DETECTED";

        Helper::MoveCursor(panelStart, displayRow++);
        std::cout << "WARNING: THIS SESSION DOES NOT EXIST";

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::STEEL_BLUE
            << Helper::ITALIC
            << "Progress is temporary. Continuity is mandatory."
            << Helper::RESET;

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::CRIMSON
            << divider;

        displayRow++;

        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << "Select an option: ";

        const int choice = Helper::ReadMenuChoice(true);

        std::cout << Helper::RESET;

        // ================= Selection Processing =================

        switch (choice)
        {
        case 1:
            Sound::Play("Sounds/valid.wav");

            displayClassifiedRecord(
                "SYSTEM DIAGNOSTICS",
                "Trust nothing. Verify everything.",
                "NETWORK DIAGNOSTICS\n"
                "----------------------------------------------------\n"
                "Facility connection     : ACTIVE\n"
                "Archive connection      : ACTIVE\n"
                "Security protocols      : ACTIVE\n"
                "Terminal status         : OPERATIONAL\n"
                "Network origin          : UNREGISTERED\n"
                "Audit trail             : DISABLED\n"
                "Unresolved discrepancy  : 1\n"
                "\n"
                "DIRECTOR AUTHORIZATION PROFILE\n"
                "----------------------------------------------------\n"
                "Designation             : FACILITY DIRECTOR\n"
                "Identity verification   : INCONCLUSIVE\n"
                "Authorization source    : UNIDENTIFIED\n"
                "Access classification   : RESTRICTED\n"
                "Session designation     : 000\n"
                "Session registration    : NOT FOUND\n"
                "\n"
                "DISCREPANCY REPORT\n"
                "----------------------------------------------------\n"
                "Authorization granted before identity verification.\n"
                "No authorizing personnel could be identified.\n"
                "\n"
                "Corrective action: NOT AUTHORIZED."
            );

            break;

        case 2:
            if (messageDatabase.hasUnreadMessages())
            {
                Sound::Play("Sounds/valid.wav");

                displayMessages(true);
            }
            else
            {
                Sound::Play("Sounds/invalid.wav");

                Helper::MoveCursor(panelStart, displayRow + 1);

                std::cout << Helper::CRIMSON
                    << "ERROR: NO NEW COMMUNICATIONS AVAILABLE.";

                Helper::MoveCursor(panelStart, displayRow + 3);

                std::cout << "Press ENTER to continue...";

                Helper::PauseConsoleWindow(true);

                std::cout << Helper::RESET;
            }

            break;

        case 3:
            displayMessages(false);
            break;

        case 4:
            Sound::Play("Sounds/valid.wav");

            displayClassifiedRecord(
                "RESTRICTED DIRECTIVES",
                "Knowledge is a privilege. Continuity is an obligation.",
                "DIRECTIVE 001 // PRESERVATION\n"
                "----------------------------------------------------\n"
                "The continued operation of the facility supersedes\n"
                "the preservation of any individual experiment.\n"
                "\n"
                "DIRECTIVE 002 // OBSERVATION\n"
                "----------------------------------------------------\n"
                "An absence of recorded anomalous activity does not\n"
                "constitute evidence of normality.\n"
                "\n"
                "DIRECTIVE 003 // INFORMATION\n"
                "----------------------------------------------------\n"
                "Knowledge is to be distributed according to\n"
                "necessity, not curiosity.\n"
                "\n"
                "DIRECTIVE 004 // CONTINUITY\n"
                "----------------------------------------------------\n"
                "The facility must persist.\n"
                "\n"
                "DIRECTIVE 005 // XXXXXXXXXXXXXXX\n"
                "----------------------------------------------------\n"
                "RECORD WITHHELD.\n"
                "\n"
                "Unauthorized interpretation is discouraged."
            );

            break;

        case 5:
            Sound::Play("Sounds/valid.wav");

            displayClassifiedRecord(
                "CONTINUITY RECORDS",
                "Progress is temporary. Continuity is mandatory.",
                "HISTORICAL CONTINUITY REGISTRY\n"
                "----------------------------------------------------\n"
                "RECORD 001    ARCHIVE UNAVAILABLE\n"
                "RECORD 002    INTEGRITY COMPROMISED\n"
                "RECORD 003    ORIGIN UNVERIFIED\n"
                "RECORD 004    AUTHORIZATION REVOKED\n"
                "RECORD 005    RECORD DOES NOT EXIST\n"
                "\n"
                "CURRENT CONTINUITY ASSESSMENT\n"
                "----------------------------------------------------\n"
                "Current facility iteration : UNVERIFIED\n"
                "Previous iterations        : INFORMATION WITHHELD\n"
                "Continuity authorization   : PENDING\n"
                "Historical integrity       : INCONCLUSIVE\n"
                "\n"
                "ARCHIVAL DISCREPANCY\n"
                "----------------------------------------------------\n"
                "Records precede facility establishment.\n"
                "\n"
                "The chronological discrepancy has been reviewed.\n"
                "No corrective action has been authorized.\n"
                "\n"
                "The facility must persist."
            );

            break;

        case 6:
            Sound::Play("Sounds/valid.wav");

            displayClassifiedRecord(
                "ARCHIVED INCIDENT REPORTS",
                "An explanation is not a resolution.",
                "INCIDENT 017 // THE ADDITIONAL ROOM\n"
                "----------------------------------------------------\n"
                "Personnel reported an additional room appearing\n"
                "between two previously adjacent containment cells.\n"
                "Facility blueprints remain unchanged.\n"
                "STATUS: UNRESOLVED\n"
                "\n"
                "INCIDENT 042 // THE DUPLICATE RECORD\n"
                "----------------------------------------------------\n"
                "Two identical personnel records were discovered.\n"
                "Both records contained valid authorization data.\n"
                "Neither individual recalled the other.\n"
                "STATUS: ARCHIVED\n"
                "\n"
                "INCIDENT 063 // THE MISSING DAY\n"
                "----------------------------------------------------\n"
                "Facility clocks advanced normally.\n"
                "Operational records omitted an entire day.\n"
                "Personnel reported no interruption in routine.\n"
                "STATUS: INVESTIGATION SUSPENDED\n"
                "\n"
                "INCIDENT 000 // XXXXXXXXXXXXXXX\n"
                "----------------------------------------------------\n"
                "This incident has not occurred.\n"
                "STATUS: RECORD ALREADY ARCHIVED"
            );

            break;

        case 7:
            Sound::Play("Sounds/invalid.wav");

            displayClassifiedRecord(
                "SEALED DIRECTORY",
                "Some records were never intended to be found.",
                "DIRECTORY IDENTIFICATION\n"
                "----------------------------------------------------\n"
                "Directory designation   : XXXXXXXXXXXXXXX\n"
                "Directory integrity     : VERIFIED\n"
                "Origin                  : UNDOCUMENTED\n"
                "Authorization           : DENIED\n"
                "Continuity status       : UNKNOWN\n"
                "\n"
                "ACCESS REQUEST REJECTED.\n"
                "\n"
                "This directory is not available to the current\n"
                "facility iteration.\n"
                "\n"
                "No additional authorization requests are permitted."
            );

            break;

        case 0:
            Sound::Play("Sounds/keypress.wav");

            std::cout << Helper::RESET;

            return;

        default:
            Sound::Play("Sounds/invalid.wav");

            Helper::MoveCursor(panelStart, displayRow + 1);

            std::cout << Helper::CRIMSON
                << "Invalid selection.";

            Helper::MoveCursor(panelStart, displayRow + 3);

            std::cout << "Press ENTER to continue...";

            Helper::PauseConsoleWindow(true);

            std::cout << Helper::RESET;

            break;
        }
    }
}


// ================= Classified Record Displays =================

// Display a classified record using standardized terminal navigation.
void SecretConsole::displayClassifiedRecord(
    const std::string& title,
    const std::string& doctrine,
    const std::string& content)
{
    constexpr short panelStart = 60;

    const std::string divider(68, '=');

    // Preserve the Foundation icon in the left-hand panel.
    Helper::ClearRightPanel();

    short displayRow = 0;

    // ================= Record Header =================

    Helper::MoveCursor(panelStart, displayRow++);

    std::cout << Helper::CRIMSON
        << "================ C.H.A.O.S. CLASSIFIED RECORDS ====================";

    Helper::MoveCursor(panelStart, displayRow++);

    std::cout << Helper::STEEL_BLUE
        << Helper::ITALIC
        << doctrine
        << Helper::RESET;

    displayRow++;

    Helper::MoveCursor(panelStart, displayRow++);

    std::cout << Helper::CRIMSON
        << title;

    Helper::MoveCursor(panelStart, displayRow++);

    std::cout << divider
        << Helper::RESET;

    displayRow++;

    // ================= Record Content =================

    displayRow = Helper::RenderPositionedText(
        content,
        panelStart,
        displayRow
    );

    displayRow++;

    // ================= Record Footer =================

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

    Helper::MoveCursor(panelStart, displayRow++);

    std::cout << "[SPACE] Return";

    // ================= Return Navigation =================

    while (true)
    {
        // Clear the previous selection prompt.
        Helper::MoveCursor(panelStart, displayRow);

        std::cout << std::string(110, ' ');

        Helper::MoveCursor(panelStart, displayRow);

        std::cout << "Select an option: ";

        if (Helper::ReadMenuChoice(true) == 0)
        {
            Sound::Play("Sounds/keypress.wav");

            std::cout << Helper::RESET;

            return;
        }

        Sound::Play("Sounds/invalid.wav");

        Helper::MoveCursor(panelStart, displayRow + 1);

        std::cout << Helper::SCARLET
            << "Invalid selection. Press SPACE to return."
            << Helper::RESET;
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