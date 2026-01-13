#ifndef DATABASE_H
#define DATABASE_H

#include <QSqlDatabase>
#include <QString>

class Database
{
public:
    static bool connect();
    static void createTables();

private:
    static const QString DB_PATH;
};

#endif // DATABASE_H
