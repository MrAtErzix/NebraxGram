#include "custom/custom_ai_integration.h"
#include "custom/custom_features.h"
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QJsonArray>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkRequest>
#include <QtNetwork/QNetworkReply>

namespace Custom {

AiIntegration &AiIntegration::instance() {
    static AiIntegration inst;
    return inst;
}

AiIntegration::AiIntegration(QObject *parent) : QObject(parent) {}

void AiIntegration::requestOpenAI(const QString &prompt, const QString &system, Fn<void(QString)> done, Fn<void(QString)> fail) {
    if (!IsAiEnabled() || GetAiApiKey().isEmpty()) {
        if (fail) fail(u"AI disabled or no API key. Set in Settings > Custom"_q);
        return;
    }
    QJsonObject msgSystem{
        { u"role"_q, u"system"_q },
        { u"content"_q, system.isEmpty() ? u"You are a helpful assistant integrated into Telegram Desktop."_q : system }
    };
    QJsonObject msgUser{
        { u"role"_q, u"user"_q },
        { u"content"_q, prompt }
    };
    QJsonObject body{
        { u"model"_q, GetAiModel() },
        { u"messages"_q, QJsonArray{ msgSystem, msgUser } },
        { u"temperature"_q, 0.7 }
    };
    QNetworkRequest req(QUrl(GetAiApiUrl()));
    req.setHeader(QNetworkRequest::ContentTypeHeader, u"application/json"_q);
    req.setRawHeader("Authorization", ("Bearer " + GetAiApiKey()).toUtf8());
    auto *manager = new QNetworkAccessManager(this);
    auto *reply = manager->post(req, QJsonDocument(body).toJson());
    connect(reply, &QNetworkReply::finished, this, [=] {
        reply->deleteLater();
        manager->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            if (fail) fail(reply->errorString());
            return;
        }
        const auto doc = QJsonDocument::fromJson(reply->readAll());
        const auto choices = doc.object().value(u"choices"_q).toArray();
        if (choices.isEmpty()) {
            if (fail) fail(u"No choices"_q);
            return;
        }
        const auto content = choices.first().toObject().value(u"message"_q).toObject().value(u"content"_q).toString();
        if (done) done(content);
    });
}

void AiIntegration::ask(const QString &prompt, Fn<void(QString)> done, Fn<void(QString)> fail) {
    requestOpenAI(prompt, QString(), std::move(done), std::move(fail));
}

void AiIntegration::summarizeChat(not_null<HistoryItem*> item, Fn<void(QString)> done, Fn<void(QString)> fail) {
    // For demo, just send first 2000 chars of text
    const auto text = item->originalText().text;
    const auto prompt = u"Summarize this message in 2-3 sentences:\n"_q + text.mid(0, 2000);
    requestOpenAI(prompt, u"You are a summarizer"_q, std::move(done), std::move(fail));
}

void AiIntegration::translateText(const QString &text, const QString &toLang, Fn<void(QString)> done, Fn<void(QString)> fail) {
    const auto prompt = u"Translate to %1:\n%2"_q.arg(toLang, text.mid(0, 3000));
    requestOpenAI(prompt, u"You are a translator. Only output translation."_q, std::move(done), std::move(fail));
}

void AiIntegration::AddToContextMenu(not_null<HistoryItem*> item, base::flat_map<QString, Fn<void()>> &actions) {
    if (!IsAiEnabled()) return;
    // Caller will merge these into real menu
    actions.emplace(u"Ask AI"_q, [=] {
        instance().ask(item->originalText().text.mid(0, 4000), [](QString res) {
            // show via toast? For now log
            qDebug() << "AI reply:" << res;
        }, [](QString err) {
            qDebug() << "AI error:" << err;
        });
    });
}

} // namespace Custom
