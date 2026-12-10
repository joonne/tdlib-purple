#include "last-update.h"

bool isLastUpdate(const td::td_api::Object &update)
{
    if (update.get_id() != td::td_api::updateAuthorizationState::ID)
        return false;
    auto &authState = static_cast<const td::td_api::updateAuthorizationState &>(update);
    return authState.authorization_state_ &&
           (authState.authorization_state_->get_id() == td::td_api::authorizationStateClosed::ID);
}
