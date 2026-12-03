#include "outgoing-tokens.h"
#include "message-token.h"

void OutgoingTokens::created(int64_t chatId, int64_t temporaryId, const std::string &token)
{
    m_temporary[temporaryId] = Message{chatId, token};
}

void OutgoingTokens::sent(int64_t temporaryId, int64_t messageId)
{
    auto message = m_temporary.find(temporaryId);
    if (message == m_temporary.end())
        return;
    m_sent[messageId]  = message->second;
    m_named[messageId] = message->second;
    m_temporary.erase(message);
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

std::string OutgoingTokens::tokenFor(int64_t chatId, int64_t messageId) const
{
    auto named = m_named.find(messageId);
    if ((named != m_named.end()) && (named->second.chatId == chatId))
        return named->second.token;
    return messageToken(chatId, messageId);
}
