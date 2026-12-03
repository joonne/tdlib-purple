#include "outgoing-tokens.h"
#include <gtest/gtest.h>

// The UI's token for a message we send follows it from its temporary to
// Telegram's final message ID; when the peer has read the chat up to a
// message, the tokens of our messages up to it are read.
TEST(OutgoingTokens, FollowASendToItsFinalIdAndReadState)
{
    OutgoingTokens tokens;
    tokens.created(5, 1001, "haze-1");  // temporary message 1001 in chat 5
    tokens.created(5, 1002, "haze-2");
    tokens.sent(1001, 2001);        // temporary 1001 is now message 2001
    tokens.sent(1002, 2002);

    EXPECT_EQ((std::vector<std::string>{"haze-1"}), tokens.readUpTo(5, 2001));
    EXPECT_EQ((std::vector<std::string>{"haze-2"}), tokens.readUpTo(5, 2005));
    EXPECT_EQ((std::vector<std::string>{}), tokens.readUpTo(5, 2005));
}

TEST(OutgoingTokens, ReadStateIsPerChat)
{
    OutgoingTokens tokens;
    tokens.created(5, 1001, "haze-1");
    tokens.sent(1001, 2001);

    EXPECT_EQ((std::vector<std::string>{}), tokens.readUpTo(6, 3000));
    EXPECT_EQ((std::vector<std::string>{"haze-1"}), tokens.readUpTo(5, 3000));
}
