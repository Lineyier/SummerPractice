QT += core gui widgets network

CONFIG += c++17 console
CONFIG -= app_bundle

TEMPLATE = app
TARGET = GladiatorsQt

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    drawingwidget.cpp \
    networkmanager.cpp

HEADERS += \
    mainwindow.h \
    drawingwidget.h \
    networkmanager.h

FORMS += \
    mainwindow.ui
