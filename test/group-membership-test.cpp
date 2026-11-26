#include "group-membership.h"
#include <gtest/gtest.h>

using namespace td::td_api;

TEST(GroupMembership, AdministratorIsMember)
{
    // Messages of groups we administer were dropped as "unknown chat id"
    EXPECT_TRUE(isGroupMember(make_object<chatMemberStatusAdministrator>()));
}
