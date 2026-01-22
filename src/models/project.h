#ifndef PROJECT_H
#define PROJECT_H

#include <QString>

class Project
{
public:
    Project();
    Project(int id, QString name, QString color);

    int getId() const { return m_id; }
    QString getName() const { return m_name; }
    QString getColor() const { return m_color; }

    void setId(int id) { m_id = id; }
    void setName(const QString& name) { m_name = name; }
    void setColor(const QString& color) { m_color = color; }

private:
    int m_id;
    QString m_name;
    QString m_color;
};

#endif
