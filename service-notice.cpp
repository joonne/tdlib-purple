#include "service-notice.h"
#include "format.h"

std::string joinedNotice(const std::string &member)
{
    // TRANSLATOR: In-chat status update, argument is a person's name.
    return formatMessage(_("{} joined the group"), member);
}

std::string addedNotice(const std::string &actor, const std::vector<std::string> &members)
{
    // TRANSLATOR: In-chat status update, arguments are people's names.
    if (members.size() == 1 && members.front() == actor)
        return joinedNotice(actor);
    std::string names;
    for (const std::string &member : members)
        names += (names.empty() ? "" : ", ") + member;
    return formatMessage(_("{0} added {1}"), {actor, names});
}

std::string removedNotice(const std::string &actor, const std::string &member)
{
    if (actor != member)
        // TRANSLATOR: In-chat status update, arguments are people's names.
        return formatMessage(_("{0} removed {1}"), {actor, member});
    // TRANSLATOR: In-chat status update, argument is a person's name.
    return formatMessage(_("{} left the group"), member);
}

std::string createdNotice(const std::string &actor, const std::string &title)
{
    // TRANSLATOR: In-chat status update, arguments are a person's name and a group's name.
    return formatMessage(_("{0} created the group {1}"), {actor, title});
}

std::string pictureNotice(const std::string &actor, bool removed)
{
    if (removed)
        // TRANSLATOR: In-chat status update, argument is a person's name.
        return formatMessage(_("{} removed the group picture"), actor);
    // TRANSLATOR: In-chat status update, argument is a person's name.
    return formatMessage(_("{} changed the group picture"), actor);
}

std::string registeredNotice(const std::string &contact)
{
    // TRANSLATOR: In-chat status update, argument is a person's name.
    return formatMessage(_("{} joined Telegram"), contact);
}
