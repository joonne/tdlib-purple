#include "chat-opening.h"

ChatOpening chatOpening(const td::td_api::chat &chat)
{
    ChatOpening opening;
    opening.open = td::td_api::make_object<td::td_api::openChat>(chat.id_);
    if (chat.type_ && (chat.type_->get_id() == td::td_api::chatTypeSupergroup::ID)) {
        const auto &type = static_cast<const td::td_api::chatTypeSupergroup &>(*chat.type_);
        opening.supergroupInfo = td::td_api::make_object<td::td_api::getSupergroupFullInfo>(type.supergroup_id_);
    }
    if (chat.type_ && (chat.type_->get_id() == td::td_api::chatTypeBasicGroup::ID)) {
        const auto &type = static_cast<const td::td_api::chatTypeBasicGroup &>(*chat.type_);
        opening.basicGroupInfo = td::td_api::make_object<td::td_api::getBasicGroupFullInfo>(type.basic_group_id_);
    }
    return opening;
}

td::td_api::object_ptr<td::td_api::closeChat> chatClosing(const td::td_api::chat &chat)
{
    return td::td_api::make_object<td::td_api::closeChat>(chat.id_);
}
