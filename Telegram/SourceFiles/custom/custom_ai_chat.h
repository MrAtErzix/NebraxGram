#pragma once
#include <QtCore/QString>

class HistoryItem;
class PeerData;

namespace Custom {

// Per-chat AI integration
// Allows @ai prompt, auto-reply, summarize etc per dialog

[[nodiscard]] bool IsAiChatEnabled(not_null<PeerData*> peer);
void SetAiChatEnabled(not_null<PeerData*> peer, bool enabled);
[[nodiscard]] bool IsAiAutoReplyEnabled(not_null<PeerData*> peer);
void SetAiAutoReplyEnabled(not_null<PeerData*> peer, bool enabled);

// Call when user sends "@ai ..." or when enabled for auto
void HandleAiChatMessage(not_null<HistoryItem*> item, const QString &text);
void HandleIncomingForAi(not_null<HistoryItem*> item); // called for new incoming, triggers auto-reply if enabled

// For compose: expand "/ai " -> AI rewrite etc
[[nodiscard]] QString AiChatSystemPrompt(not_null<PeerData*> peer);
void SetAiChatSystemPrompt(not_null<PeerData*> peer, const QString &prompt);

} // namespace Custom
