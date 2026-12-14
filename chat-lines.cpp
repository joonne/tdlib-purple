#include "chat-lines.h"
#include "message-token.h"

std::string reactionToken(int64_t chatId, int64_t messageId, time_t shownAt, unsigned index)
{
    std::string token = messageToken(chatId, messageId);
    if (token.empty())
        return token;
    return token + ":reaction:" + std::to_string(int64_t(shownAt)) + "." + std::to_string(index);
}

void ChatLines::shown(int64_t chatId, const std::string &token)
{
    if (!token.empty())
        m_newest[chatId] = token;
}

std::vector<std::string> ChatLines::readUpTo(int64_t chatId, int64_t lastReadId, bool allRead)
{
    std::vector<std::string> tokens;
    std::string message = messageToken(chatId, lastReadId);
    if (!message.empty())
        tokens.push_back(message);
    auto line = m_newest.find(chatId);
    if (allRead && (line != m_newest.end())) {
        tokens.push_back(line->second);
        m_newest.erase(line);
    }
    return tokens;
}
