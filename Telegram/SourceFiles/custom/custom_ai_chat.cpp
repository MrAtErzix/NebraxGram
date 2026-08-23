#include "custom/custom_ai_chat.h"
#include "custom/custom_ai_integration.h"
#include "custom/custom_features.h"
#include "core/application.h"
#include "core/core_settings.h"
#include "data/data_peer.h"
#include "history/history_item.h"
#include "history/history.h"
#include "main/main_session.h"
#include "apiwrap.h"

namespace Custom {

static QString AiChatKey(not_null<PeerData*> peer, const QString &suffix) {
    return u"ai_chat_%1_%2"_q.arg(peer->id.value).arg(suffix);
}

bool IsAiChatEnabled(not_null<PeerData*> peer) {
    return IsAiEnabled() && Core::App().settings().readPref<bool>(AiChatKey(peer, u"enabled"_q).toStdString(), false);
}
void SetAiChatEnabled(not_null<PeerData*> peer, bool enabled) {
    Core::App().settings().writePref<bool>(AiChatKey(peer, u"enabled"_q).toStdString(), enabled);
    Core::App().saveSettingsDelayed();
}
bool IsAiAutoReplyEnabled(not_null<PeerData*> peer) {
    return IsAiChatEnabled(peer) && Core::App().settings().readPref<bool>(AiChatKey(peer, u"autoreply"_q).toStdString(), false);
}
void SetAiAutoReplyEnabled(not_null<PeerData*> peer, bool enabled) {
    Core::App().settings().writePref<bool>(AiChatKey(peer, u"autoreply"_q).toStdString(), enabled);
}
QString AiChatSystemPrompt(not_null<PeerData*> peer) {
    return Core::App().settings().readPref<QString>(AiChatKey(peer, u"prompt"_q).toStdString(), u"Ты — помощник в чате Telegram. Отвечай кратко, дружелюбно, на языке собеседника."_q);
}
void SetAiChatSystemPrompt(not_null<PeerData*> peer, const QString &prompt) {
    Core::App().settings().writePref<QString>(AiChatKey(peer, u"prompt"_q).toStdString(), prompt);
}

void HandleAiChatMessage(not_null<HistoryItem*> item, const QString &text) {
    const auto peer = item->history()->peer;
    if (!IsAiChatEnabled(peer)) return;
    // Strip @ai or /ai prefix
    auto prompt = text;
    if (prompt.startsWith(u"@ai "_q)) prompt = prompt.mid(4);
    else if (prompt.startsWith(u"/ai "_q)) prompt = prompt.mid(4);
    else if (!IsAiAutoReplyEnabled(peer)) return; // only handle explicit @ai if not auto
    const auto sys = AiChatSystemPrompt(peer);
    AiIntegration::instance().ask(prompt, [=](QString reply){
        // Send reply as message from us (or as bot?)
        // Use api to send message to same peer
        const auto history = peer->owner().history(peer->id);
        history->session().api().sendMessage(history, TextWithEntities{ reply });
    }, [](QString err){ qDebug() << "AI chat error" << err; });
}

void HandleIncomingForAi(not_null<HistoryItem*> item) {
    if (item->out()) return;
    const auto peer = item->history()->peer;
    if (!IsAiAutoReplyEnabled(peer)) return;
    const auto text = item->originalText().text;
    if (text.isEmpty() || text.size() > 2000) return;
    // Auto-reply with AI
    HandleAiChatMessage(item, text);
}

} // namespace Custom
