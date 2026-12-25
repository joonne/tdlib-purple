#include "message-reply.h"
#include <gtest/gtest.h>

static td::td_api::object_ptr<td::td_api::message>
replyTo(int64_t chatId, int64_t messageId, const char *quote = nullptr)
{
    auto message = td::td_api::make_object<td::td_api::message>();
    message->chat_id_ = 5;
    td::td_api::object_ptr<td::td_api::textQuote> picked;
    if (quote)
        picked = td::td_api::make_object<td::td_api::textQuote>(
            td::td_api::make_object<td::td_api::formattedText>(quote,
                std::vector<td::td_api::object_ptr<td::td_api::textEntity>>()),
            0, true);
    message->reply_to_ = td::td_api::make_object<td::td_api::messageReplyToMessage>(
        chatId, messageId, std::move(picked), nullptr, 0, nullptr);
    return message;
}

// The replied message is named as the UI knows it
TEST(ReplyToken, NamesTheRepliedMessage)
{
    EXPECT_EQ("5:7", replyToken(*replyTo(5, 7)));
}

// A reply to a message in another chat names it there
TEST(ReplyToken, NamesAMessageInAnotherChatThere)
{
    EXPECT_EQ("9:7", replyToken(*replyTo(9, 7)));
}

// TDLib leaves the chat out when it does not know it
TEST(ReplyToken, NamesAMessageOfAnUnknownChatInTheReplysChat)
{
    EXPECT_EQ("5:7", replyToken(*replyTo(0, 7)));
}

TEST(ReplyToken, IsEmptyForNoReply)
{
    td::td_api::message message;
    EXPECT_EQ("", replyToken(message));
}

TEST(ReplyToken, IsEmptyForAReplyToAStory)
{
    td::td_api::message message;
    message.reply_to_ = td::td_api::make_object<td::td_api::messageReplyToStory>(5, 3);
    EXPECT_EQ("", replyToken(message));
}

// A reply that picked part of the message quotes that part, as Telegram's
// apps show it
TEST(PickedQuote, IsThePartTheReplyPicked)
{
    EXPECT_EQ("at seven", pickedQuote(*replyTo(5, 7, "at seven")));
}

TEST(PickedQuote, IsEmptyForAReplyToAWholeMessage)
{
    EXPECT_EQ("", pickedQuote(*replyTo(5, 7)));
}

TEST(PickedQuote, IsEmptyForNoReply)
{
    td::td_api::message message;
    EXPECT_EQ("", pickedQuote(message));
}
