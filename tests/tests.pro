QT += testlib sql

CONFIG += console testcase c++17
TEMPLATE = app
TARGET = addressbook-tests

SOURCES += \
    tst_contactrepository.cpp \
    ../src/contactrepository.cpp \
    ../src/contactvalidator.cpp

HEADERS += \
    ../src/contact.h \
    ../src/contactrepository.h \
    ../src/contactvalidator.h
