#include "application.h"

#include <auroraapp.h>
#include <nemonotifications-qt5/notification.h>

#include <QCoreApplication>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QQmlContext>
#include <QQmlError>
#include <QQuickView>

using Aurora::PushNotifications::Client;
using Aurora::PushNotifications::Push;
using Aurora::PushNotifications::PushList;

namespace {
const auto appName = QStringLiteral("Уведомления о задачах");

void publishNotification(const QString &title, const QString &text)
{
    const auto id = Application::applicationId();
    Notification notification;
    notification.setCategory(QStringLiteral("common"));
    notification.setAppName(appName);
    notification.setAppIcon(id);
    notification.setSummary(title);
    notification.setBody(text);
    notification.setPreviewSummary(title);
    notification.setPreviewBody(text);
    notification.setRemoteActions({Notification::remoteAction(
        QStringLiteral("default"), QStringLiteral("Открыть приложение"),
        id, Application::dbusPath(), id, QStringLiteral("defaultAction"), {})});
    notification.publish();
}
}

Application::Application() = default;
Application::~Application() = default;

QString Application::applicationId()
{
    return QStringLiteral("ru.auroraos.lab10");
}

QString Application::dbusPath()
{
    return QStringLiteral("/ru/auroraos/lab10");
}

void Application::startPush()
{
    m_tasks = m_settings.value(QStringLiteral("tasks")).toList();
    m_client = new Client(this);
    connect(m_client, &Client::pushSystemReadinessChanged, this, &Application::updateReadiness);
    connect(m_client, &Client::registrationId, this, &Application::registrationSucceeded);
    connect(m_client, &Client::registrationError, this, &Application::registrationFailed);
    connect(m_client, &Client::notifications, this, &Application::processNotifications);
    connect(m_client, &Client::clientInactive, this, [this]() {
        if (!m_view) {
            qInfo() << "Lab 10: push client inactive, exiting background process";
            QCoreApplication::quit();
        }
    });
    m_client->setApplicationId(applicationId());
    updateReadiness(m_client->isPushSystemReady());
}

void Application::updateReadiness(bool ready)
{
    m_ready = ready;
    if (!ready) {
        m_registering = false;
        m_registrationId.clear();
        m_status = QStringLiteral("Служба push-уведомлений недоступна");
        emit registrationChanged();
    } else {
        registerForPush();
    }
}

void Application::registerForPush()
{
    if (!canRegister())
        return;

    m_registering = true;
    m_status = QStringLiteral("Регистрация приложения…");
    emit registrationChanged();
    m_client->registrate();
}

void Application::registrationSucceeded(const QString &id)
{
    if (!m_ready)
        return;
    if (id.isEmpty()) {
        registrationFailed();
        return;
    }

    m_registering = false;
    m_registrationId = id;
    m_status = QStringLiteral("Регистрация выполнена");
    emit registrationChanged();
    qInfo() << "Lab 10: registered" << applicationId();
}

void Application::registrationFailed()
{
    if (!m_ready)
        return;

    m_registering = false;
    m_registrationId.clear();
    const int code = m_client->error();
    const QString detail = m_client->errorMessage();
    m_status = QStringLiteral("Ошибка регистрации (%1)").arg(code);
    if (!detail.isEmpty())
        m_status += QStringLiteral(" — ") + detail;
    emit registrationChanged();
    qWarning() << "Lab 10: registration failed:" << code << detail;
}

void Application::processNotifications(const PushList &pushList)
{
    QVariantList received;
    for (const Push &push : pushList) {
        const QString title = push.title.isEmpty() ? QStringLiteral("Новая задача") : push.title;
        QString text = push.message.trimmed();
        if (text.isEmpty() && !push.data.isEmpty()) {
            const auto data = QJsonDocument::fromJson(push.data.toUtf8()).object();
            text = data.value(QStringLiteral("text")).toString().trimmed();
        }
        if (text.isEmpty())
            text = title;

        // action, image, sound и categoryId зарезервированы в SDK 5.1.3.
        received.append(QVariantMap{{QStringLiteral("title"), title},
                                    {QStringLiteral("text"), text},
                                    {QStringLiteral("done"), false}});
        qInfo() << "Lab 10: received push, data present:" << !push.data.isEmpty();
    }

    if (received.isEmpty())
        return;

    // Сохраняем пакет до публикации. Нажатие на уведомление может открыть окно.
    m_tasks += received;
    saveTasks();
    for (const auto &value : received) {
        const auto task = value.toMap();
        publishNotification(task.value(QStringLiteral("title")).toString(),
                            task.value(QStringLiteral("text")).toString());
    }
}

void Application::toggleTask(int index)
{
    if (index < 0 || index >= m_tasks.size())
        return;

    auto task = m_tasks.at(index).toMap();
    const auto key = QStringLiteral("done");
    task.insert(key, !task.value(key).toBool());
    m_tasks[index] = task;
    saveTasks();
}

void Application::removeTask(int index)
{
    if (index < 0 || index >= m_tasks.size())
        return;

    m_tasks.removeAt(index);
    saveTasks();
}

void Application::saveTasks()
{
    m_settings.setValue(QStringLiteral("tasks"), m_tasks);
    m_settings.sync();
    if (m_settings.status() != QSettings::NoError)
        qWarning() << "Lab 10: task storage error:" << m_settings.status();
    emit tasksChanged();
}

void Application::defaultAction()
{
    if (!m_view) {
        m_view.reset(Aurora::Application::createView());
        m_view->rootContext()->setContextProperty(QStringLiteral("pushApplication"), this);
        m_view->setSource(Aurora::Application::pathTo(QStringLiteral("qml/lab10.qml")));
        if (m_view->status() == QQuickView::Error) {
            qWarning() << "Lab 10: failed to load the QML window" << m_view->errors();
            m_view.reset();
            return;
        }
    }
    m_view->show();
    m_view->raise();
    m_view->requestActivate();
}
