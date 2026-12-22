/****************************************************************************
** Meta object code from reading C++ file 'CallService.hpp'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/core/CallService.hpp"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'CallService.hpp' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.5.3. It"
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

#ifdef QT_MOC_HAS_STRINGDATA
struct qt_meta_stringdata_CLASSCallServiceENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSCallServiceENDCLASS = QtMocHelpers::stringData(
    "CallService",
    "stateChanged",
    "",
    "clockChanged",
    "micLevelChanged",
    "controlsChanged",
    "frameChanged",
    "start",
    "peerId",
    "name",
    "video",
    "accept",
    "hangup",
    "poll",
    "toggleMute",
    "toggleCamera",
    "toggleSpeaker",
    "switchCamera",
    "state",
    "peerName",
    "peerAvatar",
    "clock",
    "micLevel",
    "muted",
    "cameraOn",
    "speakerOn",
    "cameraCount",
    "detail",
    "incoming"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSCallServiceENDCLASS_t {
    uint offsetsAndSizes[58];
    char stringdata0[12];
    char stringdata1[13];
    char stringdata2[1];
    char stringdata3[13];
    char stringdata4[16];
    char stringdata5[16];
    char stringdata6[13];
    char stringdata7[6];
    char stringdata8[7];
    char stringdata9[5];
    char stringdata10[6];
    char stringdata11[7];
    char stringdata12[7];
    char stringdata13[5];
    char stringdata14[11];
    char stringdata15[13];
    char stringdata16[14];
    char stringdata17[13];
    char stringdata18[6];
    char stringdata19[9];
    char stringdata20[11];
    char stringdata21[6];
    char stringdata22[9];
    char stringdata23[6];
    char stringdata24[9];
    char stringdata25[10];
    char stringdata26[12];
    char stringdata27[7];
    char stringdata28[9];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSCallServiceENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSCallServiceENDCLASS_t qt_meta_stringdata_CLASSCallServiceENDCLASS = {
    {
        QT_MOC_LITERAL(0, 11),  // "CallService"
        QT_MOC_LITERAL(12, 12),  // "stateChanged"
        QT_MOC_LITERAL(25, 0),  // ""
        QT_MOC_LITERAL(26, 12),  // "clockChanged"
        QT_MOC_LITERAL(39, 15),  // "micLevelChanged"
        QT_MOC_LITERAL(55, 15),  // "controlsChanged"
        QT_MOC_LITERAL(71, 12),  // "frameChanged"
        QT_MOC_LITERAL(84, 5),  // "start"
        QT_MOC_LITERAL(90, 6),  // "peerId"
        QT_MOC_LITERAL(97, 4),  // "name"
        QT_MOC_LITERAL(102, 5),  // "video"
        QT_MOC_LITERAL(108, 6),  // "accept"
        QT_MOC_LITERAL(115, 6),  // "hangup"
        QT_MOC_LITERAL(122, 4),  // "poll"
        QT_MOC_LITERAL(127, 10),  // "toggleMute"
        QT_MOC_LITERAL(138, 12),  // "toggleCamera"
        QT_MOC_LITERAL(151, 13),  // "toggleSpeaker"
        QT_MOC_LITERAL(165, 12),  // "switchCamera"
        QT_MOC_LITERAL(178, 5),  // "state"
        QT_MOC_LITERAL(184, 8),  // "peerName"
        QT_MOC_LITERAL(193, 10),  // "peerAvatar"
        QT_MOC_LITERAL(204, 5),  // "clock"
        QT_MOC_LITERAL(210, 8),  // "micLevel"
        QT_MOC_LITERAL(219, 5),  // "muted"
        QT_MOC_LITERAL(225, 8),  // "cameraOn"
        QT_MOC_LITERAL(234, 9),  // "speakerOn"
        QT_MOC_LITERAL(244, 11),  // "cameraCount"
        QT_MOC_LITERAL(256, 6),  // "detail"
        QT_MOC_LITERAL(263, 8)   // "incoming"
    },
    "CallService",
    "stateChanged",
    "",
    "clockChanged",
    "micLevelChanged",
    "controlsChanged",
    "frameChanged",
    "start",
    "peerId",
    "name",
    "video",
    "accept",
    "hangup",
    "poll",
    "toggleMute",
    "toggleCamera",
    "toggleSpeaker",
    "switchCamera",
    "state",
    "peerName",
    "peerAvatar",
    "clock",
    "micLevel",
    "muted",
    "cameraOn",
    "speakerOn",
    "cameraCount",
    "detail",
    "incoming"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSCallServiceENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
      13,   14, // methods
      13,  111, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       5,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   92,    2, 0x06,   14 /* Public */,
       3,    0,   93,    2, 0x06,   15 /* Public */,
       4,    0,   94,    2, 0x06,   16 /* Public */,
       5,    0,   95,    2, 0x06,   17 /* Public */,
       6,    0,   96,    2, 0x06,   18 /* Public */,

 // methods: name, argc, parameters, tag, flags, initial metatype offsets
       7,    3,   97,    2, 0x02,   19 /* Public */,
      11,    0,  104,    2, 0x02,   23 /* Public */,
      12,    0,  105,    2, 0x02,   24 /* Public */,
      13,    0,  106,    2, 0x02,   25 /* Public */,
      14,    0,  107,    2, 0x02,   26 /* Public */,
      15,    0,  108,    2, 0x02,   27 /* Public */,
      16,    0,  109,    2, 0x02,   28 /* Public */,
      17,    0,  110,    2, 0x02,   29 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // methods: parameters
    QMetaType::Void, QMetaType::Int, QMetaType::QString, QMetaType::Bool,    8,    9,   10,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // properties: name, type, flags
      18, QMetaType::QString, 0x00015001, uint(0), 0,
      10, QMetaType::Bool, 0x00015001, uint(0), 0,
      19, QMetaType::QString, 0x00015001, uint(0), 0,
      20, QMetaType::QString, 0x00015001, uint(0), 0,
       8, QMetaType::Int, 0x00015001, uint(0), 0,
      21, QMetaType::QString, 0x00015001, uint(1), 0,
      22, QMetaType::QReal, 0x00015001, uint(2), 0,
      23, QMetaType::Bool, 0x00015001, uint(3), 0,
      24, QMetaType::Bool, 0x00015001, uint(3), 0,
      25, QMetaType::Bool, 0x00015001, uint(3), 0,
      26, QMetaType::Int, 0x00015001, uint(3), 0,
      27, QMetaType::QString, 0x00015001, uint(0), 0,
      28, QMetaType::Bool, 0x00015001, uint(0), 0,

       0        // eod
};

Q_CONSTINIT const QMetaObject CallService::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_CLASSCallServiceENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSCallServiceENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSCallServiceENDCLASS_t,
        // property 'state'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'video'
        QtPrivate::TypeAndForceComplete<bool, std::true_type>,
        // property 'peerName'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'peerAvatar'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'peerId'
        QtPrivate::TypeAndForceComplete<int, std::true_type>,
        // property 'clock'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'micLevel'
        QtPrivate::TypeAndForceComplete<qreal, std::true_type>,
        // property 'muted'
        QtPrivate::TypeAndForceComplete<bool, std::true_type>,
        // property 'cameraOn'
        QtPrivate::TypeAndForceComplete<bool, std::true_type>,
        // property 'speakerOn'
        QtPrivate::TypeAndForceComplete<bool, std::true_type>,
        // property 'cameraCount'
        QtPrivate::TypeAndForceComplete<int, std::true_type>,
        // property 'detail'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'incoming'
        QtPrivate::TypeAndForceComplete<bool, std::true_type>,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<CallService, std::true_type>,
        // method 'stateChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'clockChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'micLevelChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'controlsChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'frameChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'start'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'accept'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'hangup'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'poll'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'toggleMute'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'toggleCamera'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'toggleSpeaker'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'switchCamera'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void CallService::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CallService *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->stateChanged(); break;
        case 1: _t->clockChanged(); break;
        case 2: _t->micLevelChanged(); break;
        case 3: _t->controlsChanged(); break;
        case 4: _t->frameChanged(); break;
        case 5: _t->start((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[3]))); break;
        case 6: _t->accept(); break;
        case 7: _t->hangup(); break;
        case 8: _t->poll(); break;
        case 9: _t->toggleMute(); break;
        case 10: _t->toggleCamera(); break;
        case 11: _t->toggleSpeaker(); break;
        case 12: _t->switchCamera(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (CallService::*)();
            if (_t _q_method = &CallService::stateChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (CallService::*)();
            if (_t _q_method = &CallService::clockChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (CallService::*)();
            if (_t _q_method = &CallService::micLevelChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (CallService::*)();
            if (_t _q_method = &CallService::controlsChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (CallService::*)();
            if (_t _q_method = &CallService::frameChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 4;
                return;
            }
        }
    }else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<CallService *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QString*>(_v) = _t->state(); break;
        case 1: *reinterpret_cast< bool*>(_v) = _t->video(); break;
        case 2: *reinterpret_cast< QString*>(_v) = _t->peerName(); break;
        case 3: *reinterpret_cast< QString*>(_v) = _t->peerAvatar(); break;
        case 4: *reinterpret_cast< int*>(_v) = _t->peerId(); break;
        case 5: *reinterpret_cast< QString*>(_v) = _t->clock(); break;
        case 6: *reinterpret_cast< qreal*>(_v) = _t->micLevel(); break;
        case 7: *reinterpret_cast< bool*>(_v) = _t->muted(); break;
        case 8: *reinterpret_cast< bool*>(_v) = _t->cameraOn(); break;
        case 9: *reinterpret_cast< bool*>(_v) = _t->speakerOn(); break;
        case 10: *reinterpret_cast< int*>(_v) = _t->cameraCount(); break;
        case 11: *reinterpret_cast< QString*>(_v) = _t->detail(); break;
        case 12: *reinterpret_cast< bool*>(_v) = _t->incoming(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    } else if (_c == QMetaObject::BindableProperty) {
    }
}

const QMetaObject *CallService::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CallService::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSCallServiceENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int CallService::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 13)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 13;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 13)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 13;
    }else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 13;
    }
    return _id;
}

// SIGNAL 0
void CallService::stateChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void CallService::clockChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void CallService::micLevelChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void CallService::controlsChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void CallService::frameChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}
namespace {

#ifdef QT_MOC_HAS_STRINGDATA
struct qt_meta_stringdata_CLASSCallVideoItemENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSCallVideoItemENDCLASS = QtMocHelpers::stringData(
    "CallVideoItem",
    "QML.Element",
    "auto",
    "callChanged",
    "",
    "radiusChanged",
    "call",
    "radius"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSCallVideoItemENDCLASS_t {
    uint offsetsAndSizes[16];
    char stringdata0[14];
    char stringdata1[12];
    char stringdata2[5];
    char stringdata3[12];
    char stringdata4[1];
    char stringdata5[14];
    char stringdata6[5];
    char stringdata7[7];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSCallVideoItemENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSCallVideoItemENDCLASS_t qt_meta_stringdata_CLASSCallVideoItemENDCLASS = {
    {
        QT_MOC_LITERAL(0, 13),  // "CallVideoItem"
        QT_MOC_LITERAL(14, 11),  // "QML.Element"
        QT_MOC_LITERAL(26, 4),  // "auto"
        QT_MOC_LITERAL(31, 11),  // "callChanged"
        QT_MOC_LITERAL(43, 0),  // ""
        QT_MOC_LITERAL(44, 13),  // "radiusChanged"
        QT_MOC_LITERAL(58, 4),  // "call"
        QT_MOC_LITERAL(63, 6)   // "radius"
    },
    "CallVideoItem",
    "QML.Element",
    "auto",
    "callChanged",
    "",
    "radiusChanged",
    "call",
    "radius"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSCallVideoItemENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       1,   14, // classinfo
       2,   16, // methods
       2,   30, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       2,       // signalCount

 // classinfo: key, value
       1,    2,

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       3,    0,   28,    4, 0x06,    3 /* Public */,
       5,    0,   29,    4, 0x06,    4 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,

 // properties: name, type, flags
       6, QMetaType::QObjectStar, 0x00015103, uint(0), 0,
       7, QMetaType::QReal, 0x00015103, uint(1), 0,

       0        // eod
};

Q_CONSTINIT const QMetaObject CallVideoItem::staticMetaObject = { {
    QMetaObject::SuperData::link<QQuickPaintedItem::staticMetaObject>(),
    qt_meta_stringdata_CLASSCallVideoItemENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSCallVideoItemENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_metaTypeArray<
        // property 'call'
        QObject*,
        // property 'radius'
        qreal,
        // Q_OBJECT / Q_GADGET
        CallVideoItem,
        // method 'callChanged'
        void,
        // method 'radiusChanged'
        void
    >,
    nullptr
} };

void CallVideoItem::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CallVideoItem *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->callChanged(); break;
        case 1: _t->radiusChanged(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (CallVideoItem::*)();
            if (_t _q_method = &CallVideoItem::callChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (CallVideoItem::*)();
            if (_t _q_method = &CallVideoItem::radiusChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
    }else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<CallVideoItem *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QObject**>(_v) = _t->call(); break;
        case 1: *reinterpret_cast< qreal*>(_v) = _t->radius(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
        auto *_t = static_cast<CallVideoItem *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setCall(*reinterpret_cast< QObject**>(_v)); break;
        case 1: _t->setRadius(*reinterpret_cast< qreal*>(_v)); break;
        default: break;
        }
    } else if (_c == QMetaObject::ResetProperty) {
    } else if (_c == QMetaObject::BindableProperty) {
    }
    (void)_a;
}

const QMetaObject *CallVideoItem::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CallVideoItem::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSCallVideoItemENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QQuickPaintedItem::qt_metacast(_clname);
}

int CallVideoItem::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QQuickPaintedItem::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 2)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 2)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 2;
    }else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    }
    return _id;
}

// SIGNAL 0
void CallVideoItem::callChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void CallVideoItem::radiusChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}
QT_WARNING_POP
