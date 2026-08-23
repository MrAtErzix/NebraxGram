#pragma once

#include <QtCore/QObject>
#include <QtCore/QString>

class HistoryItem;

namespace Custom {

class AiIntegration : public QObject {
    Q_OBJECT
public:
    static AiIntegration &instance();

    // Ask AI about text, reply via callback
    void ask(const QString &prompt, Fn<void(QString)> done, Fn<void(QString)> fail);
    void summarizeChat(not_null<HistoryItem*> item, Fn<void(QString)> done, Fn<void(QString)> fail);
    void translateText(const QString &text, const QString &toLang, Fn<void(QString)> done, Fn<void(QString)> fail);

    // Build context menu additions
    static void AddToContextMenu(not_null<HistoryItem*> item, base::flat_map<QString, Fn<void()>> &actions);

private:
    AiIntegration(QObject *parent = nullptr);
    void requestOpenAI(const QString &prompt, const QString &system, Fn<void(QString)> done, Fn<void(QString)> fail);
};

} // namespace Custom
