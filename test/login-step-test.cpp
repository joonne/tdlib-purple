#include "login-step.h"
#include <gtest/gtest.h>

using namespace td::td_api;

TEST(LoginStep, EndedSessionNeedsSignInWhenTheUserCannotBeAsked)
{
    // Sending the phone number would have Telegram send a code on every connect
    EXPECT_TRUE(needsSignIn(authorizationStateWaitPhoneNumber::ID, false));
}

TEST(LoginStep, SessionEndedElsewhereNeedsSignIn)
{
    // The plugin closes TDLib only after detaching from it, so a close that
    // reaches it was TDLib's own, after the session ended elsewhere. A fact
    // about the account, not the UI: one that can ask is told as well, and
    // asks for the code when the user reconnects.
    EXPECT_TRUE(needsSignIn(authorizationStateClosed::ID, false));
    EXPECT_TRUE(needsSignIn(authorizationStateClosed::ID, true));
}

TEST(LoginStep, LoggingOutProceeds)
{
    // TDLib deletes the ended session only on reaching Closed; closing it
    // before that leaves it logging out again at every start.
    EXPECT_FALSE(needsSignIn(authorizationStateLoggingOut::ID, false));
    EXPECT_FALSE(needsSignIn(authorizationStateLoggingOut::ID, true));
}

TEST(LoginStep, EveryUserStepNeedsSignInWhenTheUserCannotBeAsked)
{
    for (std::int32_t id: {authorizationStateWaitCode::ID, authorizationStateWaitPassword::ID,
                           authorizationStateWaitRegistration::ID, authorizationStateWaitEmailAddress::ID,
                           authorizationStateWaitEmailCode::ID,
                           authorizationStateWaitOtherDeviceConfirmation::ID})
        EXPECT_TRUE(needsSignIn(id, false)) << id;
}

TEST(LoginStep, UserStepsProceedWhenTheUserCanBeAsked)
{
    EXPECT_FALSE(needsSignIn(authorizationStateWaitPhoneNumber::ID, true));
    EXPECT_FALSE(needsSignIn(authorizationStateWaitCode::ID, true));
}

TEST(LoginStep, StepsWithoutTheUserProceed)
{
    EXPECT_FALSE(needsSignIn(authorizationStateWaitTdlibParameters::ID, false));
    EXPECT_FALSE(needsSignIn(authorizationStateReady::ID, false));
}
