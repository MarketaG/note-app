#include "database.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QDir>

const QString Database::DB_PATH = "tasks.db";

bool Database::connect()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(DB_PATH);
    
    if (!db.open()) {
        qDebug() << "Database connection error:" << db.lastError().text();
        return false;
    }
    
    qDebug() << "Database connected successfully!";
    createTables();
    return true;
}

void Database::createTables()
{
    QSqlQuery query;
    
    // project table
    query.exec("CREATE TABLE IF NOT EXISTS projects ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
               "name TEXT NOT NULL, "
               "color TEXT DEFAULT '#3498db', "
               "created_at DATETIME DEFAULT CURRENT_TIMESTAMP)");
    
    // task table
    query.exec("CREATE TABLE IF NOT EXISTS tasks ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
               "title TEXT NOT NULL, "
               "description TEXT, "
               "priority INTEGER DEFAULT 0, "
               "status INTEGER DEFAULT 0, "
               "deadline DATE, "
               "project_id INTEGER, "
               "created_at DATETIME DEFAULT CURRENT_TIMESTAMP, "
               "FOREIGN KEY (project_id) REFERENCES projects(id))");
    
    qDebug() << "Tables created!";
}
