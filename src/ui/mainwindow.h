#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onNewTaskClicked();
    void showContextMenu(const QPoint &pos);
    void onEditTask();
    void onDeleteTask();
    void onProjectSelected();
    void onNewProjectClicked();

private:
    Ui::MainWindow *ui;
    void loadTasks();
    void loadProjects();
    void loadTasksByProject(int projectId);
};

#endif // MAINWINDOW_H
