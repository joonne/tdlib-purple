#ifndef _MESSAGE_EDIT_H
#define _MESSAGE_EDIT_H

#include <td/telegram/td_api.h>

// The text an edit can change: a text message's text, or the caption of
// media. Null for content without either.
const td::td_api::formattedText *editedText(const td::td_api::MessageContent &content);

// Deletes the message for everyone in its chat (revoked), as Telegram's apps
// do when the user deletes their own message.
td::td_api::object_ptr<td::td_api::deleteMessages> deleteForEveryone(int64_t chatId, int64_t messageId);

#endif
