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

#endif
