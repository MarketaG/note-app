#ifndef DATABASE_H
#define DATABASE_H

#include <QString>
#include <QList>

class Task;

class Database
{
public:
    static bool connect();
    static void createTables();
    static QList<Task> getAllTasks();

private:
    static QString dbPath();
};

#endif // DATABASE_H
