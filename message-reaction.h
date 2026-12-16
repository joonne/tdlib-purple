#ifndef _MESSAGE_REACTION_H
#define _MESSAGE_REACTION_H

#include <td/telegram/td_api.h>
#include <stdint.h>
#include <string>
#include <vector>

// A reaction to a message: who reacted (a user or chat ID), and
// how (an emoji, ⭐ for a paid one, or empty for a custom emoji).
struct Reaction {
    int64_t     sender;
    std::string emoji;

    bool operator==(const Reaction &other) const
    {
        return (sender == other.sender) && (emoji == other.emoji);
    }
};

// Others' reactions in the list dated after since, oldest first.
std::vector<Reaction> addedSince(const td::td_api::addedReactions &added, int32_t since);
// The date of the latest reaction in the list, or 0.
int32_t latestAdded(const td::td_api::addedReactions &added);

// One emoji's reactions to a message: how many, the latest reactors when
// TDLib names them, and whether ours is among them.
struct ReactionSummary {
    std::string          emoji;
    int32_t              count;
    std::vector<int64_t> recent;
    bool                 chosen;

    bool operator==(const ReactionSummary &other) const
    {
        return (emoji == other.emoji) && (count == other.count) && (recent == other.recent) &&
               (chosen == other.chosen);
    }
};
std::vector<ReactionSummary> summaryOf(const td::td_api::messageReactions &reactions);

// Reactions added between two summaries of a message: each new named
// reactor but self, and for an emoji whose count grew with no new name and
// not by ours, an unnamed one (sender 0).
std::vector<Reaction> reactionsAdded(const std::vector<ReactionSummary> &before,
                                     const std::vector<ReactionSummary> &after, int64_t self);

// Reactors named before who took their reaction away: known only when every
// reactor is named now. Self is left out.
std::vector<int64_t> reactionsRemoved(const std::vector<ReactionSummary> &before,
                                      const std::vector<ReactionSummary> &after, int64_t self);

// Our reaction to a message, made on any device: whether it changed between
// two summaries, and to which emoji (empty when taken away). On a message
// first seen, only a reaction there counts as a change.
struct OwnReaction {
    bool        changed;
    std::string emoji;

    bool operator==(const OwnReaction &other) const
    {
        return (changed == other.changed) && (emoji == other.emoji);
    }
};

OwnReaction ownReaction(const std::vector<ReactionSummary> &before,
                        const std::vector<ReactionSummary> &after, bool first);

// The start of a message on one line: whitespace collapsed, and cut after
// 30 characters with "…".
std::string snippet(const std::string &text);

#endif
