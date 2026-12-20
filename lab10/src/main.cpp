/*******************************************************************************
**
** Copyright (C) 2022 Open Mobile Platform LLC.
** Contact: https://community.omprussia.ru/open-source
**
** This file is part of the Aurora OS Application Template project.
**
** Redistribution and use in source and binary forms,
** with or without modification, are permitted provided
** that the following conditions are met:
**
** * Redistributions of source code must retain the above copyright notice,
**   this list of conditions and the following disclaimer.
** * Redistributions in binary form must reproduce the above copyright notice,
**   this list of conditions and the following disclaimer
**   in the documentation and/or other materials provided with the distribution.
** * Neither the name of the copyright holder nor the names of its contributors
**   may be used to endorse or promote products derived from this software
**   without specific prior written permission.
**
** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
** AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
** THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
** FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
** IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
** FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY,
** OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
** PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
** LOSS OF USE, DATA, OR PROFITS;
** OR BUSINESS INTERRUPTION)
** HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
** WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
** (INCLUDING NEGLIGENCE OR OTHERWISE)
** ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
** EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
**
*******************************************************************************/

#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusMessage>
#include <QDBusReply>
#include <QDebug>
#include <QGuiApplication>
#include <QScopedPointer>

#include <auroraapp.h>

#include "application.h"

int main(int argc, char *argv[])
{
    QScopedPointer<QGuiApplication> application(Aurora::Application::application(argc, argv));
    application->setOrganizationName(QStringLiteral("ru.auroraos"));
    application->setApplicationName(QStringLiteral("lab10"));

    const bool noGui = application->arguments().contains(QStringLiteral("/no-gui"));
    const auto name = Application::applicationId();
    const auto path = Application::dbusPath();
    auto bus = QDBusConnection::sessionBus();
    Application pushApplication;

    if (!bus.isConnected()
            || !bus.registerObject(path, &pushApplication, QDBusConnection::ExportScriptableSlots)) {
        qCritical() << "Lab 10: cannot export D-Bus object:" << bus.lastError().message();
        return 1;
    }

    // Имя выдаёт сама шина. Второй процесс не создаёт окно и push-клиент.
    const auto ownership = bus.interface()->registerService(name,
        QDBusConnectionInterface::DontQueueService, QDBusConnectionInterface::DontAllowReplacement);
    if (!ownership.isValid()) {
        qCritical() << "Lab 10: cannot register D-Bus name:" << ownership.error().message();
        return 1;
    }
    if (ownership.value() == QDBusConnectionInterface::ServiceNotRegistered) {
        if (noGui)
            return 0;

        const auto open = QDBusMessage::createMethodCall(name, path, name, QStringLiteral("defaultAction"));
        const QDBusReply<void> reply = bus.call(open, QDBus::Block, 5000);
        if (reply.isValid())
            return 0;
        qWarning() << "Lab 10: cannot open the running window:" << reply.error().message();
        return 1;
    }
    if (ownership.value() != QDBusConnectionInterface::ServiceRegistered)
        return 1;

    qInfo() << "Lab 10: started," << (noGui ? "background" : "GUI");
    pushApplication.startPush();
    if (!noGui)
        pushApplication.defaultAction();

    return application->exec();
}
