#include "outgoing-tokens.h"
#include "message-token.h"

void OutgoingTokens::created(int64_t chatId, int64_t temporaryId, const std::string &token)
{
    m_temporary[temporaryId] = Message{chatId, token};
}

std::string OutgoingTokens::sent(int64_t temporaryId, int64_t messageId)
{
    auto message = m_temporary.find(temporaryId);
    if (message == m_temporary.end())
        return std::string();
    const std::string token = message->second.token;
    m_sent[messageId]  = message->second;
    m_named[messageId] = message->second;
    m_temporary.erase(message);
    return token;
}

void OutgoingTokens::renamed(int64_t messageId)
{
    auto named = m_named.find(messageId);
    if (named == m_named.end())
        return;
    const std::string token = messageToken(named->second.chatId, messageId);
    auto unread = m_sent.find(messageId);
    if (unread != m_sent.end())
        unread->second.token = token;
    m_named.erase(named);
}

std::vector<std::string> OutgoingTokens::readUpTo(int64_t chatId, int64_t lastReadId)
{
    std::vector<std::string> tokens;
    for (auto it = m_sent.begin(); (it != m_sent.end()) && (it->first <= lastReadId);) {
        if (it->second.chatId == chatId) {
            tokens.push_back(it->second.token);
            it = m_sent.erase(it);
        } else
            ++it;
    }
    return tokens;
}

bool OutgoingTokens::messageFor(const std::string &token, int64_t &chatId, int64_t &messageId) const
{
    for (const auto &named : m_named)
        if (named.second.token == token) {
            chatId    = named.second.chatId;
            messageId = named.first;
            return true;
        }
    return parseMessageToken(token, chatId, messageId);
}

std::string OutgoingTokens::tokenFor(int64_t chatId, int64_t messageId) const
{
    auto named = m_named.find(messageId);
    if ((named != m_named.end()) && (named->second.chatId == chatId))
        return named->second.token;
    return messageToken(chatId, messageId);
}
