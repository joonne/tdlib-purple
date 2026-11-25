#include "message-token.h"
#include <gtest/gtest.h>

TEST(MessageToken, IsChatIdColonMessageId)
{
    EXPECT_EQ("5:7", messageToken(5, 7));
}

TEST(MessageToken, IsEmptyWithoutMessageId)
{
    // Call state notices and send failures are not tied to a stored message
    EXPECT_EQ("", messageToken(5, 0));
}

TEST(MessageToken, NoticeIsDistinctFromMessageContent)
{
    // One Telegram message can produce its text and a notice (e.g. caption
    // and "Downloading photo"); tokens must stay unique per Telepathy message
    EXPECT_EQ("5:7:notice", noticeToken(5, 7));
}

TEST(MessageToken, NoticeIsEmptyWithoutMessageId)
{
    EXPECT_EQ("", noticeToken(5, 0));
}
