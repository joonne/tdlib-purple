#include "group-membership.h"
#include <gtest/gtest.h>

using namespace td::td_api;

TEST(GroupMembership, AdministratorIsMember)
{
    // Messages of groups we administer were dropped as "unknown chat id"
    EXPECT_TRUE(isGroupMember(make_object<chatMemberStatusAdministrator>()));
}

TEST(MemberTitle, AnAdminsCustomTitleIsTheirTitle)
{
    td::td_api::object_ptr<td::td_api::ChatMemberStatus> status =
        td::td_api::make_object<td::td_api::chatMemberStatusAdministrator>("Librarian", false, nullptr);
    EXPECT_EQ("Librarian", memberTitle(status));
}

TEST(MemberTitle, TheOwnersCustomTitleIsTheirTitle)
{
    td::td_api::object_ptr<td::td_api::ChatMemberStatus> status =
        td::td_api::make_object<td::td_api::chatMemberStatusCreator>("Founder", false, true);
    EXPECT_EQ("Founder", memberTitle(status));
}

TEST(MemberChanges, AMemberNoLongerListedLeft)
{
    const MemberChanges changes = memberChanges({"Ada", "Bob"}, {"Ada"});
    EXPECT_EQ(std::vector<std::string>{"Bob"}, changes.left);
}

TEST(MemberChanges, ANewlyListedMemberJoined)
{
    const MemberChanges changes = memberChanges({"Ada"}, {"Ada", "Cy"});
    EXPECT_EQ(std::vector<std::string>{"Cy"}, changes.joined);
}
