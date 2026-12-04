#-------------------------------------------------
#
# Project created by QtCreator 2026-04-21T09:53:51
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = PM_OO_v2
TEMPLATE = app


SOURCES += main.cpp\
        mainwindow.cpp \
    simulationengine.cpp \
    maprenderer.cpp \
    mapwidget.cpp

HEADERS  += mainwindow.h \
    geomath.h \
    baseentity.h \
    airvehicles.h \
    simulationengine.h \
    maprenderer.h \
    mapwidget.h \
    transfersructur.h \
    datamapper.h

FORMS    += mainwindow.ui
