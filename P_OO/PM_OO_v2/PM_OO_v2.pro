#-------------------------------------------------
#
# Project created by QtCreator 2026-04-21T09:53:51
#
#-------------------------------------------------

QT       += core gui network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = PM_OO_v2
TEMPLATE = app


SOURCES += main.cpp\
    ../NetworkLib/interface/pm_cod.cpp \
    ../NetworkLib/interface/pm_sod.cpp \
    ../NetworkLib/networklib.cpp \
    ../NetworkLib/serialization/hotserialization.cpp \
    ../NetworkLib/serialization/warmserialization.cpp \
        mainwindow.cpp \
    simulationengine.cpp \
    maprenderer.cpp \
    mapwidget.cpp

HEADERS  += mainwindow.h \
    ../NetworkLib/buffers/hotbuffer.h \
    ../NetworkLib/buffers/warmbuffer.h \
    ../NetworkLib/core/commands.h \
    ../NetworkLib/core/config.h \
    ../NetworkLib/data/bekp.h \
    ../NetworkLib/data/control.h \
    ../NetworkLib/data/meteo.h \
    ../NetworkLib/data/nk.h \
    ../NetworkLib/data/rd.h \
    ../NetworkLib/data/types.h \
    ../NetworkLib/data/ud.h \
    ../NetworkLib/data/update.h \
    ../NetworkLib/interface/pm_cod.h \
    ../NetworkLib/interface/pm_sod.h \
    ../NetworkLib/networklib.h \
    ../NetworkLib/serialization/SerializationSizes.h \
    ../NetworkLib/serialization/hotserialization.h \
    ../NetworkLib/serialization/warmserialization.h \
    geomath.h \
    baseentity.h \
    airvehicles.h \
    simulationengine.h \
    maprenderer.h \
    mapwidget.h \
    datamapper.h

FORMS    += mainwindow.ui

SUBDIRS += \
    ../NetworkLib/NetworkLib.pro

DISTFILES += \
    ../NetworkLib/NetworkLib.pro.user
