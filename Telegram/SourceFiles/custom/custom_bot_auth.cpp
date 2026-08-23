#include "custom/custom_bot_auth.h"
#include "core/application.h"
#include "core/core_settings.h"
#include "window/window_session_controller.h"
#include "main/main_domain.h"
#include "main/main_account.h"
#include "mtproto/mtp_instance.h"
#include "apiwrap.h"
#include "ui/layers/generic_box.h"
#include "ui/widgets/input_fields.h"
#include "ui/widgets/labels.h"
#include "lang/lang_keys.h"
#include "styles/style_layers.h"

namespace Custom {

static constexpr auto kBotTokenKey = std::string_view("custom_bot_token");

QString LastBotTokenMasked() {
    auto t = Core::App().settings().readPref<QString>(kBotTokenKey, QString());
    if (t.isEmpty()) return QString();
    const auto parts = t.split(':');
    if (parts.size()!=2) return u"***"_q;
    return parts[0] + u":***"_q;
}
void SetLastBotToken(const QString &token) {
    Core::App().settings().writePref<QString>(kBotTokenKey, token);
}
bool IsValidBotToken(const QString &token) {
    // 6-10 digits, colon, 35 chars base64url
    const auto idx = token.indexOf(':');
    if (idx < 3 || idx > 12) return false;
    const auto left = token.left(idx);
    const auto right = token.mid(idx+1);
    if (right.size() < 30 || right.size() > 50) return false;
    for (auto c : left) if (!c.isDigit()) return false;
    return true;
}

void ImportBotAuthorization(const QString &token, Fn<void(QString)> done, Fn<void(QString)> fail) {
    // Need api_id/api_hash from build config (TDESKTOP_API_ID/HASH)
    // For Telegraph-like flow, use same api_id/hash as app
    const auto apiId = []{
#ifdef TDESKTOP_API_ID
        return TDESKTOP_API_ID;
#else
        return 0;
#endif
    }();
    // Fallback: try to get from Core::App domain? Use 0 if not available – server will reject but we try
    const auto apiHash = QString(
#ifdef TDESKTOP_API_HASH
        TDESKTOP_API_HASH
#else
        ""
#endif
    );
    if (!IsValidBotToken(token)) {
        if (fail) fail(u"Неверный формат токена. Пример: 123456:ABC-DEF1234ghIkl-zyx57W2v1u123ew11"_q);
        return;
    }
    // Use main account'smtp instance? Need to call via main domain's active account
    auto &domain = Core::App().domain();
    auto *account = domain.activeAccount();
    if (!account) { if (fail) fail(u"Нет активного аккаунта"_q); return; }
    // Call auth.importBotAuthorization via MTP
    // Note: This is MTProto method, not Bot API HTTP. It logs in as bot.
    account->mtp().request(MTPauth_ImportBotAuthorization(
        MTP_flags(0), MTP_int(apiId), MTP_string(apiHash), MTP_string(token)
    )).done([=](const MTPauth_Authorization &result, mtpRequestId) {
        result.match([&](const MTPDauth_authorization &data){
            SetLastBotToken(token);
            Core::App().saveSettingsDelayed();
            if (done) done(u"Успешно авторизован как бот: "_q + QString::number(data.vuser().data().vfirst_name().v.size()));
            // Restart to load bot session
            Core::Restart();
        }, [&](const MTPDauth_authorizationSignUpRequired &){
            if (fail) fail(u"SignUpRequired — токен неверен"_q);
        });
    }).fail([=](const MTP::Error &err, mtpRequestId){
        if (fail) fail(u"Ошибка: "_q + err.type());
    }).send();
}

void ShowBotAuthBox(not_null<Window::SessionController*> controller) {
    controller->show(Box([=](not_null<Ui::GenericBox*> box){
        box->setTitle(u"Авторизация бота (как Telegraph)"_q);
        box->addRow(object_ptr<Ui::FlatLabel>(box, u"Введите Bot Token от @BotFather.\nПосле входа клиент будет работать как бот (ограниченный API, без звонков)."_q, st::boxLabel));
        const auto field = box->addRow(object_ptr<Ui::InputField>(box, st::defaultInputField, rpl::single(u"123456:ABC-..."_q), LastBotTokenMasked().isEmpty() ? QString() : u""_q));
        field->setPlaceholder(u"Bot Token"_q);
        const auto status = box->addRow(object_ptr<Ui::FlatLabel>(box, u""_q, st::boxLabel));
        status->setTextColorOverride(QColor(200,0,0));
        box->addButton(tr::lng_box_ok(), [=]{
            const auto token = field->getLastText().trimmed();
            if (!IsValidBotToken(token)) { status->setText(u"Неверный токен"_q); return; }
            status->setText(u"Подключение..."_q);
            ImportBotAuthorization(token, [=](QString ok){
                status->setTextColorOverride(QColor(0,150,0));
                status->setText(ok);
                Core::App().saveSettingsDelayed();
            }, [=](QString err){
                status->setTextColorOverride(QColor(200,0,0));
                status->setText(err);
            });
        });
        box->addButton(tr::lng_cancel(), [=]{ box->closeBox(); });
        if (!LastBotTokenMasked().isEmpty()) {
            box->addRow(object_ptr<Ui::FlatLabel>(box, u"Последний: "_q + LastBotTokenMasked(), st::boxLabel));
        }
    }));
}

} // namespace Custom
