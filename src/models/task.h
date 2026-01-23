#ifndef TASK_H
#define TASK_H

#include <QString>
#include <QDate>

class Task
{
public:
    Task();
    Task(int id, QString title, QString description,
         int priority, int status, QDate deadline, int projectId);

    int getId() const { return m_id; }
    QString getTitle() const { return m_title; }
    QString getDescription() const { return m_description; }
    int getPriority() const { return m_priority; }
    int getStatus() const { return m_status; }
    QDate getDeadline() const { return m_deadline; }
    int getProjectId() const { return m_projectId; }
    void setStatus(int status) { m_status = status; }

    void setId(int id) { m_id = id; }
    void setProjectId(int projectId) { m_projectId = projectId; }

    QString getPriorityString() const;
    QString getStatusString() const;

private:
    int m_id;
    QString m_title;
    QString m_description;
    int m_priority;
    int m_status;
    QDate m_deadline;
    int m_projectId;
};

#endif
