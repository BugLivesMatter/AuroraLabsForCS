#ifndef PUSHCLIENT_H
#define PUSHCLIENT_H

#include <QNetworkAccessManager>
#include <QObject>
#include <QString>

class QNetworkReply;

class PushClient : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool subscribed READ subscribed NOTIFY stateChanged)
    Q_PROPERTY(QString status READ status NOTIFY stateChanged)

public:
    bool subscribed() const { return m_reply != nullptr; }
    QString status() const { return m_status; }

    Q_INVOKABLE void subscribe(const QString &address);
    Q_INVOKABLE void unsubscribe();

signals:
    void stateChanged();
    void messageReceived(const QString &text);

private:
    void endConnection(const QString &status);

    QNetworkAccessManager m_network;
    QNetworkReply *m_reply = nullptr;
    QString m_status = QStringLiteral("Нет подписки");
};

#endif
