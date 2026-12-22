/****************************************************************************
** Meta object code from reading C++ file 'Session.hpp'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/core/Session.hpp"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'Session.hpp' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASSSessionENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSSessionENDCLASS = QtMocHelpers::stringData(
    "Session",
    "changed",
    "",
    "clear",
    "save",
    "load",
    "clearSaved",
    "loggedIn",
    "userId",
    "publicId",
    "displayName",
    "nickname",
    "role",
    "className",
    "schoolName"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSSessionENDCLASS_t {
    uint offsetsAndSizes[30];
    char stringdata0[8];
    char stringdata1[8];
    char stringdata2[1];
    char stringdata3[6];
    char stringdata4[5];
    char stringdata5[5];
    char stringdata6[11];
    char stringdata7[9];
    char stringdata8[7];
    char stringdata9[9];
    char stringdata10[12];
    char stringdata11[9];
    char stringdata12[5];
    char stringdata13[10];
    char stringdata14[11];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSSessionENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSSessionENDCLASS_t qt_meta_stringdata_CLASSSessionENDCLASS = {
    {
        QT_MOC_LITERAL(0, 7),  // "Session"
        QT_MOC_LITERAL(8, 7),  // "changed"
        QT_MOC_LITERAL(16, 0),  // ""
        QT_MOC_LITERAL(17, 5),  // "clear"
        QT_MOC_LITERAL(23, 4),  // "save"
        QT_MOC_LITERAL(28, 4),  // "load"
        QT_MOC_LITERAL(33, 10),  // "clearSaved"
        QT_MOC_LITERAL(44, 8),  // "loggedIn"
        QT_MOC_LITERAL(53, 6),  // "userId"
        QT_MOC_LITERAL(60, 8),  // "publicId"
        QT_MOC_LITERAL(69, 11),  // "displayName"
        QT_MOC_LITERAL(81, 8),  // "nickname"
        QT_MOC_LITERAL(90, 4),  // "role"
        QT_MOC_LITERAL(95, 9),  // "className"
        QT_MOC_LITERAL(105, 10)   // "schoolName"
    },
    "Session",
    "changed",
    "",
    "clear",
    "save",
    "load",
    "clearSaved",
    "loggedIn",
    "userId",
    "publicId",
    "displayName",
    "nickname",
    "role",
    "className",
    "schoolName"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSSessionENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
       5,   14, // methods
       8,   49, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   44,    2, 0x06,    9 /* Public */,

 // methods: name, argc, parameters, tag, flags, initial metatype offsets
       3,    0,   45,    2, 0x02,   10 /* Public */,
       4,    0,   46,    2, 0x102,   11 /* Public | MethodIsConst  */,
       5,    0,   47,    2, 0x02,   12 /* Public */,
       6,    0,   48,    2, 0x102,   13 /* Public | MethodIsConst  */,

 // signals: parameters
    QMetaType::Void,

 // methods: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Bool,
    QMetaType::Void,

 // properties: name, type, flags
       7, QMetaType::Bool, 0x00015001, uint(0), 0,
       8, QMetaType::Int, 0x00015001, uint(0), 0,
       9, QMetaType::QString, 0x00015001, uint(0), 0,
      10, QMetaType::QString, 0x00015001, uint(0), 0,
      11, QMetaType::QString, 0x00015001, uint(0), 0,
      12, QMetaType::QString, 0x00015001, uint(0), 0,
      13, QMetaType::QString, 0x00015001, uint(0), 0,
      14, QMetaType::QString, 0x00015001, uint(0), 0,

       0        // eod
};

Q_CONSTINIT const QMetaObject Session::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_CLASSSessionENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSSessionENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSSessionENDCLASS_t,
        // property 'loggedIn'
        QtPrivate::TypeAndForceComplete<bool, std::true_type>,
        // property 'userId'
        QtPrivate::TypeAndForceComplete<int, std::true_type>,
        // property 'publicId'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'displayName'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'nickname'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'role'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'className'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'schoolName'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<Session, std::true_type>,
        // method 'changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'clear'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'save'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'load'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'clearSaved'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void Session::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<Session *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->changed(); break;
        case 1: _t->clear(); break;
        case 2: _t->save(); break;
        case 3: { bool _r = _t->load();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 4: _t->clearSaved(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (Session::*)();
            if (_t _q_method = &Session::changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
    }else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<Session *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< bool*>(_v) = _t->loggedIn(); break;
        case 1: *reinterpret_cast< int*>(_v) = _t->userId(); break;
        case 2: *reinterpret_cast< QString*>(_v) = _t->publicId(); break;
        case 3: *reinterpret_cast< QString*>(_v) = _t->displayName(); break;
        case 4: *reinterpret_cast< QString*>(_v) = _t->nickname(); break;
        case 5: *reinterpret_cast< QString*>(_v) = _t->role(); break;
        case 6: *reinterpret_cast< QString*>(_v) = _t->className(); break;
        case 7: *reinterpret_cast< QString*>(_v) = _t->schoolName(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    } else if (_c == QMetaObject::BindableProperty) {
    }
}

const QMetaObject *Session::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Session::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSSessionENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int Session::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 5)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 5;
    }else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    }
    return _id;
}

// SIGNAL 0
void Session::changed()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}
QT_WARNING_POP
