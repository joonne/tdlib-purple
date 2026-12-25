#ifndef _MESSAGE_REPLY_H
#define _MESSAGE_REPLY_H

#include <td/telegram/td_api.h>
#include <string>

// The message-token of the message this one replies to, as the UI knows a
// message shown from Telegram; empty when it replies to none (or to a story).
std::string replyToken(const td::td_api::message &reply);

// The part of the replied message a reply picked to quote, as Telegram's
// apps show it; empty when it quotes the whole message.
std::string pickedQuote(const td::td_api::message &reply);

#endif
