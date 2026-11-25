#include "message-token-signal.h"

static const char  *signalName   = "message-token";
static PurplePlugin *signalPlugin = nullptr;

void registerMessageTokenSignal(PurplePlugin *plugin)
{
    signalPlugin = plugin;
    purple_signal_register(plugin, signalName, purple_marshal_VOID__POINTER_POINTER, NULL, 2,
                           purple_value_new(PURPLE_TYPE_SUBTYPE, PURPLE_SUBTYPE_ACCOUNT),
                           purple_value_new(PURPLE_TYPE_STRING));
}

void unregisterMessageTokenSignal(PurplePlugin *plugin)
{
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
