#pragma once
#include <QtCore/QString>

namespace Window { class SessionController; }

namespace Custom {

// Bot API key auth like Telegraph / BotFather
// Allows login as bot using bot token (auth.importBotAuthorization)
// Token format: 123456:ABC-DEF...

void ShowBotAuthBox(not_null<Window::SessionController*> controller);
[[nodiscard]] bool IsValidBotToken(const QString &token);
void ImportBotAuthorization(const QString &token, Fn<void(QString)> done, Fn<void(QString)> fail);

// For settings UI: last used token (masked)
[[nodiscard]] QString LastBotTokenMasked();
void SetLastBotToken(const QString &token);

} // namespace Custom
