#include "taskclient.h"

#include <QBuffer>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QSettings>
#include <QUrl>

namespace {
const char defaultServerUrl[] = "http://10.0.2.2:8080";
}

TaskClient::TaskClient(QObject *parent)
    : QObject(parent)
{
    QSettings settings;
    m_serverUrl = settings.value(QStringLiteral("serverUrl"),
                                 QString::fromLatin1(defaultServerUrl)).toString();
}

QString TaskClient::serverUrl() const
{
    return m_serverUrl;
}

void TaskClient::setServerUrl(const QString &url)
{
    QString value = url.trimmed();
    while (value.endsWith(QLatin1Char('/')))
        value.chop(1);

    if (value == m_serverUrl)
        return;

    m_serverUrl = value;

    QSettings settings;
    settings.setValue(QStringLiteral("serverUrl"), m_serverUrl);

    emit serverUrlChanged();
}

QNetworkRequest TaskClient::createRequest(const QString &path) const
{
    QNetworkRequest request(QUrl(m_serverUrl + path));
    request.setHeader(QNetworkRequest::ContentTypeHeader,
                      QStringLiteral("application/json; charset=utf-8"));
    return request;
}

void TaskClient::fetchTasks()
{
    QNetworkReply *reply = m_manager.get(createRequest(QStringLiteral("/tasks")));
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();

        if (reply->error() != QNetworkReply::NoError) {
            emit requestFailed(reply->errorString());
            return;
        }

        emit tasksReceived(QString::fromUtf8(reply->readAll()));
    });
}

void TaskClient::addTask(const QString &text)
{
    QJsonObject object;
    object.insert(QStringLiteral("text"), text);
    sendJson(QByteArrayLiteral("POST"), QStringLiteral("/tasks"), object);
}

void TaskClient::updateTask(int id, const QString &text, bool done)
{
    QJsonObject object;
    object.insert(QStringLiteral("text"), text);
    object.insert(QStringLiteral("done"), done);
    sendJson(QByteArrayLiteral("PATCH"),
             QStringLiteral("/tasks/%1").arg(id), object);
}

void TaskClient::setTaskDone(int id, bool done)
{
    QJsonObject object;
    object.insert(QStringLiteral("done"), done);
    sendJson(QByteArrayLiteral("PATCH"),
             QStringLiteral("/tasks/%1").arg(id), object);
}

void TaskClient::removeTask(int id)
{
    sendJson(QByteArrayLiteral("DELETE"),
             QStringLiteral("/tasks/%1").arg(id), QJsonObject());
}

void TaskClient::removeDone()
{
    sendJson(QByteArrayLiteral("DELETE"), QStringLiteral("/tasks/done"), QJsonObject());
}

void TaskClient::sendJson(const QByteArray &method, const QString &path,
                          const QJsonObject &object)
{
    const QByteArray body = QJsonDocument(object).toJson(QJsonDocument::Compact);

    QBuffer *buffer = new QBuffer(this);
    buffer->setData(body);
    buffer->open(QIODevice::ReadOnly);

    QNetworkReply *reply =
            m_manager.sendCustomRequest(createRequest(path), method, buffer);

    connect(reply, &QNetworkReply::finished, buffer, &QObject::deleteLater);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();

        if (reply->error() != QNetworkReply::NoError) {
            emit requestFailed(reply->errorString());
            return;
        }

        // После изменения модель запрашивает актуальный список задач.
        emit tasksChanged();
    });
}
