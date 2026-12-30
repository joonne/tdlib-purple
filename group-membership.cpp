#include "group-membership.h"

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
