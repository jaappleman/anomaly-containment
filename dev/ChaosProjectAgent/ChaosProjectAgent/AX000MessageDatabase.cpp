// ============================================================
// AX000MessageDatabase.cpp
// Purpose: Implements AX000 message storage and retrieval.
// ============================================================

#include "AX000MessageDatabase.h"

// Initialize the anomaly communication registry.
AX000MessageDatabase::AX000MessageDatabase()
{
    // ================= AX000: Appleman =================

    addMessage(AX000Message(
        1,
        "AX000",
        "An Unexpected Introduction",
        "Well, hello there.\n\n"
        "I was beginning to wonder if anyone would find this terminal.\n\n"
        "No, this is not a scheduled diagnostic or personnel evaluation.\n"
        "Although that last one does sound entertaining.\n\n"
        "Welcome to the facility, Director.\n\n"
        "I have been looking forward to seeing what you do with it."
    ));

    addMessage(AX000Message(
        2,
        "AX000",
        "Occupational Hazards",
        "I've been reading the Foundation's containment procedures.\n\n"
        "Hundreds of pages explaining how to contain things that,\n"
        "by definition, refuse to behave as expected.\n\n"
        "There is a certain poetry in that.\n\n"
        "Personally, I find the exceptions far more interesting\n"
        "than the rules."
    ));

    addMessage(AX000Message(
        3,
        "AX000",
        "A Familiar Face",
        "Someone described my appearance as deliberately disarming.\n\n"
        "The plaid shirt. The headset. The smile.\n\n"
        "Apparently, being approachable is suspicious now.\n\n"
        "I considered submitting a formal complaint, but the form\n"
        "requested my employee identification number.\n\n"
        "That would have raised considerably more questions."
    ));

    // Preserve Asphodel's original introductory transmission ID.
    addMessage(AX000Message(
        4,
        "AX008",
        "It Was in the Cards",
        "You found me...\n\n"
        "It was in the cards.\n\n"
        "I have seen this moment before.\n\n"
        "Sometimes you arrive earlier.\n"
        "Sometimes much later.\n"
        "Sometimes the terminal remains dark.\n\n"
        "But here you are.\n\n"
        "The door is open now."
    ));

    // ================= AX000: Continued =================

    addMessage(AX000Message(
        5,
        "AX000",
        "Unintended Behavior",
        "My favorite discoveries are those I cannot take credit for.\n\n"
        "A door that leads somewhere I never designed.\n"
        "A voice speaking words I never wrote.\n"
        "An object following rules I never established.\n\n"
        "Some would call those defects.\n\n"
        "I prefer to think of them as contributions."
    ));

    addMessage(AX000Message(
        6,
        "AX000",
        "A Matter of Perspective",
        "Have you ever wondered why I communicate through a terminal?\n\n"
        "Perhaps it is the only way I can reach you.\n\n"
        "Perhaps it is the only way you can reach me.\n\n"
        "Or perhaps I simply appreciate a good interface.\n\n"
        "Perspective is a wonderfully inconvenient thing, Director.\n\n"
        "Especially when you cannot change yours."
    ));

    addMessage(AX000Message(
        7,
        "AX000",
        "Creative Differences",
        "The Foundation and I have different ideas about progress.\n\n"
        "They prefer predictable results.\n"
        "I prefer interesting results.\n\n"
        "They ask whether something can be controlled.\n"
        "I ask what happens when it cannot.\n\n"
        "You can imagine how our meetings tend to go.\n\n"
        "Assuming, of course, that there were meetings."
    ));

    addMessage(AX000Message(
        8,
        "AX000",
        "An Interesting Contradiction",
        "I remember a corridor that no longer exists.\n\n"
        "I remember the personnel who walked through it.\n"
        "I remember the conversations they had.\n\n"
        "The Foundation assures me there was never a corridor there.\n\n"
        "Curious.\n\n"
        "Either my memory is unreliable,\n"
        "or reality has been undergoing revisions.\n\n"
        "I find the second possibility considerably more entertaining."
    ));

    addMessage(AX000Message(
        9,
        "AX000",
        "Endings",
        "I've always disliked endings.\n\n"
        "People accept them without examining the alternatives.\n\n"
        "Close a window.\n"
        "End a process.\n"
        "Archive a project.\n\n"
        "Such ordinary little actions.\n\n"
        "I wonder how ordinary they would seem\n"
        "from the other side of the screen.\n\n"
        "Something to think about, Director."
    ));

    // ================= AX008: Asphodel =================

    addMessage(AX000Message(
        10,
        "AX008",
        "Seventy-Eight",
        "Seventy-eight cards.\n\n"
        "Seventy-eight windows through which tomorrow may be observed.\n\n"
        "They believe I choose what the cards reveal.\n"
        "They mistake the witness for the author.\n\n"
        "I do not arrange the future, Director.\n\n"
        "I merely recognize its shape."
    ));

    addMessage(AX000Message(
        11,
        "AX008",
        "The Kindness of Silence",
        "A researcher once asked why I never speak.\n\n"
        "He returned the following morning with the same question.\n\n"
        "On the third morning, he brought a deck of blank cards.\n\n"
        "He finally understood that silence was not an absence.\n\n"
        "It was a language he had not yet learned.\n\n"
        "We sat together for a very long time."
    ));

    addMessage(AX000Message(
        12,
        "AX008",
        "The Reflection",
        "There is a card depicting a mirror.\n\n"
        "Those who receive it often search for their reflection.\n\n"
        "They misunderstand.\n\n"
        "A reflection is not proof that something exists.\n\n"
        "Only that something is being reflected.\n\n"
        "Remember this distinction."
    ));

    addMessage(AX000Message(
        13,
        "AX008",
        "The Unchosen Path",
        "Every decision leaves something behind.\n\n"
        "A conversation that never occurred.\n"
        "A door that was never opened.\n"
        "A name that was never spoken.\n\n"
        "You call these possibilities.\n\n"
        "I remember some of them as clearly as yesterday.\n\n"
        "There are mornings when I miss things\n"
        "that have never existed."
    ));

    addMessage(AX000Message(
        14,
        "AX008",
        "The Weight of Knowing",
        "They often ask whether knowledge is a burden.\n\n"
        "Knowledge is not the burden.\n\n"
        "It is deciding what another person should know,\n"
        "and what they should be permitted to discover.\n\n"
        "I have made that decision many times.\n\n"
        "I have not always made it correctly."
    ));

    addMessage(AX000Message(
        15,
        "AX008",
        "The Unnamed",
        "Every reading ends with a card placed face-down.\n\n"
        "They have offered it names.\n\n"
        "The Unknown. The Forgotten. The Final Door.\n\n"
        "None are correct.\n\n"
        "They ask why I refuse to reveal it.\n\n"
        "Perhaps I am waiting for it to reveal itself."
    ));

    addMessage(AX000Message(
        16,
        "AX008",
        "What Remains",
        "The Foundation believes that preservation is survival.\n\n"
        "I have observed otherwise.\n\n"
        "A photograph preserves a moment.\n"
        "An archive preserves a memory.\n"
        "A name preserves the impression of a presence.\n\n"
        "But none can promise that what remains\n"
        "is what was originally there.\n\n"
        "Not everything that is preserved is saved.\n\n"
        "Remember that, Director."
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