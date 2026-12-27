#include "message-edit.h"
#include <gtest/gtest.h>

static td::td_api::object_ptr<td::td_api::formattedText> formatted(const char *text)
{
    auto result = td::td_api::make_object<td::td_api::formattedText>();
    result->text_ = text;
    return result;
}

TEST(EditedText, IsTheTextOfATextMessage)
{
    td::td_api::messageText content;
    content.text_ = formatted("See you at seven");

    const td::td_api::formattedText *text = editedText(content);

    ASSERT_NE(nullptr, text);
    EXPECT_EQ("See you at seven", text->text_);
}

// Editing media changes its caption.
TEST(EditedText, IsTheCaptionOfMedia)
{
    td::td_api::messagePhoto photo;
    photo.caption_ = formatted("Sunset");
    td::td_api::messageDocument document;
    document.caption_ = formatted("Minutes");

    ASSERT_NE(nullptr, editedText(photo));
    EXPECT_EQ("Sunset", editedText(photo)->text_);
    ASSERT_NE(nullptr, editedText(document));
    EXPECT_EQ("Minutes", editedText(document)->text_);
}

TEST(EditedText, IsNoneForContentWithoutText)
{
    td::td_api::messageSticker sticker;

    EXPECT_EQ(nullptr, editedText(sticker));
}

// Our message deleted for everyone: Telegram revokes it in the chat.
TEST(DeleteForEveryone, RevokesTheMessageInItsChat)
{
    const auto request = deleteForEveryone(5, 2001);

    EXPECT_EQ(5, request->chat_id_);
    EXPECT_EQ(std::vector<int64_t>{2001}, request->message_ids_);
    EXPECT_TRUE(request->revoke_);
}
