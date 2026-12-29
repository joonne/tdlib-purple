#ifndef _BUDDY_ALIAS_H
#define _BUDDY_ALIAS_H

#include <td/telegram/td_api.h>
#include <string>

// A user's first and last name.
std::string makeBasicDisplayName(const td::td_api::user &user);

// The alias of the buddy for a user, whose private chat has chatTitle:
// a deleted account, whose names TDLib clears, is deletedName.
std::string buddyAlias(const std::string &chatTitle, const td::td_api::user &user,
                       const std::string &deletedName);

#endif
