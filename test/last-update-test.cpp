#include "last-update.h"
#include <gtest/gtest.h>

using namespace td::td_api;

TEST(LastUpdate, ClosedIsLast)
{
    EXPECT_TRUE(isLastUpdate(updateAuthorizationState(make_object<authorizationStateClosed>())));
}

TEST(LastUpdate, EarlierUpdatesAreNotLast)
{
    // TDLib deletes an ended session between these and Closed
    EXPECT_FALSE(isLastUpdate(updateAuthorizationState(make_object<authorizationStateLoggingOut>())));
    EXPECT_FALSE(isLastUpdate(updateAuthorizationState(make_object<authorizationStateClosing>())));
    EXPECT_FALSE(isLastUpdate(updateAuthorizationState()));
    EXPECT_FALSE(isLastUpdate(updateConnectionState(make_object<connectionStateReady>())));
}
