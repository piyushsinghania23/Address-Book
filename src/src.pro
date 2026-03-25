QT += widgets sql

CONFIG += c++17
TEMPLATE = app
TARGET = addressbook-management

SOURCES += \
    contactdialog.cpp \
    contactmodel.cpp \
    contactrepository.cpp \
    contactvalidator.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    contact.h \
    contactdialog.h \
    contactmodel.h \
    contactrepository.h \
    contactvalidator.h \
    mainwindow.h
