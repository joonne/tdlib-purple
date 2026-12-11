#ifndef _CLIENT_INFO_H
#define _CLIENT_INFO_H

#include <string>

// What the plugin tells Telegram about where it runs, shown in the user's
// list of active sessions. Each takes the contents of the files it reads.

// The operating system and its version, from os-release(5).
std::string systemVersion(const std::string &osRelease);

// The device: the NAME in hw-release (Sailfish OS and other Mer-based systems),
// else the DMI product name (PCs), else the device tree's model (other ARM
// boards).
std::string deviceModel(const std::string &hwRelease, const std::string &dmiProductName,
                        const std::string &deviceTreeModel);

#endif
