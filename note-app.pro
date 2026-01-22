QT       += core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

DEFINES += QT_DEPRECATED_WARNINGS

# Include path
INCLUDEPATH += src

# Source files
SOURCES += \
    main.cpp \
    src/ui/mainwindow.cpp \
    src/ui/taskdialog.cpp \
    src/ui/projectdialog.cpp \
    src/database/database.cpp \
    src/models/task.cpp \
    src/models/project.cpp

HEADERS += \
    src/ui/mainwindow.h \
    src/ui/taskdialog.h \
    src/ui/projectdialog.h \
    src/database/database.h \
    src/models/task.h \
    src/models/project.h

FORMS += \
    src/ui/mainwindow.ui \
    src/ui/taskdialog.ui \
    src/ui/projectdialog.ui

# Resources
RESOURCES += resources.qrc

# Default rules for deployment
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
