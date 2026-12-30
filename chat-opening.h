#ifndef _CHAT_OPENING_H
#define _CHAT_OPENING_H

#include <td/telegram/td_api.h>

// What to ask TDLib while a chat's conversation is open. TDLib gives a
// supergroup's updates, and reloads a group's changed full info, only for
// chats that are open.
struct ChatOpening {
    td::td_api::object_ptr<td::td_api::openChat> open;
    td::td_api::object_ptr<td::td_api::getSupergroupFullInfo> supergroupInfo;
    td::td_api::object_ptr<td::td_api::getBasicGroupFullInfo> basicGroupInfo;
};

ChatOpening chatOpening(const td::td_api::chat &chat);
td::td_api::object_ptr<td::td_api::closeChat> chatClosing(const td::td_api::chat &chat);

#endif
