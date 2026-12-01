#ifndef DICTAPI_H
#define DICTAPI_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QThread>
#include <QVariantMap>
#include <QStringList>

class GetDBusTranslate : public QThread
{
    Q_OBJECT

public:
    GetDBusTranslate(const QString &text, const QString &to, QObject *parent = nullptr);

    void run() override;

signals:
    void translateResult(const QString &text);
    void failed(const QString &message);

private:
    QString m_text;
    QString m_to;
};

class DictApi : public QObject
{
    Q_OBJECT

public:
    static DictApi *instance();

    explicit DictApi(QObject *parent = nullptr);
    ~DictApi() override;

    Q_INVOKABLE void queryWord(const QString &text);
    Q_INVOKABLE void suggest(const QString &text);
    Q_INVOKABLE void translate(const QString &text, const QString &to);
    Q_INVOKABLE void queryDaily();
    Q_INVOKABLE void speak(const QString &text);

signals:
    void searchFinished(const QVariantMap &result);
    void suggestFinished(const QStringList &list);
    void dailyFinished(const QVariantMap &result);
    void translateFinished(const QString &result);
    void requestFailed(const QString &message);

private slots:
    void handleQueryWordFinished();
    void handleQueryDailyFinished();
    void handleDailyImageFinished();
    void handleSuggestFinished();

private:
    QNetworkAccessManager *m_http;
    QVariantMap m_pendingDaily;

    Q_DISABLE_COPY(DictApi)
};

#endif // DICTAPI_H
