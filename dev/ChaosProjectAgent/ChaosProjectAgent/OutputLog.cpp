#include "OutputLog.h"

// Add a message and maintain the maximum history size.
void OutputLog::addMessage(const std::string& message)
{
    messages.push_back(message);

    if (messages.size() > MAX_MESSAGES)
    {
        messages.erase(messages.begin());
    }
}

// Return the stored messages without allowing modification.
const std::vector<std::string>& OutputLog::getMessages() const
{
    return messages;
}

// Clear the entire message history.
void OutputLog::clear()
{
    messages.clear();
}