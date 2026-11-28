#pragma once

#include <string>
#include <vector>

class OutputLog
{
private:
    std::vector<std::string> messages;
    static constexpr std::size_t MAX_MESSAGES = 100;

public:
    void addMessage(const std::string& message);
    const std::vector<std::string>& getMessages() const;
    void clear();
};
