#include "project.h"

Project::Project() : m_id(0), m_color("#3498db") {}

Project::Project(int id, QString name, QString color)
    : m_id(id), m_name(name), m_color(color) {}
