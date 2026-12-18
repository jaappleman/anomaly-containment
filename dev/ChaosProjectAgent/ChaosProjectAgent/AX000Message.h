#pragma once

// ============================================================
// AX000Message.h
// Purpose: Defines an individual anomaly communication,
//          including its sender, title, message text,
//          delivery status, and read status.
// ============================================================

#include <string>

class AX000Message
{
private:
    int messageID;
    std::string senderID;
    std::string messageTitle;
    std::string messageText;
    bool hasBeenRead;
    bool isDelivered;

public:
    // Initialize a communication without a specified title.
    AX000Message(
        int id,
        const std::string& sender,
        const std::string& text
    );

    // Initialize a titled communication transmission.
    AX000Message(
        int id,
        const std::string& sender,
        const std::string& title,
        const std::string& text
    );

    int getMessageID() const;
    std::string getSenderID() const;
    std::string getMessageTitle() const;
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