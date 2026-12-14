#ifndef _CHAT_LINES_H
#define _CHAT_LINES_H

#include <stdint.h>
#include <ctime>
#include <map>
#include <set>
#include <string>
#include <vector>

// The token of a line about a reaction to a message: "<chat_id>:<message_id>:
// reaction:<shown at>.<index>", unique per line shown (see message-token.h).
// Empty without a message id.
std::string reactionToken(int64_t chatId, int64_t messageId, time_t shownAt, unsigned index);

// Lines shown in a chat that are no Telegram message, such as reactions.
// Telegram's read state names messages and reactions to ours only, so the UI
// hears such a line read once neither is left unread in the chat.
class ChatLines {
public:
    // The chat as Telegram gave it: whether its messages, and the reactions to
    // ours, were all read then.
    void loaded(int64_t chatId, bool messagesRead, bool reactionsRead);
    // A line with this token was shown in the chat.
    void shown(int64_t chatId, const std::string &token);
    // The tokens the UI hears as read when the chat was read up to a message:
    // the message's, then, if nothing is left unread, the newest line shown
    // since the chat was last all read.
    std::vector<std::string> readUpTo(int64_t chatId, int64_t lastReadId, bool allRead);
    // The tokens the UI hears as read when the reactions to our messages in the
    // chat were seen, all of them or not.
    std::vector<std::string> reactionsRead(int64_t chatId, bool allRead);

private:
    void readNewestLine(int64_t chatId, std::vector<std::string> &tokens);

    std::map<int64_t, std::string> m_newest; // by chat ID, until all read
    std::set<int64_t> m_unreadMessages;      // chat IDs
    std::set<int64_t> m_unreadReactions;     // chat IDs
};

#endif
