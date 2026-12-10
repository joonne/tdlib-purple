#include "login-step.h"
#include <gtest/gtest.h>

using namespace td::td_api;

TEST(LoginStep, EndedSessionNeedsSignInWhenTheUserCannotBeAsked)
{
    // Sending the phone number would have Telegram send a code on every connect
    EXPECT_TRUE(needsSignIn(authorizationStateWaitPhoneNumber::ID, false));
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
    EXPECT_FALSE(needsSignIn(authorizationStateClosed::ID, false));
}
