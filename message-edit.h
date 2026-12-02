#ifndef _MESSAGE_EDIT_H
#define _MESSAGE_EDIT_H

#include <td/telegram/td_api.h>

// The text an edit can change: a text message's text, or the caption of
// media. Null for content without either.
const td::td_api::formattedText *editedText(const td::td_api::MessageContent &content);

#endif
