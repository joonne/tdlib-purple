#include "message-reply.h"
#include "message-token.h"

static const td::td_api::messageReplyToMessage *replyToMessage(const td::td_api::message &reply)
{
    if (!reply.reply_to_ || (reply.reply_to_->get_id() != td::td_api::messageReplyToMessage::ID))
        return nullptr;
    return static_cast<const td::td_api::messageReplyToMessage *>(reply.reply_to_.get());
}

std::string replyToken(const td::td_api::message &reply)
{
    const td::td_api::messageReplyToMessage *replyTo = replyToMessage(reply);
    if (!replyTo)
        return std::string();
    // TDLib gives no chat for a message in a chat it does not know
    return messageToken(replyTo->chat_id_ ? replyTo->chat_id_ : reply.chat_id_, replyTo->message_id_);
}

std::string pickedQuote(const td::td_api::message &reply)
{
    const td::td_api::messageReplyToMessage *replyTo = replyToMessage(reply);
    if (replyTo && replyTo->quote_ && replyTo->quote_->text_)
        return replyTo->quote_->text_->text_;
    return std::string();
}
