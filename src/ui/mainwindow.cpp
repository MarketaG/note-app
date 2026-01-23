#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "database/database.h"
#include "models/task.h"
#include "models/project.h"
#include "ui/taskdialog.h"
#include "ui/projectdialog.h"

#include <QTableWidgetItem>
#include <QDebug>
#include <QPushButton>
#include <QMenu>
#include <QPoint>
#include <QMessageBox>
#include <QInputDialog>
#include <QDateTime>
#include <QIcon>
#include <QTimer>
#include <QFileDialog>
#include <QTextStream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("NoteNest");

    ui->projectListWidget->setIconSize(QSize(16, 16));

    connect(ui->newTaskButton, &QPushButton::clicked,
            this, &MainWindow::onNewTaskClicked);

    // context menu
    connect(ui->taskTableWidget, &QTableWidget::customContextMenuRequested,
            this, &MainWindow::showContextMenu);

    connect(ui->projectListWidget, &QListWidget::itemClicked,
            this, &MainWindow::onProjectSelected);

    connect(ui->newProjectButton, &QPushButton::clicked,
            this, &MainWindow::onNewProjectClicked);

    connect(ui->taskTableWidget, &QTableWidget::itemClicked,
            this, &MainWindow::onTaskSelected);

    connect(ui->detailSaveButton, &QPushButton::clicked,
            this, &MainWindow::onDetailSaveClicked);

    connect(ui->detailDeleteButton, &QPushButton::clicked,
            this, &MainWindow::onDetailDeleteClicked);

    ui->projectListWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->projectListWidget, &QListWidget::customContextMenuRequested,
            this, &MainWindow::showProjectContextMenu);

    connect(ui->searchLineEdit, &QLineEdit::textChanged,
            this, &MainWindow::onSearchTextChanged);

    connect(ui->sortComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onSortChanged);

    connect(ui->taskTableWidget, &QTableWidget::itemChanged,
            this, &MainWindow::onTaskItemChanged);

    loadProjects();
    loadTasks();
    clearTaskDetail();
    loadDetailProjects();

    ui->currentTime->setText(QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm"));

    dateTimer = new QTimer(this);
    connect(dateTimer, &QTimer::timeout, this, [this]() {
        ui->currentTime->setText(QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm"));
    });
    dateTimer->start(60000);

    QMenu *exportMenu = new QMenu(this);
    QAction *exportAllAction = exportMenu->addAction("Export All Tasks (CSV)");
    QAction *exportCurrentAction = exportMenu->addAction("Export Current Project (CSV)");

    ui->exportButton->setMenu(exportMenu);

    connect(exportAllAction, &QAction::triggered,
            this, &MainWindow::onExportAll);

    connect(exportCurrentAction, &QAction::triggered,
            this, &MainWindow::onExportCurrent);
}

MainWindow::~MainWindow()
{
    if (dateTimer) {
        dateTimer->stop();
        delete dateTimer;
    }
    delete ui;
}

QTableWidgetItem* MainWindow::createPriorityItem(const Task& task)
{
    QTableWidgetItem *priorityItem = new QTableWidgetItem(task.getPriorityString());

    // Nastav barvu podle priority
    switch (task.getPriority()) {
    case 0: // Low
        priorityItem->setForeground(QBrush(QColor("#4CAF50")));  // Green
        break;
    case 1: // Medium
        priorityItem->setForeground(QBrush(QColor("#FFC107")));  // Yellow
        break;
    case 2: // High
        priorityItem->setForeground(QBrush(QColor("#FF9800")));  // Orange
        break;
    case 3: // Critical
        priorityItem->setForeground(QBrush(QColor("#F44336")));  // Red
        break;
    }

    return priorityItem;
}

void MainWindow::loadTasks()
{
    QList<Task> tasks = Database::getAllTasks();
    ui->taskTableWidget->setRowCount(tasks.size());

    for (int i = 0; i < tasks.size(); ++i) {
        const Task &task = tasks[i];

        ui->taskTableWidget->setItem(i, 0, createTitleItem(task));
        ui->taskTableWidget->setItem(i, 1, createPriorityItem(task));

        QTableWidgetItem *statusItem = new QTableWidgetItem(task.getStatusString());
        if (task.getStatus() == 2) {  // Completed
            statusItem->setForeground(QBrush(QColor("#D2FFBF")));  // green
        }

        ui->taskTableWidget->setItem(i, 2, statusItem);
        ui->taskTableWidget->setItem(i, 3, new QTableWidgetItem(task.getDeadline().toString("dd.MM.yyyy")));
    }

    qDebug() << "Tasks loaded into table!";
}

void MainWindow::onNewTaskClicked()
{
    TaskDialog dialog(this);

    // find out the current project
    QListWidgetItem *item = ui->projectListWidget->currentItem();
    if (item) {
        int projectId = item->data(Qt::UserRole).toInt();

        // if not "All", pre-fill the project
        if (projectId != 0) {
            dialog.setDefaultProject(projectId);
        }
    }

    if (dialog.exec() == QDialog::Accepted) {
        Task task = dialog.getTask();

        if (Database::insertTask(task)) {
            qDebug() << "Task saved in project:" << task.getProjectId();

            // refresh by selected category
            if (item && item->data(Qt::UserRole).toInt() == 0) {
                loadTasks();
            } else {
                onProjectSelected();
            }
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

    // load tasks according to the current category
    QListWidgetItem *item = ui->projectListWidget->currentItem();
    int selectedProjectId = item ? item->data(Qt::UserRole).toInt() : 0;

    QList<Task> tasks;
    if (selectedProjectId == 0) {
        tasks = Database::getAllTasks();
    } else {
        tasks = Database::getTasksByProject(selectedProjectId);
    }

    if (currentRow >= tasks.size()) return;

    Task task = tasks[currentRow];

    TaskDialog dialog(this);
    dialog.setWindowTitle("Edit Task");
    dialog.setTask(task);

    if (dialog.exec() == QDialog::Accepted) {
        Task updatedTask = dialog.getTask();
        updatedTask.setId(task.getId());

        if (Database::updateTask(updatedTask)) {
            qDebug() << "Task updated!";

            // refresh
            if (selectedProjectId == 0) {
                loadTasks();
            } else {
                onProjectSelected();
            }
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

    // load tasks according to the current category
    QListWidgetItem *item = ui->projectListWidget->currentItem();
    int selectedProjectId = item ? item->data(Qt::UserRole).toInt() : 0;

    QList<Task> tasks;
    if (selectedProjectId == 0) {
        tasks = Database::getAllTasks();
    } else {
        tasks = Database::getTasksByProject(selectedProjectId);
    }

    if (currentRow >= tasks.size()) return;

    Task task = tasks[currentRow];

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Delete Task",
                                  "Are you sure you want to delete: " + task.getTitle() + "?",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        if (Database::deleteTask(task.getId())) {
            qDebug() << "Task deleted!";
            clearTaskDetail();

            // refresh
            if (selectedProjectId == 0) {
                loadTasks();
            } else {
                onProjectSelected();
            }
        }
    }
}

void MainWindow::loadProjects()
{
    ui->projectListWidget->clear();

    // add "All" item
    QListWidgetItem *allItem = new QListWidgetItem("● All");
    allItem->setData(Qt::UserRole, 0);
    ui->projectListWidget->addItem(allItem);

    // load projects from the database
    QList<Project> projects = Database::getAllProjects();

    for (const Project &project : projects) {
        QString iconName = project.getColor();  // icon - folder, work, school...

        QListWidgetItem *item = new QListWidgetItem(project.getName());

        QIcon icon(":/icons/resources/icons/" + iconName + ".svg");
        item->setIcon(icon);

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

        ui->taskTableWidget->setItem(i, 0, createTitleItem(task));
        ui->taskTableWidget->setItem(i, 1, createPriorityItem(task));

        QTableWidgetItem *statusItem = new QTableWidgetItem(task.getStatusString());
        if (task.getStatus() == 2) {  // Completed
            statusItem->setForeground(QBrush(QColor("#D2FFBF")));  // green
        }
        ui->taskTableWidget->setItem(i, 2, statusItem);
        ui->taskTableWidget->setItem(i, 3, new QTableWidgetItem(task.getDeadline().toString("dd.MM.yyyy")));
    }

    qDebug() << "Loaded" << tasks.size() << "tasks for project" << projectId;
}

void MainWindow::onNewProjectClicked()
{
    ProjectDialog dialog(this);

    if (dialog.exec() == QDialog::Accepted) {
        QString name = dialog.getName();
        QString icon = dialog.getIcon();

        if (!name.isEmpty()) {
            if (Database::insertProject(name, icon)) {
                qDebug() << "Project created:" << name << "with icon:" << icon;
                loadProjects();
                loadDetailProjects();
            }
        }
    }
}

void MainWindow::onTaskSelected()
{
    int currentRow = ui->taskTableWidget->currentRow();
    if (currentRow < 0) return;

    // find out which category is selected
    QListWidgetItem *item = ui->projectListWidget->currentItem();
    int selectedProjectId = item ? item->data(Qt::UserRole).toInt() : 0;

    // load tasks according to the selected category
    QList<Task> tasks;
    if (selectedProjectId == 0) {
        tasks = Database::getAllTasks();  // all
    } else {
        tasks = Database::getTasksByProject(selectedProjectId);  // selected category
    }

    if (currentRow >= tasks.size()) return;

    Task task = tasks[currentRow];
    showTaskDetail(task);

    qDebug() << "Selected task:" << task.getTitle() << "from project:" << task.getProjectId();
}

void MainWindow::showTaskDetail(const Task& task)
{
    currentTaskId = task.getId();

    ui->detailTitleLineEdit->setText(task.getTitle());
    ui->detailDescriptionTextEdit->setPlainText(task.getDescription());
    ui->detailPriorityComboBox->setCurrentIndex(task.getPriority());
    ui->detailStatusComboBox->setCurrentIndex(task.getStatus());
    ui->detailDeadlineDateEdit->setDate(task.getDeadline());

    // set the project in the ComboBox
    for (int i = 0; i < ui->detailProjectComboBox->count(); ++i) {
        if (ui->detailProjectComboBox->itemData(i).toInt() == task.getProjectId()) {
            ui->detailProjectComboBox->setCurrentIndex(i);
            break;
        }
    }

    // uodate date
    ui->currentTime->setText(QDateTime::currentDateTime().toString("dd/MM/yyyy"));

    qDebug() << "Showing task:" << task.getTitle();
}

void MainWindow::clearTaskDetail()
{
    currentTaskId = -1;

    ui->detailTitleLineEdit->clear();
    ui->detailDescriptionTextEdit->clear();
    ui->detailPriorityComboBox->setCurrentIndex(0);
    ui->detailStatusComboBox->setCurrentIndex(0);
    ui->detailDeadlineDateEdit->setDate(QDate::currentDate());
    ui->currentTime->setText("");
}

void MainWindow::onDetailSaveClicked()
{
    if (currentTaskId == -1) {
        qDebug() << "No task selected";
        return;
    }

    int newProjectId = ui->detailProjectComboBox->currentData().toInt();

    //qDebug() << "=== SAVE DEBUG ===";
    //qDebug() << "Task ID:" << currentTaskId;
    //qDebug() << "New Project ID:" << newProjectId;

    Task updatedTask(
        currentTaskId,
        ui->detailTitleLineEdit->text(),
        ui->detailDescriptionTextEdit->toPlainText(),
        ui->detailPriorityComboBox->currentIndex(),
        ui->detailStatusComboBox->currentIndex(),
        ui->detailDeadlineDateEdit->date(),
        newProjectId
        );

    if (Database::updateTask(updatedTask)) {
        qDebug() << "Task saved in project:" << newProjectId;

        // find the current category in the sidebar
        QListWidgetItem *item = ui->projectListWidget->currentItem();
        int currentSidebarProject = item ? item->data(Qt::UserRole).toInt() : 0;

        qDebug() << "Current sidebar project:" << currentSidebarProject;
        qDebug() << "Task moved to project:" << newProjectId;

        // if the category has changed and we are NOT in "All"
        if (currentSidebarProject != 0 && currentSidebarProject != newProjectId) {
            qDebug() << "Task moved to different project - switching view";

            // switch the sidebar to a new project
            for (int i = 0; i < ui->projectListWidget->count(); ++i) {
                QListWidgetItem *projectItem = ui->projectListWidget->item(i);
                if (projectItem->data(Qt::UserRole).toInt() == newProjectId) {
                    ui->projectListWidget->setCurrentItem(projectItem);
                    onProjectSelected();  // refresh with a new project
                    break;
                }
            }

            clearTaskDetail();
        } else {
            // the category has not changed OR we are in "All"
            if (currentSidebarProject == 0) {
                loadTasks();  // All
            } else {
                onProjectSelected();  // refresh
            }

            // try selecting the task again
            int currentRow = ui->taskTableWidget->currentRow();
            if (currentRow >= 0 && currentRow < ui->taskTableWidget->rowCount()) {
                ui->taskTableWidget->selectRow(currentRow);
                showTaskDetail(updatedTask);
            } else {
                clearTaskDetail();
            }
        }
    }
}
void MainWindow::onDetailDeleteClicked()
{
    if (currentTaskId == -1) {
        qDebug() << "No task selected";
        return;
    }

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Delete Task",
                                  "Are you sure you want to delete this task?",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        if (Database::deleteTask(currentTaskId)) {
            qDebug() << "Task deleted!";
            clearTaskDetail();
            loadTasks();
        }
    }
}

void MainWindow::loadDetailProjects()
{
    ui->detailProjectComboBox->clear();

    QList<Project> projects = Database::getAllProjects();

    for (const Project &project : projects) {
        ui->detailProjectComboBox->addItem(project.getName(), project.getId());
    }
}

void MainWindow::showProjectContextMenu(const QPoint &pos)
{
    QListWidgetItem *item = ui->projectListWidget->itemAt(pos);
    if (!item) return;

    int projectId = item->data(Qt::UserRole).toInt();

    if (projectId == 0) return;

    QMenu contextMenu(this);
    QAction *deleteAction = contextMenu.addAction("Delete Project");

    QAction *selectedAction = contextMenu.exec(ui->projectListWidget->mapToGlobal(pos));

    if (selectedAction == deleteAction) {
        onDeleteProject();
    }
}

void MainWindow::onDeleteProject()
{
    QListWidgetItem *item = ui->projectListWidget->currentItem();
    if (!item) return;

    int projectId = item->data(Qt::UserRole).toInt();

    // cannot delete "All"
    if (projectId == 0) {
        QMessageBox::warning(this, "Cannot Delete", "Cannot delete 'All' category.");
        return;
    }

    // check how many tasks the project has
    QList<Task> tasks = Database::getTasksByProject(projectId);

    if (!tasks.isEmpty()) {
        // the project contains task
        QMessageBox::warning(this, "Cannot Delete Category",
                             QString("This project contains %1 task(s).\n\n"
                                     "Please move or delete all tasks before deleting the project.")
                                 .arg(tasks.size()));
        return;
    }

    // the project is empty - we can delete it
    QString projectName = item->text();

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Delete Category",
                                  "Are you sure you want to delete category:\n" + projectName + "?",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        if (Database::deleteProject(projectId)) {
            qDebug() << "Project deleted:" << projectName;
            loadProjects();
            loadDetailProjects();
            clearTaskDetail();
            loadTasks();  // show All
        }
    }
}

void MainWindow::onSearchTextChanged(const QString &text)
{
    QString searchText = text.toLower();

    for (int row = 0; row < ui->taskTableWidget->rowCount(); ++row) {
        bool match = false;

        // search in Title (column 0)
        QTableWidgetItem *titleItem = ui->taskTableWidget->item(row, 0);
        if (titleItem && titleItem->text().toLower().contains(searchText)) {
            match = true;
        }

        // search in Description (we need to load it from the DB)
        // or just search in title, priority, status

        // show/hide row
        ui->taskTableWidget->setRowHidden(row, !match);
    }
}

void MainWindow::onSortChanged(int index)
{
    if (index == 0) {
        // "Sort by" placeholder - do nothing
        return;
    }

    // 0 = Header, 1 = Title, 2 = Priority, 3 = Status, 4 = Deadline

    switch (index) {
    case 1: // title
        ui->taskTableWidget->sortItems(0, Qt::AscendingOrder);
        break;
    case 2: // priority
        ui->taskTableWidget->sortItems(1, Qt::AscendingOrder);
        break;
    case 23: // status
        ui->taskTableWidget->sortItems(2, Qt::AscendingOrder);
        break;
    case 4: // deadline
        ui->taskTableWidget->sortItems(3, Qt::AscendingOrder);
        break;
    }
}

void MainWindow::onExportAll()
{
    QList<Task> tasks = Database::getAllTasks();
    exportToCSV(tasks, "all_tasks");
}

void MainWindow::onExportCurrent()
{
    QListWidgetItem *item = ui->projectListWidget->currentItem();
    if (!item) return;

    int projectId = item->data(Qt::UserRole).toInt();
    QString projectName = item->text().remove(QRegExp("[^a-zA-Z0-9_-]")); // clean up the name

    QList<Task> tasks;
    if (projectId == 0) {
        tasks = Database::getAllTasks();
    } else {
        tasks = Database::getTasksByProject(projectId);
    }

    exportToCSV(tasks, projectName);
}

void MainWindow::exportToCSV(const QList<Task>& tasks, const QString& defaultName)
{
    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Export Tasks to CSV",
        QDir::homePath() + "/" + defaultName + ".csv",
        "CSV Files (*.csv);;All Files (*)"
        );

    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Export Failed", "Could not open file for writing.");
        return;
    }

    QTextStream out(&file);

    // Header
    out << "Title,Description,Priority,Status,Deadline,Project\n";

    // Data
    for (const Task &task : tasks) {
        // find the project name
        QList<Project> projects = Database::getAllProjects();
        QString projectName = "Unknown";
        for (const Project &p : projects) {
            if (p.getId() == task.getProjectId()) {
                projectName = p.getName();
                break;
            }
        }

        // escape CSV (due to commas in the text)
        QString title = task.getTitle();
        QString desc = task.getDescription();

        if (title.contains(',') || title.contains('"')) {
            title = "\"" + title.replace("\"", "\"\"") + "\"";
        }
        if (desc.contains(',') || desc.contains('"')) {
            desc = "\"" + desc.replace("\"", "\"\"") + "\"";
        }

        out << title << ","
            << desc << ","
            << task.getPriorityString() << ","
            << task.getStatusString() << ","
            << task.getDeadline().toString("dd.MM.yyyy") << ","
            << projectName << "\n";
    }

    file.close();

    QMessageBox::information(this, "Export Successful",
                             QString("Exported %1 tasks to:\n%2")
                                 .arg(tasks.size())
                                 .arg(fileName));
}

QTableWidgetItem* MainWindow::createTitleItem(const Task& task)
{
    QTableWidgetItem *titleItem = new QTableWidgetItem(task.getTitle());

    // add checkbox
    titleItem->setFlags(titleItem->flags() | Qt::ItemIsUserCheckable);

    // set the checkbox state according to the status
    if (task.getStatus() == 2) {  // completed
        titleItem->setCheckState(Qt::Checked);

        // strikethrough text
        QFont font = titleItem->font();
        font.setStrikeOut(true);
        titleItem->setFont(font);
        titleItem->setForeground(QBrush(QColor("#999999")));  // grey barva
    } else {
        titleItem->setCheckState(Qt::Unchecked);
    }

    return titleItem;
}

void MainWindow::onTaskItemChanged(QTableWidgetItem *item)
{


    // ignore the changes we make
    if (m_updatingTaskItem) return;

    if (item->column() != 0) return;

    int row = item->row();

    QListWidgetItem *projectItem = ui->projectListWidget->currentItem();
    int selectedProjectId = projectItem ? projectItem->data(Qt::UserRole).toInt() : 0;

    QList<Task> tasks;
    if (selectedProjectId == 0) {
        tasks = Database::getAllTasks();
    } else {
        tasks = Database::getTasksByProject(selectedProjectId);
    }

    if (row >= tasks.size()) return;

    Task task = tasks[row];
    int newStatus = (item->checkState() == Qt::Checked) ? 2 : 0;

    if (task.getStatus() == newStatus) return;

    task.setStatus(newStatus);
    Database::updateTask(task);

    // set flag
    m_updatingTaskItem = true;

    QFont font = item->font();
    if (task.getStatus() == 2) {
        font.setStrikeOut(true);
        item->setFont(font);
        item->setForeground(QBrush(QColor("#999999")));
    } else {
        font.setStrikeOut(false);
        item->setFont(font);
        item->setForeground(QBrush(QColor("#000000")));
    }

    QTableWidgetItem *statusItem = new QTableWidgetItem(task.getStatusString());
    if (task.getStatus() == 2) {  // Completed
        statusItem->setForeground(QBrush(QColor("#D2FFBF")));  // green
    }
    ui->taskTableWidget->setItem(row, 2, statusItem);

    // clear flag
    m_updatingTaskItem = false;

    qDebug() << "Task" << task.getTitle() << "marked as" << task.getStatusString();
}
