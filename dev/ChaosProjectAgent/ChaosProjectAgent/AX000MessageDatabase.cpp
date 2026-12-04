// ============================================================
// AX000MessageDatabase.cpp
// Purpose: Implements AX000 message storage and retrieval.
// ============================================================

#include "AX000MessageDatabase.h"

// Constructor.
AX000MessageDatabase::AX000MessageDatabase()
{
    // Initialize the first AX000 transmissions.
    addMessage(AX000Message(
        1,
        "AX000",
        "You have been making progress. I have been observing."
    ));

    addMessage(AX000Message(
        2,
        "AX000",
        "The facility is not as empty as its personnel records suggest."
    ));

    addMessage(AX000Message(
        3,
        "AX000",
        "Your latest discovery has attracted my attention."
    ));

    addMessage(AX000Message(
        4,
        "AX008",
        "You found me... It was in the cards.\n\n\n\n\n\n\nThe door is open now."
    ));
}

// Add a new transmission.
void AX000MessageDatabase::addMessage(const AX000Message& message)
{
    // Prevent duplicate message IDs.
    if (getMessageByID(message.getMessageID()) != nullptr)
    {
        return;
    }

    messages.push_back(message);
}

// Deliver a message when its unlock condition is met.
void AX000MessageDatabase::deliverMessage(int messageID)
{
    // Find the requested message.
    AX000Message* message = getMessageByID(messageID);

    // Stop if the message does not exist.
    if (message == nullptr)
    {
        return;
    }

    // Mark the message as delivered.
    message->markAsDelivered();
}

// Retrieve all stored messages.
const std::vector<AX000Message>&
AX000MessageDatabase::getMessages() const
{
    return messages;
}

// Retrieve a specific message by ID.
AX000Message* AX000MessageDatabase::getMessageByID(int messageID)
{
    for (AX000Message& message : messages)
    {
        if (message.getMessageID() == messageID)
        {
            return &message;
        }
    }

    return nullptr;
}

// Count delivered messages that have not been read.
int AX000MessageDatabase::getUnreadMessageCount() const
{
    int unreadCount = 0;

    for (const AX000Message& message : messages)
    {
        // Only count messages that have arrived and remain unread.
        if (message.getIsDelivered() &&
            !message.getHasBeenRead())
        {
            unreadCount++;
        }
    }

    return unreadCount;
}

// Check whether unread transmissions exist.
bool AX000MessageDatabase::hasUnreadMessages() const
{
    return getUnreadMessageCount() > 0;
}

// Retrieve the most recently delivered message.
const AX000Message*
AX000MessageDatabase::getLatestDeliveredMessage() const
{
    // Search messages from newest to oldest.
    for (auto message = messages.rbegin();
        message != messages.rend();
        ++message)
    {
        // Return the first message that has been delivered.
        if (message->getIsDelivered())
        {
            return &(*message);
        }
    }

    // No messages have been delivered.
    return nullptr;
}