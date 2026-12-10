#include "login-step.h"

bool needsSignIn(std::int32_t authorizationStateId, bool canAskUser)
{
    switch (authorizationStateId) {
    case td::td_api::authorizationStateWaitPhoneNumber::ID:
    case td::td_api::authorizationStateWaitCode::ID:
    case td::td_api::authorizationStateWaitPassword::ID:
    case td::td_api::authorizationStateWaitRegistration::ID:
    case td::td_api::authorizationStateWaitEmailAddress::ID:
    case td::td_api::authorizationStateWaitEmailCode::ID:
    case td::td_api::authorizationStateWaitOtherDeviceConfirmation::ID:
        return !canAskUser;
    default:
        return false;
    }
}
