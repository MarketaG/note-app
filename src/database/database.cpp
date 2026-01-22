#include "database.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QCoreApplication>

#include "models/task.h"
#include "models/project.h"

QString Database::dbPath()
{
    // database will be stored directly in the application directory
    return QCoreApplication::applicationDirPath() + "/tasks.db";
}

bool Database::connect()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(dbPath());

    if (!db.open()) {
        qDebug() << "Database error:" << db.lastError().text();
        return false;
    }

    qDebug() << "Database connected at:" << dbPath();
    createTables();
    return true;
}

void Database::createTables()
{
    QSqlQuery query;

    query.exec(
        "CREATE TABLE IF NOT EXISTS projects ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "name TEXT NOT NULL, "
        "color TEXT DEFAULT '#3498db', "
        "created_at DATETIME DEFAULT CURRENT_TIMESTAMP)"
        );

    query.exec(
        "CREATE TABLE IF NOT EXISTS tasks ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "title TEXT NOT NULL, "
        "description TEXT, "
        "priority INTEGER DEFAULT 0, "
        "status INTEGER DEFAULT 0, "
        "deadline DATE, "
        "project_id INTEGER, "
        "created_at DATETIME DEFAULT CURRENT_TIMESTAMP)"
        );

    // insert test data only if empty
    query.exec("SELECT COUNT(*) FROM projects");
    if (query.next() && query.value(0).toInt() == 0) {
        query.exec(
            "INSERT INTO projects (name, color) VALUES "
            "('Personal', '#3498db'), "
            "('School', '#e74c3c'), "
            "('Work', '#2ecc71')"
            );

        query.exec(
            "INSERT INTO tasks (title, description, priority, status, deadline, project_id) VALUES "
            "('Shopping', 'Buy milk', 0, 0, '2026-01-20', 1), "
            "('Qt project', 'Finish app', 2, 1, '2026-01-16', 2), "
            "('Email', 'Reply', 1, 0, '2026-01-15', 3)"
            );

        qDebug() << "Test data inserted";
    }
}

QList<Task> Database::getAllTasks()
{
    QList<Task> tasks;
    QSqlQuery query(
        "SELECT id, title, description, priority, status, deadline, project_id FROM tasks"
        );

    while (query.next()) {
        Task task(
            query.value(0).toInt(),
            query.value(1).toString(),
            query.value(2).toString(),
            query.value(3).toInt(),
            query.value(4).toInt(),
            query.value(5).toDate(),
            query.value(6).toInt()
            );
        tasks.append(task);
    }

    return tasks;
}

bool Database::insertTask(const Task& task)
{
    QSqlQuery query;
    query.prepare("INSERT INTO tasks (title, description, priority, status, deadline, project_id) "
                  "VALUES (:title, :description, :priority, :status, :deadline, :project_id)");

    query.bindValue(":title", task.getTitle());
    query.bindValue(":description", task.getDescription());
    query.bindValue(":priority", task.getPriority());
    query.bindValue(":status", task.getStatus());
    query.bindValue(":deadline", task.getDeadline());
    query.bindValue(":project_id", task.getProjectId());

    if (!query.exec()) {
        qDebug() << "Error inserting task:" << query.lastError().text();
        return false;
    }

    qDebug() << "Task inserted successfully!";
    return true;
}

bool Database::updateTask(const Task& task)
{
    QSqlQuery query;
    query.prepare("UPDATE tasks SET title=:title, description=:description, "
                  "priority=:priority, status=:status, deadline=:deadline, "
                   "project_id=:project_id "
                  "WHERE id=:id");

    query.bindValue(":id", task.getId());
    query.bindValue(":title", task.getTitle());
    query.bindValue(":description", task.getDescription());
    query.bindValue(":priority", task.getPriority());
    query.bindValue(":status", task.getStatus());
    query.bindValue(":deadline", task.getDeadline());
    query.bindValue(":project_id", task.getProjectId());

    if (!query.exec()) {
        qDebug() << "Error updating:" << query.lastError().text();
        return false;
    }

    qDebug() << "Task updated!";
    return true;
}

bool Database::deleteTask(int taskId)
{
    QSqlQuery query;
    query.prepare("DELETE FROM tasks WHERE id=:id");
    query.bindValue(":id", taskId);

    if (!query.exec()) {
        qDebug() << "Error deleting:" << query.lastError().text();
        return false;
    }

    qDebug() << "Task deleted!";
    return true;
}

QList<Project> Database::getAllProjects()
{
    QList<Project> projects;
    QSqlQuery query("SELECT id, name, color FROM projects ORDER BY name");

    while (query.next()) {
        Project project(
            query.value(0).toInt(),
            query.value(1).toString(),
            query.value(2).toString()
            );
        projects.append(project);
    }

    qDebug() << "Loaded" << projects.size() << "projects";
    return projects;
}

QList<Task> Database::getTasksByProject(int projectId)
{
    QList<Task> tasks;
    QSqlQuery query;
    query.prepare("SELECT id, title, description, priority, status, deadline, project_id "
                  "FROM tasks WHERE project_id=:project_id");
    query.bindValue(":project_id", projectId);
    query.exec();

    while (query.next()) {
        Task task(
            query.value(0).toInt(),
            query.value(1).toString(),
            query.value(2).toString(),
            query.value(3).toInt(),
            query.value(4).toInt(),
            query.value(5).toDate(),
            query.value(6).toInt()
            );
        tasks.append(task);
    }

    return tasks;
}

bool Database::insertProject(const QString& name, const QString& icon)
{
    QSqlQuery query;
    query.prepare("INSERT INTO projects (name, color) VALUES (:name, :color)");
    query.bindValue(":name", name);
    query.bindValue(":color", icon);  // save the icon name to color

    if (!query.exec()) {
        qDebug() << "Error inserting project:" << query.lastError().text();
        return false;
    }

    qDebug() << "Project inserted:" << name;
    return true;
}

bool Database::deleteProject(int projectId)
{
    QSqlQuery query;
    query.prepare("DELETE FROM projects WHERE id=:id");
    query.bindValue(":id", projectId);

    if (!query.exec()) {
        qDebug() << "Error deleting project:" << query.lastError().text();
        return false;
    }

    qDebug() << "Project deleted!";
    return true;
}
