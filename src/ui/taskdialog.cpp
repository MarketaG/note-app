#include "taskdialog.h"
#include "ui_taskdialog.h"
#include "database/database.h"
#include "models/project.h"
#include <QDate>
#include <QDialogButtonBox>
#include <QPushButton>

TaskDialog::TaskDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::TaskDialog)
{
    ui->setupUi(this);

    setWindowTitle("New Task");

    // load projects into ComboBox
    loadProjects();

    // set today's date
    ui->deadlineDateEdit->setDate(QDate::currentDate());
}

TaskDialog::~TaskDialog()
{
    delete ui;
}

void TaskDialog::loadProjects()
{
    ui->projectComboBox->clear();

    QList<Project> projects = Database::getAllProjects();

    for (const Project &project : projects) {
        ui->projectComboBox->addItem(project.getName(), project.getId());
    }

    // select the first project
    if (ui->projectComboBox->count() > 0) {
        ui->projectComboBox->setCurrentIndex(0);
    }
}

void TaskDialog::setDefaultProject(int projectId)
{
    // find the project in the ComboBox and select it
    for (int i = 0; i < ui->projectComboBox->count(); ++i) {
        if (ui->projectComboBox->itemData(i).toInt() == projectId) {
            ui->projectComboBox->setCurrentIndex(i);
            break;
        }
    }
}

Task TaskDialog::getTask() const
{
    int projectId = ui->projectComboBox->currentData().toInt();

    return Task(
        0,  // ID is set when inserted into the database
        ui->titleLineEdit->text(),
        ui->descriptionTextEdit->toPlainText(),
        ui->priorityComboBox->currentIndex(),
        ui->statusComboBox->currentIndex(),
        ui->deadlineDateEdit->date(),
        projectId  // use selected project
        );
}

void TaskDialog::setTask(const Task& task)
{
    ui->titleLineEdit->setText(task.getTitle());
    ui->descriptionTextEdit->setPlainText(task.getDescription());
    ui->priorityComboBox->setCurrentIndex(task.getPriority());
    ui->statusComboBox->setCurrentIndex(task.getStatus());
    ui->deadlineDateEdit->setDate(task.getDeadline());

    // set up project
    setDefaultProject(task.getProjectId());
}
