#-------------------------------------------------
#
# Project created by QtCreator 2026-04-08T09:08:00
#
#-------------------------------------------------

QT += gui widgets
QT += core gui network
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets


INCLUDEPATH += $$PWD/../NetworkLib

LIBS += "E:\build-NetworkLib-Desktop_Qt_5_5_1_MSVC2013_32bit-Debug\debug\NetworkLib.lib"
TARGET = pup
TEMPLATE = app


SOURCES += main.cpp\
        mainwindow.cpp \
    data_manager.cpp \
    model_lib.cpp \
    simulation_engine.cpp \

HEADERS  += mainwindow.h \
    data_manager.h \
    model_lib.h \
    simulation_engine.h \
    structures.h \
    state.h

FORMS    += mainwindow.ui

CONFIG += c++11
