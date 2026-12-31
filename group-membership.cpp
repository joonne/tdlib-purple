#include "group-membership.h"
#include <algorithm>

bool isGroupMember(const td::td_api::object_ptr<td::td_api::ChatMemberStatus> &status)
{
    if (!status)
        return false;
    else if ((status->get_id() == td::td_api::chatMemberStatusLeft::ID) ||
             (status->get_id() == td::td_api::chatMemberStatusBanned::ID))
        return false;
    else if (status->get_id() == td::td_api::chatMemberStatusRestricted::ID)
        return static_cast<const td::td_api::chatMemberStatusRestricted &>(*status).is_member_;
    else if (status->get_id() == td::td_api::chatMemberStatusCreator::ID)
        return static_cast<const td::td_api::chatMemberStatusCreator &>(*status).is_member_;
    else if ((status->get_id() == td::td_api::chatMemberStatusMember::ID) ||
             (status->get_id() == td::td_api::chatMemberStatusAdministrator::ID))
        return true;

    return false;
}

std::string memberTitle(const td::td_api::object_ptr<td::td_api::ChatMemberStatus> &status)
{
    if (status->get_id() == td::td_api::chatMemberStatusAdministrator::ID)
        return static_cast<const td::td_api::chatMemberStatusAdministrator &>(*status).custom_title_;
    if (status->get_id() == td::td_api::chatMemberStatusCreator::ID)
        return static_cast<const td::td_api::chatMemberStatusCreator &>(*status).custom_title_;
    return "";
}

MemberChanges memberChanges(const std::vector<std::string> &current, const std::vector<std::string> &listed)
{
    MemberChanges changes;
    for (const std::string &member : current)
        if (std::find(listed.begin(), listed.end(), member) == listed.end())
            changes.left.push_back(member);
    for (const std::string &member : listed)
        if (std::find(current.begin(), current.end(), member) == current.end())
            changes.joined.push_back(member);
    return changes;
}
