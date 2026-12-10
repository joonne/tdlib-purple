#ifndef _LOGIN_STEP_H
#define _LOGIN_STEP_H

#include <td/telegram/td_api.h>

// Whether an authorization state needs the user, who can only be asked when
// the UI implements input requests (telepathy-haze does not): without them
// an ended session must fail as an authentication error instead of having
// Telegram send login codes nobody can enter.
bool needsSignIn(std::int32_t authorizationStateId, bool canAskUser);

#endif
