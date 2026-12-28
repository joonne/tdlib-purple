#include "member-name.h"

const td::td_api::user *memberNamed(const std::vector<const td::td_api::user *> &users)
{
    return users.size() == 1 ? users.front() : nullptr;
}

bool isOurs(const td::td_api::user &user, int64_t myId)
{
    return user.id_ == myId;
}
