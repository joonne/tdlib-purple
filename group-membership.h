#ifndef _GROUP_MEMBERSHIP_H
#define _GROUP_MEMBERSHIP_H

#include <td/telegram/td_api.h>

bool isGroupMember(const td::td_api::object_ptr<td::td_api::ChatMemberStatus> &status);

#endif
