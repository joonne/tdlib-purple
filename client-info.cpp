#include "client-info.h"
#include <sstream>

// A value from an os-release(5) style file: KEY=value, maybe quoted.
static std::string releaseValue(const std::string &release, const std::string &key)
{
    std::istringstream lines(release);
    std::string line;
    while (std::getline(lines, line)) {
        if (line.compare(0, key.size() + 1, key + "=") != 0)
            continue;
        std::string value = line.substr(key.size() + 1);
        if (value.size() >= 2 && (value.front() == '"' || value.front() == '\'') && value.back() == value.front())
            value = value.substr(1, value.size() - 2);
        return value;
    }
    return "";
}

// Without the trailing newline or NUL that sysfs and device-tree files end in.
static std::string trimmed(const std::string &text)
{
    const size_t end = text.find_last_not_of(std::string(" \t\n\r\0", 5));
    return end == std::string::npos ? "" : text.substr(0, end + 1);
}

std::string systemVersion(const std::string &osRelease)
{
    const std::string name = releaseValue(osRelease, "NAME");
    const std::string version = releaseValue(osRelease, "VERSION_ID");
    if (name.empty())
        return "Unknown";
    return version.empty() ? name : name + " " + version;
}

std::string deviceModel(const std::string &hwRelease, const std::string &dmiProductName,
                        const std::string &deviceTreeModel)
{
    for (const std::string &candidate: {releaseValue(hwRelease, "NAME"), trimmed(dmiProductName),
                                        trimmed(deviceTreeModel)})
        if (!candidate.empty())
            return candidate;
    return "Desktop";
}
