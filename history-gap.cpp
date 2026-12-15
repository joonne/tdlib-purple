#include "history-gap.h"

bool closesHistoryGap(MessageId message, MessageId lastSeen)
{
    return lastSeen.valid() && !(lastSeen < message);
}
