#include "chat-lines.h"
#include "message-token.h"
#include <gtest/gtest.h>

// A reaction line has a token of its own, distinct from the message reacted
// to and from its notices, and from other lines about that message
TEST(ChatLines, ReactionTokenNamesTheLine)
{
    EXPECT_EQ("5:7:reaction:1700000000.0", reactionToken(5, 7, 1700000000, 0));
    EXPECT_NE(reactionToken(5, 7, 1700000000, 0), reactionToken(5, 7, 1700000000, 1));
    int64_t chatId = 0, messageId = 0;
    EXPECT_FALSE(parseMessageToken(reactionToken(5, 7, 1700000000, 0), chatId, messageId));
}

TEST(ChatLines, NoReactionTokenWithoutMessageId)
{
    EXPECT_EQ("", reactionToken(5, 0, 1700000000, 0));
}

// Read up to a message: its token, as before
TEST(ChatLines, ReadNamesTheMessage)
{
    ChatLines lines;
    EXPECT_EQ((std::vector<std::string>{"5:10"}), lines.readUpTo(5, 10, false));
    EXPECT_EQ((std::vector<std::string>{"5:10"}), lines.readUpTo(5, 10, true));
}

// Telegram's read state names messages only, so the newest line shown is read
// with the chat once nothing in it is left unread
TEST(ChatLines, AllReadAlsoNamesTheNewestLine)
{
    ChatLines lines;
    lines.shown(5, "5:7:reaction:1.0");
    lines.shown(5, "5:8:reaction:2.0");
    EXPECT_EQ((std::vector<std::string>{"5:10", "5:8:reaction:2.0"}), lines.readUpTo(5, 10, true));
}

// While messages are left unread, the lines stay unread
TEST(ChatLines, PartlyReadLeavesTheLines)
{
    ChatLines lines;
    lines.shown(5, "5:7:reaction:1.0");
    EXPECT_EQ((std::vector<std::string>{"5:9"}), lines.readUpTo(5, 9, false));
    EXPECT_EQ((std::vector<std::string>{"5:10", "5:7:reaction:1.0"}), lines.readUpTo(5, 10, true));
}

TEST(ChatLines, ALineIsReadOnce)
{
    ChatLines lines;
    lines.shown(5, "5:7:reaction:1.0");
    lines.readUpTo(5, 10, true);
    EXPECT_EQ((std::vector<std::string>{"5:11"}), lines.readUpTo(5, 11, true));
}

TEST(ChatLines, LinesArePerChat)
{
    ChatLines lines;
    lines.shown(5, "5:7:reaction:1.0");
    EXPECT_EQ((std::vector<std::string>{"6:10"}), lines.readUpTo(6, 10, true));
    EXPECT_EQ((std::vector<std::string>{"5:10", "5:7:reaction:1.0"}), lines.readUpTo(5, 10, true));
}

// A chat read with no message named still reads its lines when all is read
TEST(ChatLines, AllReadWithoutAMessageNamesTheLine)
{
    ChatLines lines;
    lines.shown(5, "5:7:reaction:1.0");
    EXPECT_EQ((std::vector<std::string>{"5:7:reaction:1.0"}), lines.readUpTo(5, 0, true));
    EXPECT_EQ((std::vector<std::string>{}), lines.readUpTo(5, 0, false));
}

// Reactions to our messages seen elsewhere read the line, even with no new message
TEST(ChatLines, ReadReactionsNameTheLine)
{
    ChatLines lines;
    lines.shown(5, "5:7:reaction:1.0");
    EXPECT_EQ((std::vector<std::string>{"5:7:reaction:1.0"}), lines.reactionsRead(5, true));
}

// Reading the line would read the messages before it, so unread ones keep it
TEST(ChatLines, UnreadMessagesKeepTheLineWhenReactionsAreRead)
{
    ChatLines lines;
    lines.readUpTo(5, 9, false);
    lines.shown(5, "5:7:reaction:1.0");
    EXPECT_EQ((std::vector<std::string>{}), lines.reactionsRead(5, true));
    EXPECT_EQ((std::vector<std::string>{"5:10", "5:7:reaction:1.0"}), lines.readUpTo(5, 10, true));
}

// Messages read while reactions to ours are unseen leave the line to the reactions
TEST(ChatLines, UnreadReactionsKeepTheLineWhenMessagesAreRead)
{
    ChatLines lines;
    lines.reactionsRead(5, false);
    lines.shown(5, "5:7:reaction:1.0");
    EXPECT_EQ((std::vector<std::string>{"5:10"}), lines.readUpTo(5, 10, true));
    EXPECT_EQ((std::vector<std::string>{"5:7:reaction:1.0"}), lines.reactionsRead(5, true));
}

// A chat loaded with unread messages keeps its lines until they are read
TEST(ChatLines, LoadedUnreadKeepsTheLine)
{
    ChatLines lines;
    lines.loaded(5, false, true);
    lines.shown(5, "5:7:reaction:1.0");
    EXPECT_EQ((std::vector<std::string>{}), lines.reactionsRead(5, true));
    lines.loaded(6, true, false);
    lines.shown(6, "6:7:reaction:1.0");
    EXPECT_EQ((std::vector<std::string>{"6:10"}), lines.readUpTo(6, 10, true));
}
