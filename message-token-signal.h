#ifndef _MESSAGE_TOKEN_SIGNAL_H
#define _MESSAGE_TOKEN_SIGNAL_H

#include <purple.h>
#include <string>

// "message-token" signal on the plugin handle, for UIs such as telepathy-haze
// that need a stable id per shown message (libpurple 2.x has no such field).
//
//   void (PurpleAccount *account, const char *token)
//
// Emitted with a token right before a message for that account is written to
// a conversation (purple_conv_im_write / serv_got_im), and with NULL right
// after. A UI keeps the last token per account and attaches it in its
// write_im/write_conv op. Everything runs synchronously on the libpurple main
// loop, so writes cannot interleave, and the token is keyed by account rather
// than by conversation, which may not exist yet before serv_got_im.
//
// "message-reply-to", alike, for a message that replies to another:
//
//   void (PurpleAccount *account, const char *token, const char *sender, const char *text)
//
// Emitted with the message-token of the replied message, its sender's buddy
// name (empty for ours) and the text the reply quotes right before the reply
// is written, inside its "message-token", and with NULLs right after. A UI
// that links replies to what they reply to attaches it in write_im/write_conv.
//
// "ui-shows-replies", asked before a reply's text is made:
//
//   gboolean (PurpleAccount *account)
//
// A UI that shows what a reply replies to from "message-reply-to" returns
// TRUE; the reply's text then leaves out its quote line.
void registerMessageTokenSignal(PurplePlugin *plugin);
void unregisterMessageTokenSignal(PurplePlugin *plugin);

class MessageTokenScope {
public:
    MessageTokenScope(PurpleAccount *account, const std::string &token);
    ~MessageTokenScope();
    MessageTokenScope(const MessageTokenScope &) = delete;
    MessageTokenScope &operator=(const MessageTokenScope &) = delete;
private:
    PurpleAccount *m_account;
    bool           m_active;
};

// What a shown reply links to; no token for a message that replies to none.
struct ReplyLink {
    std::string token;
    std::string sender;
    std::string text;
};

// Whether the UI shows what replies reply to itself.
bool uiShowsReplies(PurpleAccount *account);

class MessageReplyScope {
public:
    MessageReplyScope(PurpleAccount *account, const ReplyLink *reply);
    ~MessageReplyScope();
    MessageReplyScope(const MessageReplyScope &) = delete;
    MessageReplyScope &operator=(const MessageReplyScope &) = delete;
private:
    PurpleAccount *m_account;
    bool           m_active;
};

#endif
