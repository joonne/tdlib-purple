#ifndef _GROUP_MEMBERSHIP_H
#define _GROUP_MEMBERSHIP_H

#include <td/telegram/td_api.h>

bool isGroupMember(const td::td_api::object_ptr<td::td_api::ChatMemberStatus> &status);
// The member's title in the group, as the group's owner or admins set it;
// empty when they have none.
std::string memberTitle(const td::td_api::object_ptr<td::td_api::ChatMemberStatus> &status);

// How a chat's members change when it lists these members, by their names.
struct MemberChanges {
    std::vector<std::string> left;
    std::vector<std::string> joined;
};
MemberChanges memberChanges(const std::vector<std::string> &current, const std::vector<std::string> &listed);

#endif
