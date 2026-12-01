#include "message-revision.h"
#include <gtest/gtest.h>

TEST(DeletedForEveryone, CountsMessagesDeletedByAUser)
{
    EXPECT_EQ(3u, deletedForEveryone(true, false, 3));
}

TEST(DeletedForEveryone, IgnoresMessagesDroppedFromTheCache)
{
    EXPECT_EQ(0u, deletedForEveryone(true, true, 3));
}

TEST(DeletedForEveryone, IgnoresMessagesThatOnlyBecameInaccessible)
{
    EXPECT_EQ(0u, deletedForEveryone(false, false, 3));
}
