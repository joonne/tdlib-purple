#include "member-name.h"
#include <gtest/gtest.h>

using namespace td::td_api;

TEST(MemberName, TheOneUserWithTheNameIsTheMember)
{
    user named;
    named.id_ = 42;
    EXPECT_EQ(&named, memberNamed({&named}));
}

TEST(MemberName, ANameNoUserHasIsNoMember)
{
    EXPECT_EQ(nullptr, memberNamed({}));
}

TEST(MemberName, ASharedNameIsNoOneMember)
{
    user first, second;
    first.id_  = 42;
    second.id_ = 43;
    EXPECT_EQ(nullptr, memberNamed({&first, &second}));
}

TEST(MemberName, TheUserWithOurIdIsUs)
{
    user ours;
    ours.id_ = 42;
    EXPECT_TRUE(isOurs(ours, 42));
}

TEST(MemberName, AnotherUserIsNotUs)
{
    user other;
    other.id_ = 43;
    EXPECT_FALSE(isOurs(other, 42));
}
