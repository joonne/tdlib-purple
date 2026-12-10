#ifndef _LOGIN_STEP_H
#define _LOGIN_STEP_H

#include <td/telegram/td_api.h>

// Whether an authorization state must fail the connection as an
// authentication error: a session ended elsewhere always, once TDLib has
// closed and deleted it, and a login step when the UI does not implement input
// requests (telepathy-haze), instead of having Telegram send login codes
// nobody can enter.
bool needsSignIn(std::int32_t authorizationStateId, bool canAskUser);

#endif
