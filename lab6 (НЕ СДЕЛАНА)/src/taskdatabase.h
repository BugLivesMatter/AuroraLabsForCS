#ifndef TASKDATABASE_H
#define TASKDATABASE_H

#include <QObject>
#include <QSqlDatabase>
#include <QString>

// Хранит список задач в локальной базе данных SQLite.
class TaskDatabase : public QObject
{
    Q_OBJECT

public:
    explicit TaskDatabase(QObject *parent = nullptr);
    ~TaskDatabase() override;

    // Возвращает задачи из БД в виде JSON-массива.
    Q_INVOKABLE QString load();

    // Полностью заменяет содержимое таблицы tasks.
    Q_INVOKABLE bool save(const QString &data);

private:
    bool open();
    bool createTable();

    QSqlDatabase m_database;
};

#endif // TASKDATABASE_H
