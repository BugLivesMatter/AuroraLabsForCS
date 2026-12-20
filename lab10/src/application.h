#ifndef LAB10_APPLICATION_H
#define LAB10_APPLICATION_H

#include <QObject>
#include <QSettings>
#include <QVariantList>

#include <memory>
#include <push_client.h>

class QQuickView;

class Application : public QObject
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "ru.auroraos.lab10")
    Q_PROPERTY(QString applicationId READ applicationId CONSTANT)
    Q_PROPERTY(QString registrationId READ registrationId NOTIFY registrationChanged)
    Q_PROPERTY(QString status READ status NOTIFY registrationChanged)
    Q_PROPERTY(bool canRegister READ canRegister NOTIFY registrationChanged)
    Q_PROPERTY(QVariantList tasks READ tasks NOTIFY tasksChanged)

public:
    Application();
    ~Application() override;

    static QString applicationId();
    static QString dbusPath();
    void startPush();

    QString registrationId() const { return m_registrationId; }
    QString status() const { return m_status; }
    bool canRegister() const { return m_ready && !m_registering && m_registrationId.isEmpty(); }
    QVariantList tasks() const { return m_tasks; }

    Q_INVOKABLE void registerForPush();
    Q_INVOKABLE void toggleTask(int index);
    Q_INVOKABLE void removeTask(int index);

public slots:
    Q_SCRIPTABLE void defaultAction();

signals:
    void registrationChanged();
    void tasksChanged();

private:
    void updateReadiness(bool ready);
    void registrationSucceeded(const QString &id);
    void registrationFailed();
    void processNotifications(const Aurora::PushNotifications::PushList &pushList);
    void saveTasks();

    Aurora::PushNotifications::Client *m_client = nullptr;
    bool m_ready = false;
    bool m_registering = false;
    QString m_registrationId;
    QString m_status = QStringLiteral("Ожидание службы push-уведомлений");
    QSettings m_settings;
    QVariantList m_tasks;
    std::unique_ptr<QQuickView> m_view;
};

#endif
