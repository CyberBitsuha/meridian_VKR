/****************************************************************************
** Meta object code from reading C++ file 'pm_sod.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.10.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../NetworkLib/interface/pm_sod.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'pm_sod.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN10NetworkLib9Interface6PM_SODE_t {};
} // unnamed namespace

template <> constexpr inline auto NetworkLib::Interface::PM_SOD::qt_create_metaobjectdata<qt_meta_tag_ZN10NetworkLib9Interface6PM_SODE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "NetworkLib::Interface::PM_SOD",
        "clientConnected",
        "",
        "uint32_t",
        "clientId",
        "clientDisconnected",
        "errorOccurred",
        "error",
        "initializationReceived",
        "Data::NK",
        "nk",
        "Data::BEKP",
        "bekp",
        "Data::Meteo",
        "meteo",
        "processReceived",
        "Data::Process",
        "process",
        "resultReceived",
        "Data::MainResult",
        "result",
        "rdReceived",
        "Data::RD",
        "rd",
        "udReceived",
        "Data::UD",
        "ud",
        "nkReceived",
        "bekpReceived",
        "meteoReceived",
        "flagDetected",
        "Data::UpdateFlagDetected",
        "flag",
        "onNewConnection",
        "onClientDisconnected",
        "onClientReadyRead",
        "onClientError",
        "QAbstractSocket::SocketError",
        "socketError"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'clientConnected'
        QtMocHelpers::SignalData<void(uint32_t)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 },
        }}),
        // Signal 'clientDisconnected'
        QtMocHelpers::SignalData<void(uint32_t)>(5, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 },
        }}),
        // Signal 'errorOccurred'
        QtMocHelpers::SignalData<void(const QString &)>(6, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 7 },
        }}),
        // Signal 'initializationReceived'
        QtMocHelpers::SignalData<void(uint32_t, const Data::NK &, const Data::BEKP &, const Data::Meteo &)>(8, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 }, { 0x80000000 | 9, 10 }, { 0x80000000 | 11, 12 }, { 0x80000000 | 13, 14 },
        }}),
        // Signal 'processReceived'
        QtMocHelpers::SignalData<void(uint32_t, const Data::Process &)>(15, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 }, { 0x80000000 | 16, 17 },
        }}),
        // Signal 'resultReceived'
        QtMocHelpers::SignalData<void(uint32_t, const Data::MainResult &)>(18, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 }, { 0x80000000 | 19, 20 },
        }}),
        // Signal 'rdReceived'
        QtMocHelpers::SignalData<void(uint32_t, const Data::RD &)>(21, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 }, { 0x80000000 | 22, 23 },
        }}),
        // Signal 'udReceived'
        QtMocHelpers::SignalData<void(uint32_t, const Data::UD &)>(24, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 }, { 0x80000000 | 25, 26 },
        }}),
        // Signal 'nkReceived'
        QtMocHelpers::SignalData<void(uint32_t, const Data::NK &)>(27, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 }, { 0x80000000 | 9, 10 },
        }}),
        // Signal 'bekpReceived'
        QtMocHelpers::SignalData<void(uint32_t, const Data::BEKP &)>(28, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 }, { 0x80000000 | 11, 12 },
        }}),
        // Signal 'meteoReceived'
        QtMocHelpers::SignalData<void(uint32_t, const Data::Meteo &)>(29, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 }, { 0x80000000 | 13, 14 },
        }}),
        // Signal 'flagDetected'
        QtMocHelpers::SignalData<void(uint32_t, const Data::UpdateFlagDetected &)>(30, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 }, { 0x80000000 | 31, 32 },
        }}),
        // Slot 'onNewConnection'
        QtMocHelpers::SlotData<void()>(33, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onClientDisconnected'
        QtMocHelpers::SlotData<void()>(34, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onClientReadyRead'
        QtMocHelpers::SlotData<void()>(35, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onClientError'
        QtMocHelpers::SlotData<void(QAbstractSocket::SocketError)>(36, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 37, 38 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<PM_SOD, qt_meta_tag_ZN10NetworkLib9Interface6PM_SODE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject NetworkLib::Interface::PM_SOD::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10NetworkLib9Interface6PM_SODE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10NetworkLib9Interface6PM_SODE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN10NetworkLib9Interface6PM_SODE_t>.metaTypes,
    nullptr
} };

void NetworkLib::Interface::PM_SOD::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<PM_SOD *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->clientConnected((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1]))); break;
        case 1: _t->clientDisconnected((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1]))); break;
        case 2: _t->errorOccurred((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 3: _t->initializationReceived((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<Data::NK>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<Data::BEKP>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<Data::Meteo>>(_a[4]))); break;
        case 4: _t->processReceived((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<Data::Process>>(_a[2]))); break;
        case 5: _t->resultReceived((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<Data::MainResult>>(_a[2]))); break;
        case 6: _t->rdReceived((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<Data::RD>>(_a[2]))); break;
        case 7: _t->udReceived((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<Data::UD>>(_a[2]))); break;
        case 8: _t->nkReceived((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<Data::NK>>(_a[2]))); break;
        case 9: _t->bekpReceived((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<Data::BEKP>>(_a[2]))); break;
        case 10: _t->meteoReceived((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<Data::Meteo>>(_a[2]))); break;
        case 11: _t->flagDetected((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<Data::UpdateFlagDetected>>(_a[2]))); break;
        case 12: _t->onNewConnection(); break;
        case 13: _t->onClientDisconnected(); break;
        case 14: _t->onClientReadyRead(); break;
        case 15: _t->onClientError((*reinterpret_cast<std::add_pointer_t<QAbstractSocket::SocketError>>(_a[1]))); break;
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
        if (QtMocHelpers::indexOfMethod<void (PM_SOD::*)(uint32_t )>(_a, &PM_SOD::clientConnected, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (PM_SOD::*)(uint32_t )>(_a, &PM_SOD::clientDisconnected, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (PM_SOD::*)(const QString & )>(_a, &PM_SOD::errorOccurred, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (PM_SOD::*)(uint32_t , const Data::NK & , const Data::BEKP & , const Data::Meteo & )>(_a, &PM_SOD::initializationReceived, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (PM_SOD::*)(uint32_t , const Data::Process & )>(_a, &PM_SOD::processReceived, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (PM_SOD::*)(uint32_t , const Data::MainResult & )>(_a, &PM_SOD::resultReceived, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (PM_SOD::*)(uint32_t , const Data::RD & )>(_a, &PM_SOD::rdReceived, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (PM_SOD::*)(uint32_t , const Data::UD & )>(_a, &PM_SOD::udReceived, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (PM_SOD::*)(uint32_t , const Data::NK & )>(_a, &PM_SOD::nkReceived, 8))
            return;
        if (QtMocHelpers::indexOfMethod<void (PM_SOD::*)(uint32_t , const Data::BEKP & )>(_a, &PM_SOD::bekpReceived, 9))
            return;
        if (QtMocHelpers::indexOfMethod<void (PM_SOD::*)(uint32_t , const Data::Meteo & )>(_a, &PM_SOD::meteoReceived, 10))
            return;
        if (QtMocHelpers::indexOfMethod<void (PM_SOD::*)(uint32_t , const Data::UpdateFlagDetected & )>(_a, &PM_SOD::flagDetected, 11))
            return;
    }
}

const QMetaObject *NetworkLib::Interface::PM_SOD::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *NetworkLib::Interface::PM_SOD::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10NetworkLib9Interface6PM_SODE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int NetworkLib::Interface::PM_SOD::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 16)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 16;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 16)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 16;
    }
    return _id;
}

// SIGNAL 0
void NetworkLib::Interface::PM_SOD::clientConnected(uint32_t _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void NetworkLib::Interface::PM_SOD::clientDisconnected(uint32_t _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void NetworkLib::Interface::PM_SOD::errorOccurred(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}

// SIGNAL 3
void NetworkLib::Interface::PM_SOD::initializationReceived(uint32_t _t1, const Data::NK & _t2, const Data::BEKP & _t3, const Data::Meteo & _t4)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1, _t2, _t3, _t4);
}

// SIGNAL 4
void NetworkLib::Interface::PM_SOD::processReceived(uint32_t _t1, const Data::Process & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1, _t2);
}

// SIGNAL 5
void NetworkLib::Interface::PM_SOD::resultReceived(uint32_t _t1, const Data::MainResult & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1, _t2);
}

// SIGNAL 6
void NetworkLib::Interface::PM_SOD::rdReceived(uint32_t _t1, const Data::RD & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1, _t2);
}

// SIGNAL 7
void NetworkLib::Interface::PM_SOD::udReceived(uint32_t _t1, const Data::UD & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 7, nullptr, _t1, _t2);
}

// SIGNAL 8
void NetworkLib::Interface::PM_SOD::nkReceived(uint32_t _t1, const Data::NK & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 8, nullptr, _t1, _t2);
}

// SIGNAL 9
void NetworkLib::Interface::PM_SOD::bekpReceived(uint32_t _t1, const Data::BEKP & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 9, nullptr, _t1, _t2);
}

// SIGNAL 10
void NetworkLib::Interface::PM_SOD::meteoReceived(uint32_t _t1, const Data::Meteo & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 10, nullptr, _t1, _t2);
}

// SIGNAL 11
void NetworkLib::Interface::PM_SOD::flagDetected(uint32_t _t1, const Data::UpdateFlagDetected & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 11, nullptr, _t1, _t2);
}
QT_WARNING_POP
