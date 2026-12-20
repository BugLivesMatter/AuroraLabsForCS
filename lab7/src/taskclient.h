#ifndef TASKCLIENT_H
#define TASKCLIENT_H

#include <QNetworkAccessManager>
#include <QByteArray>
#include <QObject>
#include <QString>

class QJsonObject;
class QNetworkRequest;

// Обменивается списком задач с сервером по HTTP.
class TaskClient : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString serverUrl READ serverUrl WRITE setServerUrl NOTIFY serverUrlChanged)

public:
    explicit TaskClient(QObject *parent = nullptr);

    QString serverUrl() const;
    void setServerUrl(const QString &url);

    Q_INVOKABLE void fetchTasks();
    Q_INVOKABLE void addTask(const QString &text);
    Q_INVOKABLE void updateTask(int id, const QString &text, bool done);
    Q_INVOKABLE void setTaskDone(int id, bool done);
    Q_INVOKABLE void removeTask(int id);
    Q_INVOKABLE void removeDone();

signals:
    void tasksReceived(const QString &json);
    void tasksChanged();
    void requestFailed(const QString &message);
    void serverUrlChanged();

private:
    QNetworkRequest createRequest(const QString &path) const;
    void sendJson(const QByteArray &method, const QString &path, const QJsonObject &object);

    QNetworkAccessManager m_manager;
    QString m_serverUrl;
};

#endif // TASKCLIENT_H
