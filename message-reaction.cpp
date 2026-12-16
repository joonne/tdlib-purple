#include "message-reaction.h"

#include <algorithm>
#include <cctype>
#include <iterator>


static int64_t senderOf(const td::td_api::MessageSender *sender)
{
    if (!sender)
        return 0;
    if (sender->get_id() == td::td_api::messageSenderUser::ID)
        return static_cast<const td::td_api::messageSenderUser &>(*sender).user_id_;
    return static_cast<const td::td_api::messageSenderChat &>(*sender).chat_id_;
}

static std::string emojiOf(const td::td_api::ReactionType *type)
{
    if (type && (type->get_id() == td::td_api::reactionTypeEmoji::ID))
        return static_cast<const td::td_api::reactionTypeEmoji &>(*type).emoji_;
    if (type && (type->get_id() == td::td_api::reactionTypePaid::ID))
        return "⭐";
    return "";
}


static std::string oneLine(const std::string &text)
{
    std::string result;
    bool        space = false;
    for (char c: text) {
        if (std::isspace(static_cast<unsigned char>(c))) {
            space = !result.empty();
            continue;
        }
        if (space)
            result += ' ';
        space = false;
        result += c;
    }
    return result;
}

std::string snippet(const std::string &text)
{
    const size_t longest = 30;
    std::string  line    = oneLine(text);
    size_t       count   = 0;
    for (size_t i = 0; i < line.size(); i++) {
        // A UTF-8 character starts at every byte that is not a continuation
        if ((static_cast<unsigned char>(line[i]) & 0xC0) == 0x80)
            continue;
        if (count++ == longest) {
            std::string cut = line.substr(0, i);
            while (!cut.empty() && (cut.back() == ' '))
                cut.pop_back();
            return cut + "…";
        }
    }
    return line;
}

std::vector<Reaction> addedSince(const td::td_api::addedReactions &added, int32_t since)
{
    std::vector<const td::td_api::addedReaction *> fresh;
    for (const auto &reaction: added.reactions_)
        if (reaction && !reaction->is_outgoing_ && (reaction->date_ > since))
            fresh.push_back(reaction.get());
    std::stable_sort(fresh.begin(), fresh.end(),
                     [](const td::td_api::addedReaction *a, const td::td_api::addedReaction *b) {
                         return a->date_ < b->date_;
                     });
    std::vector<Reaction> result;
    for (const td::td_api::addedReaction *reaction: fresh)
        result.push_back({senderOf(reaction->sender_id_.get()), emojiOf(reaction->type_.get())});
    return result;
}

int32_t latestAdded(const td::td_api::addedReactions &added)
{
    int32_t latest = 0;
    for (const auto &reaction: added.reactions_)
        if (reaction)
            latest = std::max(latest, reaction->date_);
    return latest;
}

std::vector<ReactionSummary> summaryOf(const td::td_api::messageReactions &reactions)
{
    std::vector<ReactionSummary> result;
    for (const auto &reaction: reactions.reactions_) {
        if (!reaction)
            continue;
        ReactionSummary summary{emojiOf(reaction->type_.get()), reaction->total_count_, {},
                                reaction->is_chosen_};
        for (const auto &sender: reaction->recent_sender_ids_)
            summary.recent.push_back(senderOf(sender.get()));
        result.push_back(summary);
    }
    return result;
}

static const ReactionSummary *summaryFor(const std::vector<ReactionSummary> &summaries,
                                         const std::string &emoji)
{
    auto found = std::find_if(summaries.begin(), summaries.end(),
                              [&emoji](const ReactionSummary &summary) { return summary.emoji == emoji; });
    return (found != summaries.end()) ? &*found : nullptr;
}

std::vector<Reaction> reactionsAdded(const std::vector<ReactionSummary> &before,
                                     const std::vector<ReactionSummary> &after, int64_t self)
{
    std::vector<Reaction> result;
    for (const ReactionSummary &now: after) {
        const ReactionSummary *then = summaryFor(before, now.emoji);
        std::vector<int64_t> named;
        for (int64_t sender: now.recent)
            if (!then || (std::find(then->recent.begin(), then->recent.end(), sender) == then->recent.end()))
                named.push_back(sender);
        for (int64_t sender: named)
            if (sender != self)
                result.push_back({sender, now.emoji});
        // Ours, unnamed, grows the count too
        const int32_t ours = (now.chosen && !(then && then->chosen)) ? 1 : 0;
        if (named.empty() && (now.count - ours > (then ? then->count : 0)))
            result.push_back({0, now.emoji});
    }
    return result;
}

static bool names(const std::vector<ReactionSummary> &summaries, int64_t sender)
{
    return std::any_of(summaries.begin(), summaries.end(), [sender](const ReactionSummary &summary) {
        return std::find(summary.recent.begin(), summary.recent.end(), sender) != summary.recent.end();
    });
}

std::vector<int64_t> reactionsRemoved(const std::vector<ReactionSummary> &before,
                                      const std::vector<ReactionSummary> &after, int64_t self)
{
    std::vector<int64_t> result;
    for (const ReactionSummary &now: after)
        if (now.count != int32_t(now.recent.size()))
            return result;
    for (const ReactionSummary &then: before)
        for (int64_t sender: then.recent)
            if ((sender != self) && !names(after, sender) &&
                (std::find(result.begin(), result.end(), sender) == result.end()))
                result.push_back(sender);
    return result;
}

static std::string chosenEmoji(const std::vector<ReactionSummary> &summaries)
{
    auto chosen = std::find_if(summaries.begin(), summaries.end(),
                               [](const ReactionSummary &summary) { return summary.chosen; });
    return (chosen != summaries.end()) ? chosen->emoji : std::string();
}

OwnReaction ownReaction(const std::vector<ReactionSummary> &before,
                        const std::vector<ReactionSummary> &after, bool first)
{
    const std::string now = chosenEmoji(after);
    const bool changed    = first ? !now.empty() : (now != chosenEmoji(before));
    return OwnReaction{changed, changed ? now : std::string()};
}
