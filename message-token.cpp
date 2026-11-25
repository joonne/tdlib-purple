#include "message-token.h"

std::string messageToken(int64_t chatId, int64_t messageId)
{
    if (messageId == 0)
        return std::string();
    return std::to_string(chatId) + ":" + std::to_string(messageId);
}

std::string noticeToken(int64_t chatId, int64_t messageId)
{
    std::string token = messageToken(chatId, messageId);
    if (token.empty())
        return token;
    return token + ":notice";
}
