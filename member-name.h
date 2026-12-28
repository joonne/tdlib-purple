#ifndef _MEMBER_NAME_H
#define _MEMBER_NAME_H

#include <td/telegram/td_api.h>
#include <vector>

// The user a group chat member's name stands for, of the users with that
// display name: libpurple names a member not in the buddy list by it.
const td::td_api::user *memberNamed(const std::vector<const td::td_api::user *> &users);

#endif
