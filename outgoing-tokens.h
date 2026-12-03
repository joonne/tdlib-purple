#ifndef _OUTGOING_TOKENS_H
#define _OUTGOING_TOKENS_H

#include <stdint.h>
#include <map>
#include <string>
#include <vector>

// A UI's tokens for the messages we send (telepathy-haze's "outgoing-token"
// signal), followed from the temporary to Telegram's final message ID, so
// that the UI hears when the peer has read them.
class OutgoingTokens {
public:
    // Sending the message with this token created a temporary message.
    void created(int64_t chatId, int64_t temporaryId, const std::string &token);
    // The temporary message was sent as the message with this final ID.
    void sent(int64_t temporaryId, int64_t messageId);
    // The tokens of our sent messages in the chat up to the last one the peer
    // read, each once.
    std::vector<std::string> readUpTo(int64_t chatId, int64_t lastReadId);
    // The token the UI knows the message by: its own for a message it sent,
    // the Telegram message-token otherwise.
    std::string tokenFor(int64_t chatId, int64_t messageId) const;

private:
    struct Message {
        int64_t     chatId;
        std::string token;
    };
    std::map<int64_t, Message>      m_temporary; // by temporary message ID
    std::map<int64_t, Message>      m_sent;      // by final message ID, until read
    std::map<int64_t, Message>      m_named;     // by final message ID
};

#endif
