#include "taskdatabase.h"

#include <QDir>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QJsonValue>
#include <QSqlQuery>
#include <QStandardPaths>
#include <QVariant>

TaskDatabase::TaskDatabase(QObject *parent)
    : QObject(parent)
{
}

TaskDatabase::~TaskDatabase()
{
    const QString name = m_database.connectionName();
    if (m_database.isOpen())
        m_database.close();
    m_database = QSqlDatabase();
    if (!name.isEmpty())
        QSqlDatabase::removeDatabase(name);
}

bool TaskDatabase::open()
{
    if (m_database.isOpen())
        return true;

    const QString directory =
            QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(directory);

    if (!m_database.isValid())
        m_database = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"));
    m_database.setDatabaseName(directory + QStringLiteral("/tasks.db"));

    if (!m_database.open())
        return false;

    return createTable();
}

bool TaskDatabase::createTable()
{
    QSqlQuery query(m_database);
    return query.exec(QStringLiteral("CREATE TABLE IF NOT EXISTS tasks ("
                                     "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                                     "text TEXT NOT NULL,"
                                     "done INTEGER NOT NULL DEFAULT 0)"));
}

QString TaskDatabase::load()
{
    if (!open())
        return QString();

    QSqlQuery query(m_database);
    if (!query.exec(QStringLiteral("SELECT text, done FROM tasks ORDER BY id")))
        return QString();

    QJsonArray items;
    while (query.next()) {
        QJsonObject item;
        item.insert(QStringLiteral("text"), query.value(0).toString());
        item.insert(QStringLiteral("done"), query.value(1).toBool());
        items.append(item);
    }

    return QString::fromUtf8(QJsonDocument(items).toJson(QJsonDocument::Compact));
}

bool TaskDatabase::save(const QString &data)
{
    // Принимаем только корректный JSON-массив задач.
    QJsonParseError error;
    const QJsonDocument document = QJsonDocument::fromJson(data.toUtf8(), &error);
    if (error.error != QJsonParseError::NoError || !document.isArray())
        return false;

    if (!open())
        return false;

    if (!m_database.transaction())
        return false;

    QSqlQuery query(m_database);
    if (!query.exec(QStringLiteral("DELETE FROM tasks"))) {
        m_database.rollback();
        return false;
    }

    query.prepare(QStringLiteral("INSERT INTO tasks (text, done) VALUES (?, ?)"));
    const QJsonArray items = document.array();
    for (const QJsonValue &value : items) {
        const QJsonObject item = value.toObject();
        query.bindValue(0, item.value(QStringLiteral("text")).toString());
        query.bindValue(1, item.value(QStringLiteral("done")).toBool());
        if (!query.exec()) {
            m_database.rollback();
            return false;
        }
    }

    return m_database.commit();
}
