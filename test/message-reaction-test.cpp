#include "message-reaction.h"
#include <gtest/gtest.h>

// The reaction line quotes the start of our message, on one line.
TEST(Snippet, KeepsAShortMessageOnOneLine)
{
    EXPECT_EQ("See you at seven", snippet("See you\n  at seven "));
}

// Cut by characters, not bytes, so that ä and emoji stay whole.
TEST(Snippet, CutsALongMessageAtThirtyCharacters)
{
    EXPECT_EQ("Mennään äidin luo kahvilaan ja…",
              snippet("Mennään äidin luo kahvilaan ja sitten kotiin"));
}

static td::td_api::object_ptr<td::td_api::addedReaction>
added(int64_t user, const char *emoji, int32_t date, bool outgoing = false)
{
    auto reaction = td::td_api::make_object<td::td_api::addedReaction>();
    reaction->sender_id_   = td::td_api::make_object<td::td_api::messageSenderUser>(user);
    reaction->type_        = td::td_api::make_object<td::td_api::reactionTypeEmoji>(emoji);
    reaction->date_        = date;
    reaction->is_outgoing_ = outgoing;
    return reaction;
}

// The list holds every reaction to the message: those dated after the last
// one shown are new. Ours are not news to us.
TEST(AddedSince, AreOthersReactionsAfterTheLastShownOldestFirst)
{
    td::td_api::addedReactions list;
    list.reactions_.push_back(added(8, "❤", 300));
    list.reactions_.push_back(added(7, "👍", 100));
    list.reactions_.push_back(added(9, "😂", 200));
    list.reactions_.push_back(added(1, "👍", 250, true));

    EXPECT_EQ((std::vector<Reaction>{{9, "😂"}, {8, "❤"}}), addedSince(list, 150));
    EXPECT_EQ(300, latestAdded(list));
}

static td::td_api::object_ptr<td::td_api::messageReaction>
counted(const char *emoji, int32_t count, std::vector<int64_t> recent, bool chosen = false)
{
    auto reaction = td::td_api::make_object<td::td_api::messageReaction>();
    reaction->type_        = td::td_api::make_object<td::td_api::reactionTypeEmoji>(emoji);
    reaction->total_count_ = count;
    reaction->is_chosen_   = chosen;
    for (int64_t user: recent)
        reaction->recent_sender_ids_.push_back(td::td_api::make_object<td::td_api::messageSenderUser>(user));
    return reaction;
}

// Without the full list, the message's counts and recent reactors tell what
// changed: a new reactor by name, else "someone" for a grown count; never us.
TEST(ReactionsAdded, NameNewReactorsAndCountTheRest)
{
    const int64_t self = 1;
    td::td_api::messageReactions before;
    before.reactions_.push_back(counted("👍", 1, {7}));
    td::td_api::messageReactions after;
    after.reactions_.push_back(counted("👍", 2, {8, 7}));
    after.reactions_.push_back(counted("❤", 1, {}));
    after.reactions_.push_back(counted("😂", 1, {self}));

    EXPECT_EQ((std::vector<Reaction>{{8, "👍"}, {0, "❤"}}),
              reactionsAdded(summaryOf(before), summaryOf(after), self));
}

// A reactor named before is gone when the message's reactors are all named
// now and they are not among them. Changing one's emoji is no removal, and
// ours are not news to us.
TEST(ReactionsRemoved, AreNamedReactorsNoLongerThere)
{
    const int64_t self = 1;
    td::td_api::messageReactions before;
    before.reactions_.push_back(counted("👍", 2, {7, 8}));
    before.reactions_.push_back(counted("❤", 1, {9}));
    before.reactions_.push_back(counted("😂", 1, {self}));
    td::td_api::messageReactions after;
    after.reactions_.push_back(counted("👍", 1, {7}));
    after.reactions_.push_back(counted("😮", 1, {9}));

    EXPECT_EQ((std::vector<int64_t>{8}), reactionsRemoved(summaryOf(before), summaryOf(after), self));
}

// A recent list cut short may have only dropped the reactor.
TEST(ReactionsRemoved, AreUnknownWhileSomeReactorsAreUnnamed)
{
    td::td_api::messageReactions before;
    before.reactions_.push_back(counted("👍", 2, {7, 8}));
    td::td_api::messageReactions after;
    after.reactions_.push_back(counted("👍", 4, {9, 10, 7}));

    EXPECT_EQ(std::vector<int64_t>(), reactionsRemoved(summaryOf(before), summaryOf(after), 1));
}

// Telegram marks the reaction we chose, wherever we chose it, named among
// the reactors or not: ours goes on the message as on the device that made
// it, and its taking away (no emoji) too.
TEST(OwnReaction, IsTheChosenEmojiWhenItChanged)
{
    td::td_api::messageReactions none;
    none.reactions_.push_back(counted("👍", 1, {7}));
    td::td_api::messageReactions liked;
    liked.reactions_.push_back(counted("👍", 2, {7}, true));
    td::td_api::messageReactions loved;
    loved.reactions_.push_back(counted("👍", 1, {7}));
    loved.reactions_.push_back(counted("❤", 1, {}, true));

    EXPECT_EQ((OwnReaction{true, "👍"}), ownReaction(summaryOf(none), summaryOf(liked), false));
    EXPECT_EQ((OwnReaction{true, "❤"}), ownReaction(summaryOf(liked), summaryOf(loved), false));
    EXPECT_EQ((OwnReaction{true, ""}), ownReaction(summaryOf(loved), summaryOf(none), false));
    EXPECT_EQ((OwnReaction{false, ""}), ownReaction(summaryOf(liked), summaryOf(liked), false));
}

// A message first seen now may have had our reaction all along: telling it
// again changes nothing, but telling its absence would for every message.
TEST(OwnReaction, OnAMessageFirstSeenIsTheChosenOneOnly)
{
    td::td_api::messageReactions none;
    none.reactions_.push_back(counted("👍", 1, {7}));
    td::td_api::messageReactions liked;
    liked.reactions_.push_back(counted("👍", 2, {7}, true));

    EXPECT_EQ((OwnReaction{true, "👍"}), ownReaction({}, summaryOf(liked), true));
    EXPECT_EQ((OwnReaction{false, ""}), ownReaction({}, summaryOf(none), true));
}

// A count grown by our own reaction, unnamed among the recent reactors, is
// no one else's.
TEST(ReactionsAdded, LeaveOutOursWhenUnnamed)
{
    const int64_t self = 1;
    td::td_api::messageReactions before;
    before.reactions_.push_back(counted("👍", 3, {7, 8, 9}));
    td::td_api::messageReactions after;
    after.reactions_.push_back(counted("👍", 4, {7, 8, 9}, true));

    EXPECT_EQ(std::vector<Reaction>(), reactionsAdded(summaryOf(before), summaryOf(after), self));
}
