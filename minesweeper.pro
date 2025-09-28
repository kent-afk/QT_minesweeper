TARGET = minesweeper
TEMPLATE = app

CONFIG += c++17 strict_c++
QT += core widgets

INCLUDEPATH += include .

HEADERS += \
    include/mainwindow.h \
    include/settings.h \
    include/includes.h

SOURCES += \
    src/main.cpp \
    src/mainwindow.cpp \
    src/settings.cpp


contains(CONFIG, tests) {
    CONFIG += console
    QT -= gui

    SOURCES -= src/main.cpp
    SOURCES += test/tests.cpp

    INCLUDEPATH += $$GTEST_ROOT/include
    LIBS += -L$$GTEST_ROOT/lib -lgtest
}
