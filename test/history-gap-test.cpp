#include "history-gap.h"
#include <gtest/gtest.h>

namespace {
MessageId id(const char *value) { return MessageId::fromString(value); }
}

TEST(HistoryGap, TheLastSeenMessageClosesIt)
{
    EXPECT_TRUE(closesHistoryGap(id("3"), id("3")));
}

TEST(HistoryGap, AnOlderMessageClosesIt)
{
    // the last seen message was deleted since
    EXPECT_TRUE(closesHistoryGap(id("2"), id("3")));
}

TEST(HistoryGap, NewerMessagesAreInIt)
{
    EXPECT_FALSE(closesHistoryGap(id("4"), id("3")));
}

TEST(HistoryGap, WithoutALastSeenMessageNothingClosesIt)
{
    EXPECT_FALSE(closesHistoryGap(id("2"), MessageId::invalid));
}
