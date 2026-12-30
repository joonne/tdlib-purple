#include "chat-opening.h"
#include <gtest/gtest.h>

using namespace td::td_api;

TEST(ChatOpening, TellsTdlibTheChatIsOpen)
{
    chat group;
    group.id_   = -1001;
    group.type_ = make_object<chatTypeSupergroup>(1001, false);
    EXPECT_EQ(-1001, chatOpening(group).open->chat_id_);
}

TEST(ChatOpening, AsksForASupergroupsFullInfo)
{
    chat group;
    group.id_   = -1001;
    group.type_ = make_object<chatTypeSupergroup>(1001, false);
    ChatOpening opening = chatOpening(group);
    ASSERT_NE(nullptr, opening.supergroupInfo);
    EXPECT_EQ(1001, opening.supergroupInfo->supergroup_id_);
}

TEST(ChatOpening, AsksForABasicGroupsFullInfo)
{
    chat group;
    group.id_   = -42;
    group.type_ = make_object<chatTypeBasicGroup>(42);
    ChatOpening opening = chatOpening(group);
    ASSERT_NE(nullptr, opening.basicGroupInfo);
    EXPECT_EQ(42, opening.basicGroupInfo->basic_group_id_);
}

TEST(ChatOpening, ClosingTellsTdlibTheChatIsClosed)
{
    chat group;
    group.id_ = -1001;
    EXPECT_EQ(-1001, chatClosing(group)->chat_id_);
}
