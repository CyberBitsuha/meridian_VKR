/****************************************************************************
** Meta object code from reading C++ file 'pm_cod.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.10.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../NetworkLib/interface/pm_cod.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'pm_cod.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.10.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN10NetworkLib9Interface6PM_CODE_t {};
} // unnamed namespace

template <> constexpr inline auto NetworkLib::Interface::PM_COD::qt_create_metaobjectdata<qt_meta_tag_ZN10NetworkLib9Interface6PM_CODE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "NetworkLib::Interface::PM_COD",
        "connected",
        "",
        "disconnected",
        "errorOccurred",
        "error",
        "processReceived",
        "Data::Process",
        "process",
        "resultReceived",
        "Data::MainResult",
        "result",
        "telemetryReceived",
        "Data::TelemetryUpdate",
        "update",
        "rdReceived",
        "Data::RD",
        "rd",
        "udReceived",
        "Data::UD",
        "ud",
        "nkReceived",
        "Data::NK",
        "nk",
        "bekpReceived",
        "Data::BEKP",
        "bekp",
        "meteoReceived",
        "Data::Meteo",
        "meteo",
        "flagDetected",
        "Data::UpdateFlagDetected",
        "flag",
        "onTcpConnected",
        "onTcpDisconnected",
        "onTcpReadyRead",
        "onTcpError",
        "QAbstractSocket::SocketError",
        "socketError",
        "onUdpReadyRead"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'connected'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'disconnected'
        QtMocHelpers::SignalData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'errorOccurred'
        QtMocHelpers::SignalData<void(const QString &)>(4, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 5 },
        }}),
        // Signal 'processReceived'
        QtMocHelpers::SignalData<void(const Data::Process &)>(6, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 7, 8 },
        }}),
        // Signal 'resultReceived'
        QtMocHelpers::SignalData<void(const Data::MainResult &)>(9, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 10, 11 },
        }}),
        // Signal 'telemetryReceived'
        QtMocHelpers::SignalData<void(const Data::TelemetryUpdate &)>(12, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 13, 14 },
        }}),
        // Signal 'rdReceived'
        QtMocHelpers::SignalData<void(const Data::RD &)>(15, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 16, 17 },
        }}),
        // Signal 'udReceived'
        QtMocHelpers::SignalData<void(const Data::UD &)>(18, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 19, 20 },
        }}),
        // Signal 'nkReceived'
        QtMocHelpers::SignalData<void(const Data::NK &)>(21, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 22, 23 },
        }}),
        // Signal 'bekpReceived'
        QtMocHelpers::SignalData<void(const Data::BEKP &)>(24, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 25, 26 },
        }}),
        // Signal 'meteoReceived'
        QtMocHelpers::SignalData<void(const Data::Meteo &)>(27, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 28, 29 },
        }}),
        // Signal 'flagDetected'
        QtMocHelpers::SignalData<void(const Data::UpdateFlagDetected &)>(30, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 31, 32 },
        }}),
        // Slot 'onTcpConnected'
        QtMocHelpers::SlotData<void()>(33, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onTcpDisconnected'
        QtMocHelpers::SlotData<void()>(34, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onTcpReadyRead'
        QtMocHelpers::SlotData<void()>(35, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onTcpError'
        QtMocHelpers::SlotData<void(QAbstractSocket::SocketError)>(36, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 37, 38 },
        }}),
        // Slot 'onUdpReadyRead'
        QtMocHelpers::SlotData<void()>(39, 2, QMC::AccessPrivate, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<PM_COD, qt_meta_tag_ZN10NetworkLib9Interface6PM_CODE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject NetworkLib::Interface::PM_COD::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10NetworkLib9Interface6PM_CODE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10NetworkLib9Interface6PM_CODE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN10NetworkLib9Interface6PM_CODE_t>.metaTypes,
    nullptr
} };

void NetworkLib::Interface::PM_COD::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<PM_COD *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->connected(); break;
        case 1: _t->disconnected(); break;
        case 2: _t->errorOccurred((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 3: _t->processReceived((*reinterpret_cast<std::add_pointer_t<Data::Process>>(_a[1]))); break;
        case 4: _t->resultReceived((*reinterpret_cast<std::add_pointer_t<Data::MainResult>>(_a[1]))); break;
        case 5: _t->telemetryReceived((*reinterpret_cast<std::add_pointer_t<Data::TelemetryUpdate>>(_a[1]))); break;
        case 6: _t->rdReceived((*reinterpret_cast<std::add_pointer_t<Data::RD>>(_a[1]))); break;
        case 7: _t->udReceived((*reinterpret_cast<std::add_pointer_t<Data::UD>>(_a[1]))); break;
        case 8: _t->nkReceived((*reinterpret_cast<std::add_pointer_t<Data::NK>>(_a[1]))); break;
        case 9: _t->bekpReceived((*reinterpret_cast<std::add_pointer_t<Data::BEKP>>(_a[1]))); break;
        case 10: _t->meteoReceived((*reinterpret_cast<std::add_pointer_t<Data::Meteo>>(_a[1]))); break;
        case 11: _t->flagDetected((*reinterpret_cast<std::add_pointer_t<Data::UpdateFlagDetected>>(_a[1]))); break;
        case 12: _t->onTcpConnected(); break;
        case 13: _t->onTcpDisconnected(); break;
        case 14: _t->onTcpReadyRead(); break;
        case 15: _t->onTcpError((*reinterpret_cast<std::add_pointer_t<QAbstractSocket::SocketError>>(_a[1]))); break;
        case 16: _t->onUdpReadyRead(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 15:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QAbstractSocket::SocketError >(); break;
            }
            break;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (PM_COD::*)()>(_a, &PM_COD::connected, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (PM_COD::*)()>(_a, &PM_COD::disconnected, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (PM_COD::*)(const QString & )>(_a, &PM_COD::errorOccurred, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (PM_COD::*)(const Data::Process & )>(_a, &PM_COD::processReceived, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (PM_COD::*)(const Data::MainResult & )>(_a, &PM_COD::resultReceived, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (PM_COD::*)(const Data::TelemetryUpdate & )>(_a, &PM_COD::telemetryReceived, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (PM_COD::*)(const Data::RD & )>(_a, &PM_COD::rdReceived, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (PM_COD::*)(const Data::UD & )>(_a, &PM_COD::udReceived, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (PM_COD::*)(const Data::NK & )>(_a, &PM_COD::nkReceived, 8))
            return;
        if (QtMocHelpers::indexOfMethod<void (PM_COD::*)(const Data::BEKP & )>(_a, &PM_COD::bekpReceived, 9))
            return;
        if (QtMocHelpers::indexOfMethod<void (PM_COD::*)(const Data::Meteo & )>(_a, &PM_COD::meteoReceived, 10))
            return;
        if (QtMocHelpers::indexOfMethod<void (PM_COD::*)(const Data::UpdateFlagDetected & )>(_a, &PM_COD::flagDetected, 11))
            return;
    }
}

const QMetaObject *NetworkLib::Interface::PM_COD::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *NetworkLib::Interface::PM_COD::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10NetworkLib9Interface6PM_CODE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int NetworkLib::Interface::PM_COD::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 17)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 17;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 17)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 17;
    }
    return _id;
}

// SIGNAL 0
void NetworkLib::Interface::PM_COD::connected()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void NetworkLib::Interface::PM_COD::disconnected()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void NetworkLib::Interface::PM_COD::errorOccurred(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}

// SIGNAL 3
void NetworkLib::Interface::PM_COD::processReceived(const Data::Process & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1);
}

// SIGNAL 4
void NetworkLib::Interface::PM_COD::resultReceived(const Data::MainResult & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1);
}

// SIGNAL 5
void NetworkLib::Interface::PM_COD::telemetryReceived(const Data::TelemetryUpdate & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1);
}

// SIGNAL 6
void NetworkLib::Interface::PM_COD::rdReceived(const Data::RD & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1);
}

// SIGNAL 7
void NetworkLib::Interface::PM_COD::udReceived(const Data::UD & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 7, nullptr, _t1);
}

// SIGNAL 8
void NetworkLib::Interface::PM_COD::nkReceived(const Data::NK & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 8, nullptr, _t1);
}

// SIGNAL 9
void NetworkLib::Interface::PM_COD::bekpReceived(const Data::BEKP & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 9, nullptr, _t1);
}

// SIGNAL 10
void NetworkLib::Interface::PM_COD::meteoReceived(const Data::Meteo & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 10, nullptr, _t1);
}

// SIGNAL 11
void NetworkLib::Interface::PM_COD::flagDetected(const Data::UpdateFlagDetected & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 11, nullptr, _t1);
}
QT_WARNING_POP
