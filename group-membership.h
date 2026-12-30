#ifndef _GROUP_MEMBERSHIP_H
#define _GROUP_MEMBERSHIP_H

#include <td/telegram/td_api.h>

bool isGroupMember(const td::td_api::object_ptr<td::td_api::ChatMemberStatus> &status);
// The member's title in the group, as the group's owner or admins set it;
// empty when they have none.
std::string memberTitle(const td::td_api::object_ptr<td::td_api::ChatMemberStatus> &status);

#endif
