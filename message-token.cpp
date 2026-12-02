#include "message-token.h"

#include <cerrno>
#include <cstdlib>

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

static bool parseId(const std::string &text, int64_t &id)
{
    if (text.empty())
        return false;
    char *end = nullptr;
    errno     = 0;
    long long value = strtoll(text.c_str(), &end, 10);
    if ((errno != 0) || (*end != '\0'))
        return false;
    id = value;
    return true;
}

bool parseMessageToken(const std::string &token, int64_t &chatId, int64_t &messageId)
{
    size_t colon = token.find(':');
    if ((colon == std::string::npos) || (token.find(':', colon + 1) != std::string::npos))
        return false;
    return parseId(token.substr(0, colon), chatId) && parseId(token.substr(colon + 1), messageId);
}
