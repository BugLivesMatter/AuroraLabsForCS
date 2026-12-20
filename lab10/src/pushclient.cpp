#include "pushclient.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrl>

void PushClient::subscribe(const QString &address)
{
    if (m_reply)
        return;

    QUrl url(address.trimmed(), QUrl::StrictMode);
    if (!url.isValid() || url.host().isEmpty() || !url.userInfo().isEmpty()
            || (url.scheme() != QStringLiteral("http") && url.scheme() != QStringLiteral("https"))
            || url.hasQuery() || url.hasFragment()
            || (!url.path().isEmpty() && url.path() != QStringLiteral("/"))) {
        endConnection(QStringLiteral("Введите адрес сервера с http:// или https://"));
        return;
    }

    url.setPath(QStringLiteral("/events"));
    QNetworkRequest request(url);
    request.setRawHeader("Accept", "text/event-stream");

    QNetworkReply *reply = m_network.get(request);
    m_reply = reply;
    reply->setReadBufferSize(8192);
    m_status = QStringLiteral("Подключение…");
    emit stateChanged();

    connect(reply, &QNetworkReply::metaDataChanged, this, [this, reply]() {
        if (m_reply != reply)
            return;

        if (reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt() != 200
                || !reply->rawHeader("Content-Type").startsWith("text/event-stream")) {
            endConnection(QStringLiteral("Сервер не открыл поток уведомлений"));
            return;
        }

        m_status = QStringLiteral("Подписка активна");
        emit stateChanged();
    });

    connect(reply, &QNetworkReply::readyRead, this, [this, reply]() {
        if (m_reply != reply)
            return;

        // Сервер передаёт каждый JSON в одной строке SSE с префиксом data:.
        while (reply->canReadLine()) {
            const QByteArray line = reply->readLine();
            if (!line.startsWith("data:"))
                continue;

            const QJsonDocument json = QJsonDocument::fromJson(line.mid(5).trimmed());
            const QString text = json.object().value(QStringLiteral("text")).toString().trimmed();
            if (!text.isEmpty())
                emit messageReceived(text);
        }

        if (reply->bytesAvailable() > 4096)
            endConnection(QStringLiteral("Слишком длинная строка в потоке"));
    });

    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        if (m_reply == reply) {
            endConnection(reply->error() == QNetworkReply::NoError
                          ? QStringLiteral("Соединение закрыто") : reply->errorString());
        }
    });
}

void PushClient::unsubscribe()
{
    endConnection(QStringLiteral("Нет подписки"));
}

void PushClient::endConnection(const QString &status)
{
    QNetworkReply *reply = m_reply;
    m_reply = nullptr;
    if (reply) {
        if (!reply->isFinished())
            reply->abort();
        reply->deleteLater();
    }

    m_status = status;
    emit stateChanged();
}
