#ifndef DATABASE_H
#define DATABASE_H

#include <QString>
#include <QList>

class Task;
class Project;

class Database
{
public:
    static bool connect();
    static void createTables();
    static QList<Task> getAllTasks();
    static QList<Task> getTasksByProject(int projectId);
    static bool insertTask(const Task& task);
    static bool updateTask(const Task& task);
    static bool deleteTask(int taskId);
    static bool insertProject(const QString& name, const QString& icon);
    static bool deleteProject(int projectId);

    static QList<Project> getAllProjects();

private:
    static QString dbPath();
};

#endif // DATABASE_H
