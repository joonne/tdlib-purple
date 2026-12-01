#include "message-revision.h"

size_t deletedForEveryone(bool isPermanent, bool fromCache, size_t count)
{
    return (isPermanent && !fromCache) ? count : 0;
}
