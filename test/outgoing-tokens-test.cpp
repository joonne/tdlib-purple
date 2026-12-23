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

// Edits and deletes of our own messages name them as the UI knows them: by
// its token when it sent them here, otherwise by the Telegram one.
TEST(OutgoingTokens, NameOurSentMessagesByTheUisToken)
{
    OutgoingTokens tokens;
    tokens.created(5, 1001, "haze-1");
    tokens.sent(1001, 2001);
    tokens.readUpTo(5, 3000);   // still known after being read

    EXPECT_EQ("haze-1", tokens.tokenFor(5, 2001));
    EXPECT_EQ("5:2002", tokens.tokenFor(5, 2002));
}

// Once sent, the UI may rename the message by its Telegram token.
TEST(OutgoingTokens, TellTheUisTokenOfASentMessage)
{
    OutgoingTokens tokens;
    tokens.created(5, 1001, "haze-1");

    EXPECT_EQ("haze-1", tokens.sent(1001, 2001));
    EXPECT_EQ("", tokens.sent(1009, 2009));
}

// A message the UI renamed is named by its Telegram token from then on.
TEST(OutgoingTokens, NameARenamedMessageByItsTelegramToken)
{
    OutgoingTokens tokens;
    tokens.created(5, 1001, "haze-1");
    tokens.sent(1001, 2001);

    tokens.renamed(2001);

    EXPECT_EQ("5:2001", tokens.tokenFor(5, 2001));
    EXPECT_EQ((std::vector<std::string>{"5:2001"}), tokens.readUpTo(5, 2001));
}

// The message the UI names by a token: a Telegram one, or the UI's own for a
// message it sent this session.
TEST(OutgoingTokens, FindTheMessageTheUiNames)
{
    OutgoingTokens tokens;
    tokens.created(5, 1001, "haze-1");
    tokens.sent(1001, 2001);
    int64_t chatId = 0, messageId = 0;

    EXPECT_TRUE(tokens.messageFor("haze-1", chatId, messageId));
    EXPECT_EQ(5, chatId);
    EXPECT_EQ(2001, messageId);
    EXPECT_TRUE(tokens.messageFor("-7:3001", chatId, messageId));
    EXPECT_EQ(-7, chatId);
    EXPECT_EQ(3001, messageId);
    EXPECT_FALSE(tokens.messageFor("haze-2", chatId, messageId));
    EXPECT_FALSE(tokens.messageFor("5:2001:notice", chatId, messageId));
}
