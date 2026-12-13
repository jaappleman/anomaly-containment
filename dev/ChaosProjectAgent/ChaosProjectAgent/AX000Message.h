#pragma once

#include <string>

// ============================================================
// AX000Message.h
// Purpose: Defines an individual communication transmission,
//          including its sender, message text, and read status.
// ============================================================

class AX000Message
{
private:
    int messageID;
    std::string senderID;
    std::string messageText;
    bool hasBeenRead;
    bool isDelivered;

public:
    // Initialize a communication with its sender and message.
    AX000Message(
        int id,
        const std::string& sender,
        const std::string& text);

    int getMessageID() const;
    std::string getSenderID() const;
    std::string getMessageText() const;

    bool getHasBeenRead() const;
    void markAsRead();

    bool getIsDelivered() const;
    void markAsDelivered();

    // Restore the saved delivery and read states.
    bool restoreMessageState(
        bool saved_is_delivered,
        bool saved_has_been_read
    );
};