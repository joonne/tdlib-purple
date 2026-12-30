#include "service-notice.h"
#include <gtest/gtest.h>

TEST(ServiceNotice, AMemberWhoJoinsJoinedTheGroup)
{
    EXPECT_EQ("Ada joined the group", joinedNotice("Ada"));
}

TEST(ServiceNotice, AMemberAddsAnother)
{
    EXPECT_EQ("Ada added Bob", addedNotice("Ada", {"Bob"}));
}

TEST(ServiceNotice, AddingSeveralNamesThemAll)
{
    EXPECT_EQ("Ada added Bob, Cy", addedNotice("Ada", {"Bob", "Cy"}));
}

// TDLib tells a member joining a public group as adding themselves.
TEST(ServiceNotice, AddingOneselfIsJoining)
{
    EXPECT_EQ("Ada joined the group", addedNotice("Ada", {"Ada"}));
}

TEST(ServiceNotice, AMemberWhoRemovesThemselvesLeft)
{
    EXPECT_EQ("Ada left the group", removedNotice("Ada", "Ada"));
}

TEST(ServiceNotice, AMemberRemovesAnother)
{
    EXPECT_EQ("Ada removed Bob", removedNotice("Ada", "Bob"));
}

TEST(ServiceNotice, AMemberCreatesTheGroup)
{
    EXPECT_EQ("Ada created the group Book club", createdNotice("Ada", "Book club"));
}

TEST(ServiceNotice, AMemberChangesThePicture)
{
    EXPECT_EQ("Ada changed the group picture", pictureNotice("Ada", false));
}

TEST(ServiceNotice, AMemberRemovesThePicture)
{
    EXPECT_EQ("Ada removed the group picture", pictureNotice("Ada", true));
}

TEST(ServiceNotice, AContactJoinsTelegram)
{
    EXPECT_EQ("Ada joined Telegram", registeredNotice("Ada"));
}
