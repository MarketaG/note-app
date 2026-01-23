#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPoint>
#include <QTableWidgetItem>

class Task;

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
    void onTaskSelected();
    void onDetailSaveClicked();
    void onDetailDeleteClicked();
    void showProjectContextMenu(const QPoint &pos);
    void onDeleteProject();
    void onSearchTextChanged(const QString &text);
    void onSortChanged(int index);
    void onExportAll();
    void onExportCurrent();
    void onTaskItemChanged(QTableWidgetItem *item);

private:
    Ui::MainWindow *ui;
    QTimer *dateTimer;
    void loadTasks();
    void loadProjects();
    void loadTasksByProject(int projectId);
    void showTaskDetail(const Task& task);
    void clearTaskDetail();
    void loadDetailProjects();
    QTableWidgetItem* createTitleItem(const Task& task);
    QTableWidgetItem* createPriorityItem(const Task& task);
    void exportToCSV(const QList<Task>& tasks, const QString& defaultName);
    bool m_updatingTaskItem = false;

    int currentTaskId = -1;
};

#endif // MAINWINDOW_H
