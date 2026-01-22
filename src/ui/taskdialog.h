#ifndef TASKDIALOG_H
#define TASKDIALOG_H

#include <QDialog>
#include "models/task.h"

namespace Ui {
class TaskDialog;
}

class TaskDialog : public QDialog
{
    Q_OBJECT

public:
    explicit TaskDialog(QWidget *parent = nullptr);
    ~TaskDialog();

    Task getTask() const;
    void setTask(const Task& task);
    void setDefaultProject(int projectId);

private:
    Ui::TaskDialog *ui;
    void loadProjects();
};

#endif
