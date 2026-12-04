#pragma once

// ============================================================
// AX000MessageDatabase.h
// Purpose: Stores and manages messages transmitted by AX000.
// ============================================================

#include <vector>
#include "AX000Message.h"

class AX000MessageDatabase
{
private:
    // Stores all AX000 messages.
    std::vector<AX000Message> messages;

public:
    // Constructor.
    AX000MessageDatabase();

    // Add a new transmission.
    void addMessage(const AX000Message& message);

    // Deliver a message when its unlock condition is met.
    void deliverMessage(int messageID);

    // Retrieve all stored messages.
    const std::vector<AX000Message>& getMessages() const;

    // Retrieve a specific message by ID.
    AX000Message* getMessageByID(int messageID);

    // Count unread transmissions.
    int getUnreadMessageCount() const;

    // Check whether unread transmissions exist.
    bool hasUnreadMessages() const;

    // Retrieve the most recently delivered message.
    const AX000Message* getLatestDeliveredMessage() const;
};