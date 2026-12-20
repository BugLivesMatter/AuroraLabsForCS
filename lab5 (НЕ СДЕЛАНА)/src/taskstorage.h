#ifndef TASKSTORAGE_H
#define TASKSTORAGE_H

#include <QObject>
#include <QString>

// Хранит список задач в JSON-файле в каталоге данных приложения.
class TaskStorage : public QObject
{
    Q_OBJECT

public:
    explicit TaskStorage(QObject *parent = nullptr);

    // Возвращает содержимое файла или пустую строку, если файла нет.
    Q_INVOKABLE QString load() const;

    // Проверяет JSON и перезаписывает файл.
    Q_INVOKABLE bool save(const QString &data) const;

private:
    QString filePath() const;
};

#endif // TASKSTORAGE_H
