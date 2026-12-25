#include "message-token-signal.h"

static const char  *signalName   = "message-token";
static const char  *replySignal  = "message-reply-to";
static const char  *showsSignal  = "ui-shows-replies";
static PurplePlugin *signalPlugin = nullptr;

void registerMessageTokenSignal(PurplePlugin *plugin)
{
    signalPlugin = plugin;
    purple_signal_register(plugin, signalName, purple_marshal_VOID__POINTER_POINTER, NULL, 2,
                           purple_value_new(PURPLE_TYPE_SUBTYPE, PURPLE_SUBTYPE_ACCOUNT),
                           purple_value_new(PURPLE_TYPE_STRING));
    purple_signal_register(plugin, replySignal, purple_marshal_VOID__POINTER_POINTER_POINTER_POINTER,
                           NULL, 4, purple_value_new(PURPLE_TYPE_SUBTYPE, PURPLE_SUBTYPE_ACCOUNT),
                           purple_value_new(PURPLE_TYPE_STRING), purple_value_new(PURPLE_TYPE_STRING),
                           purple_value_new(PURPLE_TYPE_STRING));
    purple_signal_register(plugin, showsSignal, purple_marshal_BOOLEAN__POINTER,
                           purple_value_new(PURPLE_TYPE_BOOLEAN), 1,
                           purple_value_new(PURPLE_TYPE_SUBTYPE, PURPLE_SUBTYPE_ACCOUNT));
}

void unregisterMessageTokenSignal(PurplePlugin *plugin)
{
    purple_signal_unregister(plugin, showsSignal);
    purple_signal_unregister(plugin, replySignal);
    purple_signal_unregister(plugin, signalName);
    signalPlugin = nullptr;
}

MessageTokenScope::MessageTokenScope(PurpleAccount *account, const std::string &token)
: m_account(account),
  m_active((signalPlugin != nullptr) && !token.empty())
{
    if (m_active)
        purple_signal_emit(signalPlugin, signalName, m_account, token.c_str());
}

MessageTokenScope::~MessageTokenScope()
{
    if (m_active)
        purple_signal_emit(signalPlugin, signalName, m_account, static_cast<const char *>(NULL));
}

bool uiShowsReplies(PurpleAccount *account)
{
    return signalPlugin && purple_signal_emit_return_1(signalPlugin, showsSignal, account);
}

MessageReplyScope::MessageReplyScope(PurpleAccount *account, const ReplyLink *reply)
: m_account(account),
  m_active((signalPlugin != nullptr) && reply && !reply->token.empty())
{
    if (m_active)
        purple_signal_emit(signalPlugin, replySignal, m_account, reply->token.c_str(),
                           reply->sender.c_str(), reply->text.c_str());
}

MessageReplyScope::~MessageReplyScope()
{
    if (m_active)
        purple_signal_emit(signalPlugin, replySignal, m_account, static_cast<const char *>(NULL),
                           static_cast<const char *>(NULL), static_cast<const char *>(NULL));
}
