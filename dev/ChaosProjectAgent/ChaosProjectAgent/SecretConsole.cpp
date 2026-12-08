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

    bool secretConsoleRunning = true;

    while (secretConsoleRunning)
    {

        Helper::ClearConsoleWindow();

        std::cout << Helper::CRIMSON << "\n";
        std::cout << "\n=========================== anomaly//containment ==\n";
        std::cout << "===================================================\n";
        std::cout << "            C.H.A.O.S. INTERNAL TERMINAL              \n";
        std::cout << "                 RESTRICTED ACCESS                  \n";
        std::cout << "===================================================\n";

        std::cout << "\n";
        std::cout << "\n";
        std::cout << "  1. System Diagnostics\n";
        std::cout << "  2. Incoming Communications\n";
        std::cout << "  3. Message Archive\n";
        std::cout << "  4. Return to Facility\n";
        std::cout << "\n";
        std::cout << "---------------------------------------------------\n";
        std::cout << "WARNING: UNLISTED INTERFACE DETECTED\n";
        std::cout << "---------------------------------------------------\n";

        std::cout << "\nSelect an option: " << Helper::RESET;

        std::string input;

        if (!std::getline(std::cin, input))
        {
            secretConsoleRunning = false;
            break;
        }

        // Store the selected Secret Console option.
        int choice = -1;

        // Validate and convert the player's input.
        if (!Helper::TryParseInteger(input, choice))
        {
            choice = -1;
        }

        switch (choice)
        {
        case 1:
            // Play restricted terminal confirmation audio.
            Sound::Play("Sounds/valid.wav");

            std::cout << Helper::CRIMSON << "\nSYSTEM DIAGNOSTICS\n";
            std::cout << "----------------------------------\n";
            std::cout << "Facility connection: ACTIVE\n";
            std::cout << "Archive connection: ACTIVE\n";
            std::cout << "Security protocols: ACTIVE\n";
            std::cout << "Unresolved discrepancy: 1\n";
            std::cout << "Terminal status: OPERATIONAL\n" << Helper::RESET;

            Helper::PauseConsoleWindow();
            break;

        case 2:
            // Check whether any unread transmissions are available.
            if (messageDatabase.hasUnreadMessages())
            {
                Sound::Play("Sounds/valid.wav");

                displayMessages(true);
            }
            else
            {
                Sound::Play("Sounds/invalid.wav");

                std::cout << Helper::CRIMSON
                    << "\nERROR: NO NEW COMMUNICATIONS AVAILABLE.\n"
                    << Helper::RESET;

                Helper::PauseConsoleWindow();
            }
            break;

        case 3:
            // Delegate archive availability validation to the message viewer.
            displayMessages(false);
            break;

        case 4:
            // Return to the facility interface.
            // Game::processMenuAction handles restoration audio.
            secretConsoleRunning = false;

            std::cout << Helper::CRIMSON
                << "\nReturning to facility interface...\n"
                << Helper::RESET;
            break;

        default:
            // Play restricted terminal rejection audio.
            Sound::Play("Sounds/invalid.wav");

            std::cout << Helper::CRIMSON
                << "\nInvalid selection.\n"
                << Helper::RESET;

            Helper::PauseConsoleWindow();
            break;
        }
    }
}

// ================= Communication Displays ===================

// Display unread transmissions or previously read messages.
void SecretConsole::displayMessages(bool showUnreadMessages)
{
    bool inboxRunning = true;
    // Track whether the message archive is being opened.
    bool initialDisplay = true;

    while (inboxRunning)
    {
        if (showUnreadMessages)
        {
            std::cout << Helper::CRIMSON << "\nINCOMING TRANSMISSIONS\n" << Helper::RESET;
        }
        else
        {
            std::cout << Helper::CRIMSON << "\nAX000 MESSAGE ARCHIVE\n" << Helper::RESET;
        }

        std::cout << Helper::CRIMSON << "========================================\n" << Helper::RESET;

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

            // Incoming section displays unread messages.
            if (showUnreadMessages && message.getHasBeenRead())
            {
                continue;
            }

            // Archive displays previously read messages.
            if (!showUnreadMessages && !message.getHasBeenRead())
            {
                continue;
            }

            matchingMessagesFound = true;

            // Display the transmission using the sender's signature color.
            if (message.getSenderID() == "AX000")
            {
                std::cout << Helper::TANGERINE;
            }
            else if (message.getSenderID() == "AX008")
            {
                std::cout << Helper::VIOLET;
            }

            std::cout << "\n[" << message.getMessageID()
                << "] " << message.getSenderID()
                << " // TRANSMISSION "
                << message.getMessageID()
                << Helper::RESET << "\n";
        }

        if (!matchingMessagesFound)
        {
            if (showUnreadMessages)
            {
                std::cout << Helper::CRIMSON
                    << "\nNo unread transmissions.\n"
                    << Helper::RESET;
            }
            else
            {
                // Reject access to an empty message archive.
                Sound::Play("Sounds/invalid.wav");

                std::cout << Helper::CRIMSON
                    << "\nNo messages have been archived.\n"
                    << Helper::RESET;
            }

            Helper::PauseConsoleWindow();
            return;
        }

        // Confirm successful initial archive access.
        if (initialDisplay && !showUnreadMessages)
        {
            Sound::Play("Sounds/valid.wav");
        }

        // Prevent repeated confirmation during list refreshes.
        initialDisplay = false;

        std::cout << Helper::CRIMSON << "\n\n[0] Return\n" << Helper::RESET;
        std::cout << Helper::CRIMSON << "\nSelect a message: " << Helper::RESET;

        std::string input;

        // Return safely if the input stream is no longer available.
        if (!std::getline(std::cin, input))
        {
            return;
        }

        // Store the selected message identifier.
        int messageID = -1;

        // Validate and convert the selected message identifier.
        if (!Helper::TryParseInteger(input, messageID))
        {
            messageID = -1;
        }

        if (messageID == 0)
        {
            Sound::Play("Sounds/valid.wav");

            inboxRunning = false;
            continue;
        }

        // Retrieve the selected transmission.
        AX000Message* message =
            messageDatabase.getMessageByID(messageID);

        if (message == nullptr ||
            !message->getIsDelivered() ||
            (showUnreadMessages && message->getHasBeenRead()) ||
            (!showUnreadMessages && !message->getHasBeenRead()))
        {
            Sound::Play("Sounds/invalid.wav");

            std::cout << Helper::CRIMSON
                << "\nInvalid or unavailable message.\n"
                << Helper::RESET;

            Helper::PauseConsoleWindow();
            continue;
        }

        // Play the transmission access sound.
        Sound::Play("Sounds/opendisplay.wav");

        // Display the complete transmission using the sender's identity.
        if (message->getSenderID() == "AX000")
        {
            std::cout << Helper::TANGERINE;
        }
        else if (message->getSenderID() == "AX008")
        {
            std::cout << Helper::VIOLET;
        }

        std::cout << Helper::CRIMSON << "\n" << message->getSenderID()
            << " // TRANSMISSION " << Helper::RESET
            << message->getMessageID() << "\n";

        std::cout << Helper::CRIMSON << "========================================\n" << Helper::RESET;
        std::cout << message->getMessageText() << "\n";
        std::cout << Helper::CRIMSON << "========================================\n" << Helper::RESET;

        // Only incoming transmissions become read when opened.
        if (showUnreadMessages)
        {
            message->markAsRead();

            std::cout << Helper::CRIMSON << "\nTransmission marked as read.\n" << Helper::RESET;
        }

        Helper::PauseConsoleWindow();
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