#ifndef _SERVICE_NOTICE_H
#define _SERVICE_NOTICE_H

#include <string>
#include <vector>

// The notices group events give, as Telegram's apps write them.

// A member joined the group themselves.
std::string joinedNotice(const std::string &member);
// A member added others to the group.
std::string addedNotice(const std::string &actor, const std::vector<std::string> &members);
// A member left the group, or was removed from it.
std::string removedNotice(const std::string &actor, const std::string &member);
// A member created the group with this title.
std::string createdNotice(const std::string &actor, const std::string &title);
// A member changed the group's picture, or removed it.
std::string pictureNotice(const std::string &actor, bool removed);
// A contact of ours joined Telegram.
std::string registeredNotice(const std::string &contact);

#endif
