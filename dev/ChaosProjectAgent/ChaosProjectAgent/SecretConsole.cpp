// ============================================================
// SecretConsole.cpp
// Purpose: Implements restricted terminal access, anomaly
//          communications, and transmission management.
// ============================================================

// ======================== Includes ==========================

#include "SecretConsole.h"
#include "Helper.h"
#include "Sound.h"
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

    // Clear the facility interface before displaying the restricted splash screen.
    Helper::ClearConsoleWindow();

    // Display the C.H.A.O.S. Foundation splash screen.
    Helper::MoveCursor(0, 0);

    std::cout << Helper::CRIMSON;

    Helper::ChaosFoundation();

    std::cout << Helper::CRIMSON
        << "\n\nPress any key to access the restricted terminal...";

    // Wait for a single keypress without requiring ENTER.
    _getch();

    // Clear the splash screen before loading the terminal.
    Helper::ClearConsoleWindow();

    // Display the persistent C.H.A.O.S. icon in the left-hand panel.
    Helper::MoveCursor(0, 0);

    std::cout << Helper::CRIMSON;

    Helper::ChaosIcon();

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

    // Track whether the archive is being opened for the first time.
    bool initialDisplay = true;

    // Store validation feedback between menu refreshes.
    bool invalidSelection = false;

    while (true)
    {
        // Clear only the right panel to preserve the C.H.A.O.S. icon.
        Helper::ClearRightPanel();

        short displayRow = 0;

        // Display the appropriate communications heading.
        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::CRIMSON
            << "===========================================";

        if (showUnreadMessages)
        {
            std::cout << " INCOMING TRANSMISSIONS ";
        }
        else
        {
            std::cout << " MESSAGE ARCHIVE ";
        }

        std::cout << "====";

        // Leave spacing beneath the heading.
        displayRow++;

        // Retrieve all stored transmissions.
        const std::vector<AX000Message>& messages =
            messageDatabase.getMessages();

        bool matchingMessagesFound = false;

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

            matchingMessagesFound = true;

            Helper::MoveCursor(panelStart, displayRow++);

            // Apply the sender's signature color.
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

            // Display the transmission entry.
            std::cout << "[" << message.getMessageID()
                << "] " << message.getSenderID()
                << " // TRANSMISSION "
                << message.getMessageID()
                << Helper::CRIMSON;
        }

        // Display the appropriate empty-state message.
        if (!matchingMessagesFound)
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
            matchingMessagesFound)
        {
            Sound::Play("Sounds/valid.wav");
        }

        initialDisplay = false;

        // Leave spacing before navigation.
        displayRow++;

        // Display return navigation.
        Helper::MoveCursor(panelStart, displayRow++);
        std::cout << "[SPACE] Return";

        // Display the restricted terminal divider.
        Helper::MoveCursor(panelStart, displayRow++);
        std::cout << "====================================================================";

        // Display persistent validation feedback.
        if (invalidSelection)
        {
            Helper::MoveCursor(panelStart, displayRow++);
            std::cout << "Invalid or unavailable message.";
        }

        // Request a transmission ID.
        Helper::MoveCursor(panelStart, displayRow++);
        std::cout << "Select a message: ";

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

        // Clear the message list while preserving the C.H.A.O.S. icon.
        Helper::ClearRightPanel();

        displayRow = 0;

        // Apply the sender's signature color.
        if (message->getSenderID() == "AX000")
        {
            std::cout << Helper::TANGERINE;
        }
        else if (message->getSenderID() == "AX008")
        {
            std::cout << Helper::VIOLET;
        }
        else
        {
            std::cout << Helper::CRIMSON;
        }

        // Display the transmission heading.
        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << message->getSenderID()
            << " // TRANSMISSION "
            << message->getMessageID();

        // Display the restricted terminal divider.
        Helper::MoveCursor(panelStart, displayRow++);

        std::cout << Helper::CRIMSON
            << "====================================================================";

        displayRow++;

        // Restore the sender's signature color for the message body.
        if (message->getSenderID() == "AX000")
        {
            std::cout << Helper::TANGERINE;
        }
        else if (message->getSenderID() == "AX008")
        {
            std::cout << Helper::VIOLET;
        }
        else
        {
            std::cout << Helper::CRIMSON;
        }

        // Render the transmission within the right-hand panel.
        displayRow = Helper::RenderPositionedText(
            message->getMessageText(),
            panelStart,
            displayRow
        );

        // Restore the restricted terminal color scheme.
        std::cout << Helper::CRIMSON;

        displayRow++;

        // Display the closing transmission divider.
        Helper::MoveCursor(panelStart, displayRow++);
        std::cout << "====================================================================";

        // Mark incoming transmissions as read when opened.
        if (showUnreadMessages)
        {
            message->markAsRead();

            Helper::MoveCursor(panelStart, displayRow++);
            std::cout << "Transmission marked as read.";
        }

        displayRow++;

        // Display return navigation.
        Helper::MoveCursor(panelStart, displayRow++);
        std::cout << "[SPACE] Return";

        Helper::MoveCursor(panelStart, displayRow++);
        std::cout << "====================================================================";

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
            std::cout << "Invalid selection. Press SPACE to return.";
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
void SecretConsole::processDailyCommunications(int currentDay)
{
    // Deliver the first AX000 transmission on Day 2 or later,
    // provided the Secret Console has been accessed.
    if (currentDay >= 2 && hasBeenAccessed())
    {
        // Avoid attempting to deliver an already delivered message.
        AX000Message* firstMessage =
            messageDatabase.getMessageByID(1);

        if (firstMessage != nullptr &&
            !firstMessage->getIsDelivered())
        {
            messageDatabase.deliverMessage(1);
        }
    }

    // Retrieve the first transmission.
    AX000Message* firstMessage =
        messageDatabase.getMessageByID(1);

    // Deliver the second transmission on Day 5 or later,
    // but only after the first transmission has been read.
    if (currentDay >= 5 &&
        hasBeenAccessed() &&
        firstMessage != nullptr &&
        firstMessage->getIsDelivered() &&
        firstMessage->getHasBeenRead())
    {
        AX000Message* secondMessage =
            messageDatabase.getMessageByID(2);

        if (secondMessage != nullptr &&
            !secondMessage->getIsDelivered())
        {
            messageDatabase.deliverMessage(2);
        }
    }
}