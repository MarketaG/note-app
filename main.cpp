#include "ui/mainwindow.h"
#include "database/database.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // connect database
    if (!Database::connect()) {
        return -1;
    }

    MainWindow w;
    w.show();
    return a.exec();
}
