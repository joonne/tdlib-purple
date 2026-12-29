#include "buddy-alias.h"

std::string makeBasicDisplayName(const td::td_api::user &user)
{
    std::string result = user.first_name_;
    if (!result.empty() && !user.last_name_.empty())
        result += ' ';
    result += user.last_name_;

    return result;
}

std::string buddyAlias(const std::string &chatTitle, const td::td_api::user &user,
                       const std::string &deletedName)
{
    if (!chatTitle.empty())
        return chatTitle;
    if (user.type_ && (user.type_->get_id() == td::td_api::userTypeDeleted::ID))
        return deletedName;
    return makeBasicDisplayName(user);
}
