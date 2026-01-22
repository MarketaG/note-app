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
    static bool insertTask(const Task& task);
    static bool updateTask(const Task& task);
    static bool deleteTask(int taskId);

private:
    static QString dbPath();
};

#endif // DATABASE_H
