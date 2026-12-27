#include "message-edit.h"

template <typename Content>
static const td::td_api::formattedText *captionOf(const td::td_api::MessageContent &content)
{
    return static_cast<const Content &>(content).caption_.get();
}

const td::td_api::formattedText *editedText(const td::td_api::MessageContent &content)
{
    switch (content.get_id()) {
    case td::td_api::messageText::ID:
        return static_cast<const td::td_api::messageText &>(content).text_.get();
    case td::td_api::messagePhoto::ID:
        return captionOf<td::td_api::messagePhoto>(content);
    case td::td_api::messageVideo::ID:
        return captionOf<td::td_api::messageVideo>(content);
    case td::td_api::messageDocument::ID:
        return captionOf<td::td_api::messageDocument>(content);
    case td::td_api::messageAudio::ID:
        return captionOf<td::td_api::messageAudio>(content);
    case td::td_api::messageAnimation::ID:
        return captionOf<td::td_api::messageAnimation>(content);
    case td::td_api::messageVoiceNote::ID:
        return captionOf<td::td_api::messageVoiceNote>(content);
    default:
        return nullptr;
    }
}

td::td_api::object_ptr<td::td_api::deleteMessages> deleteForEveryone(int64_t chatId, int64_t messageId)
{
    return td::td_api::make_object<td::td_api::deleteMessages>(chatId, std::vector<int64_t>{messageId},
                                                                true);
}
