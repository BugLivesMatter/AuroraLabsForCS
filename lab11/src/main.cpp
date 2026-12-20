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

#include <QScopedPointer>
#include <QGuiApplication>
#include <QLocale>
#include <QQmlContext>
#include <QQuickView>
#include <QSettings>
#include <QTranslator>

#include <sailfishapp.h>

class Language : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool russian READ russian NOTIFY changed)
    Q_PROPERTY(QString refresh READ refresh NOTIFY changed)

public:
    Language()
    {
        QSettings settings;
        const bool systemRussian = QLocale::system().language() == QLocale::Russian;
        setRussian(settings.value(QStringLiteral("russian"), systemRussian).toBool());
    }

    bool russian() const { return m_russian; }

    // Сигнал changed пересчитывает привязки с qsTr() в Qt 5.6.
    QString refresh() const { return QString(); }

    Q_INVOKABLE void setRussian(bool enabled)
    {
        if (enabled == m_russian)
            return;

        if (enabled) {
            const QString file = SailfishApp::pathTo(
                QStringLiteral("translations/lab11-ru.qm")).toLocalFile();
            if (!m_translator.load(file) || !QCoreApplication::installTranslator(&m_translator))
                return;
        } else {
            QCoreApplication::removeTranslator(&m_translator);
        }

        m_russian = enabled;
        QSettings settings;
        settings.setValue(QStringLiteral("russian"), enabled);
        emit changed();
    }

signals:
    void changed();

private:
    QTranslator m_translator;
    bool m_russian = false;
};

int main(int argc, char *argv[])
{
    QScopedPointer<QGuiApplication> application(SailfishApp::application(argc, argv));
    application->setOrganizationName(QStringLiteral("ru.auroraos"));
    application->setApplicationName(QStringLiteral("lab11"));

    Language language;
    QScopedPointer<QQuickView> view(SailfishApp::createView());
    view->rootContext()->setContextProperty(QStringLiteral("language"), &language);
    view->setSource(SailfishApp::pathTo(QStringLiteral("qml/lab11.qml")));
    view->show();

    return application->exec();
}

#include "main.moc"
