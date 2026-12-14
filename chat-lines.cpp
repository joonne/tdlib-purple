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

static void markUnread(std::set<int64_t> &unread, int64_t chatId, bool allRead)
{
    if (allRead)
        unread.erase(chatId);
    else
        unread.insert(chatId);
}

void ChatLines::loaded(int64_t chatId, bool messagesRead, bool reactionsRead)
{
    markUnread(m_unreadMessages, chatId, messagesRead);
    markUnread(m_unreadReactions, chatId, reactionsRead);
}

std::vector<std::string> ChatLines::readUpTo(int64_t chatId, int64_t lastReadId, bool allRead)
{
    std::vector<std::string> tokens;
    std::string message = messageToken(chatId, lastReadId);
    if (!message.empty())
        tokens.push_back(message);
    markUnread(m_unreadMessages, chatId, allRead);
    readNewestLine(chatId, tokens);
    return tokens;
}

std::vector<std::string> ChatLines::reactionsRead(int64_t chatId, bool allRead)
{
    std::vector<std::string> tokens;
    markUnread(m_unreadReactions, chatId, allRead);
    readNewestLine(chatId, tokens);
    return tokens;
}

// The newest line is read once nothing in the chat is left unread: reading it
// reads everything before it too.
void ChatLines::readNewestLine(int64_t chatId, std::vector<std::string> &tokens)
{
    auto line = m_newest.find(chatId);
    if (m_unreadMessages.count(chatId) || m_unreadReactions.count(chatId) || (line == m_newest.end()))
        return;
    tokens.push_back(line->second);
    m_newest.erase(line);
}
