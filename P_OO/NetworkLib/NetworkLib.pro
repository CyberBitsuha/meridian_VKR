QT -= gui
QT += network

TARGET = NetworkLib
TEMPLATE = lib
CONFIG += staticlib c++11

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    interface/pm_cod.cpp \
    interface/pm_sod.cpp \
    networklib.cpp \
    serialization/hotserialization.cpp \
    serialization/warmserialization.cpp

HEADERS += \
    buffers/hotbuffer.h \
    buffers/warmbuffer.h \
    core/commands.h \
    core/config.h \
    data/bekp.h \
    data/control.h \
    data/meteo.h \
    data/nk.h \
    data/rd.h \
    data/types.h \
    data/ud.h \
    data/update.h \
    interface/pm_cod.h \
    interface/pm_sod.h \
    networklib.h \
    serialization/SerializationSizes.h \
    serialization/hotserialization.h \
    serialization/warmserialization.h \
    serialization/warmserialization.h

# Default rules for deployment.
unix {
    target.path = $$[QT_INSTALL_PLUGINS]/generic
}
!isEmpty(target.path): INSTALLS += target
