#ifndef _LAST_UPDATE_H
#define _LAST_UPDATE_H

#include <td/telegram/td_api.h>

// Whether TDLib sends nothing after this update: the client has closed. It is
// still delivered, as a close the plugin did not ask for ended the session.
bool isLastUpdate(const td::td_api::Object &update);

#endif
