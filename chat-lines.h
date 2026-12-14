#ifndef _CHAT_LINES_H
#define _CHAT_LINES_H

#include <stdint.h>
#include <ctime>
#include <map>
#include <string>
#include <vector>

// The token of a line about a reaction to a message: "<chat_id>:<message_id>:
// reaction:<shown at>.<index>", unique per line shown (see message-token.h).
// Empty without a message id.
std::string reactionToken(int64_t chatId, int64_t messageId, time_t shownAt, unsigned index);

// Lines shown in a chat that are no Telegram message, such as reactions.
// Telegram's read state names messages only, so the UI hears such a line read
// with the chat once nothing in it is left unread.
class ChatLines {
public:
    // A line with this token was shown in the chat.
    void shown(int64_t chatId, const std::string &token);
    // The tokens the UI hears as read when the chat was read up to a message:
    // the message's, then, if nothing is left unread, the newest line shown
    // since the chat was last all read.
    std::vector<std::string> readUpTo(int64_t chatId, int64_t lastReadId, bool allRead);

private:
    std::map<int64_t, std::string> m_newest; // by chat ID, until all read
};

#endif
