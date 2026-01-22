#include "projectdialog.h"
#include "ui_projectdialog.h"
#include <QIcon>

ProjectDialog::ProjectDialog(QWidget *parent) :
QDialog(parent),
ui(new Ui::ProjectDialog)
{
ui->setupUi(this);

setWindowTitle("Add New Category");

// add icons to ComboBox
ui->iconComboBox->addItem(QIcon(":/icons/resources/icons/folder.svg"), "Folder", "folder");
ui->iconComboBox->addItem(QIcon(":/icons/resources/icons/work.svg"), "Work", "work");
ui->iconComboBox->addItem(QIcon(":/icons/resources/icons/school.svg"), "School", "school");
ui->iconComboBox->addItem(QIcon(":/icons/resources/icons/home.svg"), "Home", "home");
ui->iconComboBox->addItem(QIcon(":/icons/resources/icons/health.svg"), "Health", "health");
ui->iconComboBox->addItem(QIcon(":/icons/resources/icons/shopping.svg"), "Shopping", "shopping");
}

ProjectDialog::~ProjectDialog()
{
delete ui;
}

QString ProjectDialog::getName() const
{
return ui->nameLineEdit->text();
}

QString ProjectDialog::getIcon() const
{
return ui->iconComboBox->currentData().toString();
}
