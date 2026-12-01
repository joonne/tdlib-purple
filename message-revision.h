#ifndef _MESSAGE_REVISION_H
#define _MESSAGE_REVISION_H

#include <stddef.h>

// How many of the messages in an updateDeleteMessages to report as deleted
// for everyone: the update also fires when messages only drop out of TDLib's
// cache (fromCache) or become inaccessible (not isPermanent).
size_t deletedForEveryone(bool isPermanent, bool fromCache, size_t count);

#endif
