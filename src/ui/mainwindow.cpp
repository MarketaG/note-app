#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "database/database.h"
#include "models/task.h"
#include "ui/taskdialog.h"

#include <QTableWidgetItem>
#include <QDebug>
#include <QPushButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("Note App - Task Manager");

    connect(ui->newTaskButton, &QPushButton::clicked,
            this, &MainWindow::onNewTaskClicked);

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
        ui->taskTableWidget->setItem(i, 4,
                                     new QTableWidgetItem(task.getDescription()));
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
            loadTasks();  // Refresh tabulky
        }
    }
}
