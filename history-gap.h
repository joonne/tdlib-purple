#ifndef _HISTORY_GAP_H
#define _HISTORY_GAP_H

#include "identifiers.h"

// Whether a message met going back through a chat's history closes the gap
// since the last message seen: it is that message or an older one. The last
// one seen may have been deleted since, so it is not looked for itself;
// message IDs grow within a chat.
bool closesHistoryGap(MessageId message, MessageId lastSeen);

#endif
