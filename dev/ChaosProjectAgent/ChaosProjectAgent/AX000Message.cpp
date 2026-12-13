// ============================================================
// AX000Message.cpp
// Purpose: Implements individual AX000 message behavior.
// ============================================================

#include "AX000Message.h"

// Initialize a communication message.
AX000Message::AX000Message(
    int id,
    const std::string& sender,
    const std::string& text)
    : messageID(id),
    senderID(sender),
    messageText(text),
    hasBeenRead(false),
    isDelivered(false)
{
}

// Retrieve the message ID.
int AX000Message::getMessageID() const
{
    return messageID;
}

// Return the ID of the communication's sender.
std::string AX000Message::getSenderID() const
{
    return senderID;
}

// Retrieve the message text.
std::string AX000Message::getMessageText() const
{
    return messageText;
}

// Retrieve the message read status.
bool AX000Message::getHasBeenRead() const
{
    return hasBeenRead;
}

// Retrieve the delivery status.
bool AX000Message::getIsDelivered() const
{
    return isDelivered;
}

// Mark this message as read.
void AX000Message::markAsRead()
{
    hasBeenRead = true;
}

// Mark the message as delivered.
void AX000Message::markAsDelivered()
{
    isDelivered = true;
}

// Restore the saved communication state.
bool AX000Message::restoreMessageState(
    bool saved_is_delivered,
    bool saved_has_been_read)
{
    // An undelivered transmission cannot have been read.
    if (saved_has_been_read && !saved_is_delivered)
    {
        return false;
    }

    // Restore the validated communication state.
    isDelivered = saved_is_delivered;
    hasBeenRead = saved_has_been_read;

    return true;
}


