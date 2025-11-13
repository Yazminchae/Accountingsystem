QT       += core gui sql charts

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    authservice.cpp \
    databasemanager.cpp \
    exportservice.cpp \
    logindialog.cpp \
    main.cpp \
    mainwindow.cpp \
    queryservice.cpp \
    recorddialog.cpp \
    recordlistdialog.cpp \
    statisticsservice.cpp \
    statsdialog.cpp \
    transaction.cpp \
    transactionmanager.cpp \
    user.cpp

HEADERS += \
    authservice.h \
    databasemanager.h \
    exportservice.h \
    logindialog.h \
    mainwindow.h \
    queryservice.h \
    recorddialog.h \
    recordlistdialog.h \
    statisticsservice.h \
    statsdialog.h \
    transaction.h \
    transactionmanager.h \
    user.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
