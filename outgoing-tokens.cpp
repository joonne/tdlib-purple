#include "outgoing-tokens.h"

void OutgoingTokens::created(int64_t chatId, int64_t temporaryId, const std::string &token)
{
    m_temporary[temporaryId] = Message{chatId, token};
}

void OutgoingTokens::sent(int64_t temporaryId, int64_t messageId)
{
    auto message = m_temporary.find(temporaryId);
    if (message == m_temporary.end())
        return;
    m_sent[messageId] = message->second;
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
