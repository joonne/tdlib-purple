#include "buddy-alias.h"
#include <gtest/gtest.h>

using namespace td::td_api;

static const std::string Deleted = "Deleted Account";

TEST(BuddyAlias, ADeletedUserIsADeletedAccount)
{
    user deleted;
    deleted.type_ = make_object<userTypeDeleted>();
    EXPECT_EQ(Deleted, buddyAlias("", deleted, Deleted));
}

TEST(BuddyAlias, TheChatTitleNamesTheBuddy)
{
    user regular;
    regular.type_ = make_object<userTypeRegular>();
    EXPECT_EQ("Ada", buddyAlias("Ada", regular, Deleted));
}

TEST(BuddyAlias, WithoutAChatTheUsersNamesNameTheBuddy)
{
    user regular;
    regular.type_       = make_object<userTypeRegular>();
    regular.first_name_ = "Ada";
    regular.last_name_  = "Lovelace";
    EXPECT_EQ("Ada Lovelace", buddyAlias("", regular, Deleted));
}
