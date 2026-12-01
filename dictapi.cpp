#include "dictapi.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QUrl>
#include <QUrlQuery>
#include <QtConcurrent>

#define TRANSLATEDBUS_DESTINATION "com.gxde.daemon.ai.translate"
#define TRANSLATEDBUS_PATH "/com/gxde/daemon/ai/translate"
#define TRANSLATEDBUS_INTERFACE "com.gxde.daemon.ai.translate"

static DictApi *INSTANCE = nullptr;

DictApi *DictApi::instance()
{
    if (!INSTANCE) {
        INSTANCE = new DictApi;
    }
    return INSTANCE;
}

DictApi::DictApi(QObject *parent)
    : QObject(parent),
      m_http(new QNetworkAccessManager(this))
{
}

DictApi::~DictApi()
{
}

void DictApi::queryWord(const QString &text)
{
    QUrl url("http://dict.youdao.com/jsonresult");
    QUrlQuery query;
    query.addQueryItem("q", text);
    query.addQueryItem("type", "1");
    query.addQueryItem("client", "deskdict");
    query.addQueryItem("keyfrom", "deskdict_deepin");
    query.addQueryItem("pos", "-1");
    query.addQueryItem("len", "eng");
    url.setQuery(query.toString(QUrl::FullyEncoded));

    QNetworkReply *reply = m_http->get(QNetworkRequest(url));
    connect(reply, &QNetworkReply::finished, this, &DictApi::handleQueryWordFinished);
}

void DictApi::suggest(const QString &text)
{
    QUrl url("http://dict.youdao.com/suggest");
    QUrlQuery query;
    query.addQueryItem("type", "DESKDICT");
    query.addQueryItem("client", "deskdict");
    query.addQueryItem("keyfrom", "deskdict_deepin");
    query.addQueryItem("num", "4");
    query.addQueryItem("q", text);
    query.addQueryItem("ver", "2.0");
    query.addQueryItem("le", "eng");
    query.addQueryItem("doctype", "json");
    url.setQuery(query.toString(QUrl::FullyEncoded));

    QNetworkReply *reply = m_http->get(QNetworkRequest(url));
    connect(reply, &QNetworkReply::finished, this, &DictApi::handleSuggestFinished);
}

GetDBusTranslate::GetDBusTranslate(const QString &text, const QString &to, QObject *parent)
    : QThread(parent), m_text(text), m_to(to)
{
}

void GetDBusTranslate::run()
{
    QDBusMessage call = QDBusMessage::createMethodCall(TRANSLATEDBUS_DESTINATION,
                                                       TRANSLATEDBUS_PATH,
                                                       TRANSLATEDBUS_INTERFACE,
                                                       "Translate");
    call << m_text << m_to;
    const QDBusMessage reply = QDBusConnection::sessionBus().call(call);

    if (reply.type() == QDBusMessage::ErrorMessage || reply.arguments().isEmpty()) {
        emit failed(reply.errorMessage().isEmpty() ? QStringLiteral("翻译服务不可用")
                                                   : reply.errorMessage());
        return;
    }
    emit translateResult(reply.arguments().first().toString());
}

void DictApi::translate(const QString &text, const QString &to)
{
    auto *worker = new GetDBusTranslate(text, to, this);
    connect(worker, &GetDBusTranslate::translateResult,
            this, &DictApi::translateFinished);
    connect(worker, &GetDBusTranslate::failed, this, &DictApi::requestFailed);
    connect(worker, &QThread::finished, worker, &QObject::deleteLater);
    worker->start();
}

void DictApi::queryDaily()
{
    QUrl url("http://dict.youdao.com/infoline/style/cardList");
    QUrlQuery query;
    query.addQueryItem("apiversion", "3.0");
    query.addQueryItem("client", "deskdict");
    query.addQueryItem("style", "daily");
    query.addQueryItem("lastId", "0");
    query.addQueryItem("keyfrom", "deskdict.8.1.2.0");
    query.addQueryItem("size", "1");
    url.setQuery(query.toString(QUrl::FullyEncoded));

    QNetworkReply *reply = m_http->get(QNetworkRequest(url));
    connect(reply, &QNetworkReply::finished, this, &DictApi::handleQueryDailyFinished);
}

void DictApi::speak(const QString &text)
{
    if (text.trimmed().isEmpty()) {
        return;
    }

    QDBusMessage call = QDBusMessage::createMethodCall("com.gxde.daemon.ai.speaker",
                                                       "/com/gxde/daemon/ai/speaker",
                                                       "com.gxde.daemon.ai.speaker",
                                                       "TextToSpeech");
    call << text;
    const auto future = QtConcurrent::run([call]() {
        QDBusConnection::sessionBus().call(call);
    });
    Q_UNUSED(future)
}

void DictApi::handleQueryWordFinished()
{
    auto *reply = qobject_cast<QNetworkReply *>(sender());
    if (!reply) {
        return;
    }
    reply->deleteLater();

    if (reply->error() != QNetworkReply::NoError) {
        emit requestFailed(reply->errorString());
        return;
    }

    const QJsonObject object = QJsonDocument::fromJson(reply->readAll()).object();
    if (object.isEmpty()) {
        emit requestFailed(tr("未查询到结果"));
        return;
    }

    QString basicHtml;
    QStringList basic;
    const QJsonArray explains = object.value("basic").toArray();
    for (const QJsonValue &value : explains) {
        const QString explain = value.toString();
        basic << explain;
        basicHtml += explain + "<br>";
    }

    QStringList web;
    QString webHtml;
    const QJsonArray webRefs = object.value("web").toArray();
    for (const QJsonValue &value : webRefs) {
        const QJsonObject entry = value.toObject();
        if (entry.isEmpty()) {
            continue;
        }
        const QString key = entry.keys().first();
        const QJsonArray translations = entry.value(key).toArray();
        for (const QJsonValue &translation : translations) {
            const QString line = QStringLiteral("• %1 : %2").arg(key, translation.toString());
            web << line;
            webHtml += line + "<br>";
        }
    }
    if (!webHtml.isEmpty()) {
        basicHtml += "<b>网络释义</b><br>" + webHtml;
    }

    QVariantMap result;
    result["word"] = object.value("rq").toString();
    result["uk"] = object.value("uksm").toString();
    result["us"] = object.value("ussm").toString();
    result["basic"] = basic;
    result["web"] = web;
    result["basicHtml"] = basicHtml;

    emit searchFinished(result);
}

void DictApi::handleQueryDailyFinished()
{
    auto *reply = qobject_cast<QNetworkReply *>(sender());
    if (!reply) {
        return;
    }
    reply->deleteLater();

    if (reply->error() != QNetworkReply::NoError) {
        emit requestFailed(reply->errorString());
        return;
    }

    const QJsonArray array = QJsonDocument::fromJson(reply->readAll()).array();
    if (array.isEmpty()) {
        emit requestFailed(tr("获取每日一句失败"));
        return;
    }
    const QJsonObject object = array.first().toObject();

    const QString time = QDateTime::fromString(
                             QString::number(object.value("startTime").toVariant().toLongLong()),
                             "yyyyMMddhhmm")
                             .toString("yyyy-MM-dd");
    const QString imageUrl = object.value("gif").toArray().first().toString();

    m_pendingDaily.clear();
    m_pendingDaily["title"] = object.value("title").toString();
    m_pendingDaily["summary"] = object.value("summary").toString();
    m_pendingDaily["time"] = time;
    m_pendingDaily["voice"] = object.value("voice").toString();
    m_pendingDaily["image"] = imageUrl;

    const QString cacheDir = QDir::homePath() + "/.local/share/gxde-dict";
    const QString cachePath = cacheDir + "/" + time + ".jpeg";
    if (QFile::exists(cachePath) && QFileInfo(cachePath).size() > 0) {
        m_pendingDaily["image"] = QUrl::fromLocalFile(cachePath).toString();
        emit dailyFinished(m_pendingDaily);
        m_pendingDaily.clear();
        return;
    }

    QDir().mkpath(cacheDir);
    QNetworkReply *imageReply = m_http->get(QNetworkRequest(QUrl(imageUrl)));
    imageReply->setProperty("cachePath", cachePath);
    connect(imageReply, &QNetworkReply::finished, this, &DictApi::handleDailyImageFinished);
}

void DictApi::handleDailyImageFinished()
{
    auto *reply = qobject_cast<QNetworkReply *>(sender());
    if (!reply) {
        return;
    }
    reply->deleteLater();

    const QString cachePath = reply->property("cachePath").toString();
    if (reply->error() == QNetworkReply::NoError && !cachePath.isEmpty()) {
        QFile file(cachePath);
        if (file.open(QIODevice::WriteOnly)) {
            file.write(reply->readAll());
            m_pendingDaily["image"] = QUrl::fromLocalFile(cachePath).toString();
        }
    }

    if (m_pendingDaily.isEmpty()) {
        return;
    }
    emit dailyFinished(m_pendingDaily);
    m_pendingDaily.clear();
}

void DictApi::handleSuggestFinished()
{
    auto *reply = qobject_cast<QNetworkReply *>(sender());
    if (!reply) {
        return;
    }
    reply->deleteLater();

    if (reply->error() != QNetworkReply::NoError) {
        emit suggestFinished(QStringList());
        return;
    }

    const QJsonObject data = QJsonDocument::fromJson(reply->readAll()).object().value("data").toObject();
    QStringList list;
    const QJsonArray entries = data.value("entries").toArray();
    for (const QJsonValue &value : entries) {
        const QJsonObject entry = value.toObject();
        list << entry.value("entry").toString() + " | " + entry.value("explain").toString();
    }
    emit suggestFinished(list);
}
