# The tests of SearchAndDestroyChess. Run with: ./searchanddestroychess_test

lessThan(QT_MAJOR_VERSION, 6): error("SearchAndDestroyChess needs Qt 6")

QT += core gui widgets
CONFIG += c++17

TARGET = searchanddestroychess_test
TEMPLATE = app

!wasm:!msvc {
  QMAKE_CXXFLAGS += -Wall -Wextra -Wshadow -Wnon-virtual-dtor -pedantic -Werror
}

SOURCES += \
    searchanddestroychess_test.cpp \
    chessgame.cpp \
    qtchesswindow.cpp

HEADERS += \
    chessgame.h \
    qtchesswindow.h

RESOURCES += searchanddestroychess.qrc

QT += testlib
CONFIG += console
CONFIG -= app_bundle
