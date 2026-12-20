#include "taskstorage.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonParseError>
#include <QStandardPaths>

TaskStorage::TaskStorage(QObject *parent)
    : QObject(parent)
{
}

QString TaskStorage::filePath() const
{
    const QString directory =
            QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return directory + QStringLiteral("/tasks.json");
}

QString TaskStorage::load() const
{
    QFile file(filePath());
    if (!file.exists() || !file.open(QIODevice::ReadOnly))
        return QString();

    return QString::fromUtf8(file.readAll());
}

bool TaskStorage::save(const QString &data) const
{
    // Принимаем только корректный JSON-массив задач.
    QJsonParseError error;
    const QJsonDocument document = QJsonDocument::fromJson(data.toUtf8(), &error);
    if (error.error != QJsonParseError::NoError || !document.isArray())
        return false;

    const QString path = filePath();
    QDir().mkpath(QFileInfo(path).absolutePath());

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return false;

    file.write(document.toJson(QJsonDocument::Indented));
    return true;
}
