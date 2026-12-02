#ifndef _MESSAGE_TOKEN_H
#define _MESSAGE_TOKEN_H

#include <stdint.h>
#include <string>

// Telepathy message tokens for messages shown from Telegram.
//
// Format: "<chat_id>:<message_id>" for message content, and
// "<chat_id>:<message_id>:notice" for a notice about that message (one
// Telegram message can produce both). Ids are TDLib's decimal int64 values;
// chat ids of groups and channels are negative. Server message ids are stable
// across sessions and devices of the same account, so re-fetched history gets
// the same token. An empty string means "no token" (no message id known).
std::string messageToken(int64_t chatId, int64_t messageId);
std::string noticeToken(int64_t chatId, int64_t messageId);

// The chat and message a messageToken() names; false for any other string,
// notice tokens included.
bool parseMessageToken(const std::string &token, int64_t &chatId, int64_t &messageId);

#endif
