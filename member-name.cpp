#include "member-name.h"

const td::td_api::user *memberNamed(const std::vector<const td::td_api::user *> &users)
{
    return users.size() == 1 ? users.front() : nullptr;
}
