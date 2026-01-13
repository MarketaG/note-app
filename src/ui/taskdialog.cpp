#include "taskdialog.h"
#include "ui_taskdialog.h"
#include <QPushButton>
#include <QDate>

TaskDialog::TaskDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::TaskDialog)
{
    ui->setupUi(this);

    setWindowTitle("New Task");

    // change button text
    ui->buttonBox->button(QDialogButtonBox::Ok)->setText("Save");
    ui->buttonBox->button(QDialogButtonBox::Cancel)->setText("Cancel");

    // set today's date
    ui->deadlineDateEdit->setDate(QDate::currentDate());
}

TaskDialog::~TaskDialog()
{
    delete ui;
}

Task TaskDialog::getTask() const
{
    return Task(
        0,  // ID is set when inserted into the database
        ui->titleLineEdit->text(),
        ui->descriptionTextEdit->toPlainText(),
        ui->priorityComboBox->currentIndex(),
        ui->statusComboBox->currentIndex(),
        ui->deadlineDateEdit->date(),
        1  // default ID
        );
}

void TaskDialog::setTask(const Task& task)
{
    ui->titleLineEdit->setText(task.getTitle());
    ui->descriptionTextEdit->setPlainText(task.getDescription());
    ui->priorityComboBox->setCurrentIndex(task.getPriority());
    ui->statusComboBox->setCurrentIndex(task.getStatus());
    ui->deadlineDateEdit->setDate(task.getDeadline());
}
