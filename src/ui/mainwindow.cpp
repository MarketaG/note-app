#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "database/database.h"
#include "models/task.h"
#include "models/project.h"
#include "ui/taskdialog.h"

#include <QTableWidgetItem>
#include <QDebug>
#include <QPushButton>
#include <QMenu>
#include <QPoint>
#include <QMessageBox>
#include <QInputDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("Note App - Task Manager");

    connect(ui->newTaskButton, &QPushButton::clicked,
            this, &MainWindow::onNewTaskClicked);

    // context menu
    connect(ui->taskTableWidget, &QTableWidget::customContextMenuRequested,
            this, &MainWindow::showContextMenu);

    connect(ui->projectListWidget, &QListWidget::itemClicked,
            this, &MainWindow::onProjectSelected);

    connect(ui->newProjectButton, &QPushButton::clicked,
            this, &MainWindow::onNewProjectClicked);

    loadProjects();
    loadTasks();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::loadTasks()
{
    QList<Task> tasks = Database::getAllTasks();

    ui->taskTableWidget->setRowCount(tasks.size());

    for (int i = 0; i < tasks.size(); ++i) {
        const Task &task = tasks[i];

        ui->taskTableWidget->setItem(i, 0,
                                     new QTableWidgetItem(task.getTitle()));
        ui->taskTableWidget->setItem(i, 1,
                                     new QTableWidgetItem(task.getPriorityString()));
        ui->taskTableWidget->setItem(i, 2,
                                     new QTableWidgetItem(task.getStatusString()));
        ui->taskTableWidget->setItem(i, 3,
                                     new QTableWidgetItem(task.getDeadline().toString("dd.MM.yyyy")));
    }

    qDebug() << "Tasks loaded into table!";
}

void MainWindow::onNewTaskClicked()
{
    TaskDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        Task task = dialog.getTask();

        if (Database::insertTask(task)) {
            qDebug() << "Task saved!";
            loadTasks();
        }
    }
}

void MainWindow::showContextMenu(const QPoint &pos)
{
    QMenu contextMenu(this);

    QAction *editAction = contextMenu.addAction("Edit");
    QAction *deleteAction = contextMenu.addAction("Delete");

    QAction *selectedAction = contextMenu.exec(ui->taskTableWidget->mapToGlobal(pos));

    if (selectedAction == editAction) {
        onEditTask();
    } else if (selectedAction == deleteAction) {
        onDeleteTask();
    }
}

void MainWindow::onEditTask()
{
    int currentRow = ui->taskTableWidget->currentRow();

    if (currentRow < 0) {
        qDebug() << "No task selected";
        return;
    }

    QList<Task> tasks = Database::getAllTasks();
    if (currentRow >= tasks.size()) {
        return;
    }

    Task task = tasks[currentRow];

    TaskDialog dialog(this);
    dialog.setWindowTitle("Edit Task");
    dialog.setTask(task);

    if (dialog.exec() == QDialog::Accepted) {
        Task updatedTask = dialog.getTask();
        updatedTask.setId(task.getId());  // keep original ID

        if (Database::updateTask(updatedTask)) {
            qDebug() << "Task updated!";
            loadTasks();
        }
    }
}

void MainWindow::onDeleteTask()
{
    int currentRow = ui->taskTableWidget->currentRow();

    if (currentRow < 0) {
        qDebug() << "No task selected";
        return;
    }

    QList<Task> tasks = Database::getAllTasks();
    if (currentRow >= tasks.size()) {
        return;
    }

    Task task = tasks[currentRow];

    // confirmation dialog
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Delete Task",
                                  "Are you sure you want to delete: " + task.getTitle() + "?",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        if (Database::deleteTask(task.getId())) {
            qDebug() << "Task deleted!";
            loadTasks();
        }
    }
}

void MainWindow::loadProjects()
{
    ui->projectListWidget->clear();

    // add "All" item
    QListWidgetItem *allItem = new QListWidgetItem("● All");
    allItem->setData(Qt::UserRole, 0);  // ID 0 = all
    ui->projectListWidget->addItem(allItem);

    // load projects from the database
    QList<Project> projects = Database::getAllProjects();

    for (const Project &project : projects) {
        QListWidgetItem *item = new QListWidgetItem("📁 " + project.getName());
        item->setData(Qt::UserRole, project.getId());
        ui->projectListWidget->addItem(item);
    }

    // select the first item (All)
    ui->projectListWidget->setCurrentRow(0);
}

void MainWindow::onProjectSelected()
{
    QListWidgetItem *item = ui->projectListWidget->currentItem();
    if (!item) return;

    int projectId = item->data(Qt::UserRole).toInt();

    if (projectId == 0) {
        // All - show all
        loadTasks();
    } else {
        // filter by project
        loadTasksByProject(projectId);
    }
}

void MainWindow::loadTasksByProject(int projectId)
{
    QList<Task> tasks = Database::getTasksByProject(projectId);

    ui->taskTableWidget->setRowCount(tasks.size());

    for (int i = 0; i < tasks.size(); ++i) {
        const Task &task = tasks[i];

        ui->taskTableWidget->setItem(i, 0, new QTableWidgetItem(task.getTitle()));
        ui->taskTableWidget->setItem(i, 1, new QTableWidgetItem(task.getPriorityString()));
        ui->taskTableWidget->setItem(i, 2, new QTableWidgetItem(task.getStatusString()));
        ui->taskTableWidget->setItem(i, 3, new QTableWidgetItem(task.getDeadline().toString("dd.MM.yyyy")));
    }

    qDebug() << "Loaded" << tasks.size() << "tasks for project" << projectId;
}

void MainWindow::onNewProjectClicked()
{
    bool ok;
    QString name = QInputDialog::getText(this, "New Project",
                                         "Project name:", QLineEdit::Normal,
                                         "", &ok);

    if (ok && !name.isEmpty()) {
        // TODO: add to database
        qDebug() << "New project:" << name;
        loadProjects();
    }
}
