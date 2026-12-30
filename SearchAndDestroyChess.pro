# The game SearchAndDestroyChess

lessThan(QT_MAJOR_VERSION, 6): error("SearchAndDestroyChess needs Qt 6")

QT += core gui widgets
CONFIG += c++17

TARGET = searchanddestroychess
TEMPLATE = app

!wasm:!msvc {
  QMAKE_CXXFLAGS += -Wall -Wextra -Wshadow -Wnon-virtual-dtor -pedantic -Werror
}

SOURCES += \
    main.cpp \
    chessgame.cpp \
    qtchesswindow.cpp

HEADERS += \
    chessgame.h \
    qtchesswindow.h

RESOURCES += searchanddestroychess.qrc
