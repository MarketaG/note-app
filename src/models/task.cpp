#include "task.h"

Task::Task() : m_id(0), m_priority(0), m_status(0), m_projectId(0) {}

Task::Task(int id, QString title, QString description,
           int priority, int status, QDate deadline, int projectId)
    : m_id(id), m_title(title), m_description(description),
    m_priority(priority), m_status(status),
    m_deadline(deadline), m_projectId(projectId) {}

QString Task::getPriorityString() const
{
    switch (m_priority) {
    case 0: return "Low";
    case 1: return "Medium";
    case 2: return "High";
    case 3: return "Critical";
    default: return "Unknown";
    }
}

QString Task::getStatusString() const
{
    switch (m_status) {
    case 0: return "New";
    case 1: return "In Progress";
    case 2: return "Completed";
    case 3: return "Cancelled";
    default: return "Unknown";
    }
}
