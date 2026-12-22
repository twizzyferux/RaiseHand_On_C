/****************************************************************************
** Meta object code from reading C++ file 'Application.hpp'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/app/Application.hpp"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'Application.hpp' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASSApplicationENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSApplicationENDCLASS = QtMocHelpers::stringData(
    "Application",
    "readyChanged",
    "",
    "presentationChanged",
    "onlineChanged",
    "previewIncomingSound",
    "playOutgoingSound",
    "applyPresentation",
    "listAppIcons",
    "appIconPath",
    "key",
    "setAppIcon",
    "localFileUrl",
    "path",
    "copyText",
    "text",
    "logEvent",
    "action",
    "logTail",
    "lines",
    "startSync",
    "session",
    "Session*",
    "auth",
    "AuthService*",
    "chat",
    "ChatService*",
    "call",
    "CallService*",
    "gallery",
    "GalleryService*",
    "prefs",
    "PrefsStore*",
    "chats",
    "ChatListModel*",
    "messages",
    "MessageListModel*",
    "groups",
    "GroupListModel*",
    "ready",
    "fontFamily",
    "activeFps",
    "online"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSApplicationENDCLASS_t {
    uint offsetsAndSizes[86];
    char stringdata0[12];
    char stringdata1[13];
    char stringdata2[1];
    char stringdata3[20];
    char stringdata4[14];
    char stringdata5[21];
    char stringdata6[18];
    char stringdata7[18];
    char stringdata8[13];
    char stringdata9[12];
    char stringdata10[4];
    char stringdata11[11];
    char stringdata12[13];
    char stringdata13[5];
    char stringdata14[9];
    char stringdata15[5];
    char stringdata16[9];
    char stringdata17[7];
    char stringdata18[8];
    char stringdata19[6];
    char stringdata20[10];
    char stringdata21[8];
    char stringdata22[9];
    char stringdata23[5];
    char stringdata24[13];
    char stringdata25[5];
    char stringdata26[13];
    char stringdata27[5];
    char stringdata28[13];
    char stringdata29[8];
    char stringdata30[16];
    char stringdata31[6];
    char stringdata32[12];
    char stringdata33[6];
    char stringdata34[15];
    char stringdata35[9];
    char stringdata36[18];
    char stringdata37[7];
    char stringdata38[16];
    char stringdata39[6];
    char stringdata40[11];
    char stringdata41[10];
    char stringdata42[7];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSApplicationENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSApplicationENDCLASS_t qt_meta_stringdata_CLASSApplicationENDCLASS = {
    {
        QT_MOC_LITERAL(0, 11),  // "Application"
        QT_MOC_LITERAL(12, 12),  // "readyChanged"
        QT_MOC_LITERAL(25, 0),  // ""
        QT_MOC_LITERAL(26, 19),  // "presentationChanged"
        QT_MOC_LITERAL(46, 13),  // "onlineChanged"
        QT_MOC_LITERAL(60, 20),  // "previewIncomingSound"
        QT_MOC_LITERAL(81, 17),  // "playOutgoingSound"
        QT_MOC_LITERAL(99, 17),  // "applyPresentation"
        QT_MOC_LITERAL(117, 12),  // "listAppIcons"
        QT_MOC_LITERAL(130, 11),  // "appIconPath"
        QT_MOC_LITERAL(142, 3),  // "key"
        QT_MOC_LITERAL(146, 10),  // "setAppIcon"
        QT_MOC_LITERAL(157, 12),  // "localFileUrl"
        QT_MOC_LITERAL(170, 4),  // "path"
        QT_MOC_LITERAL(175, 8),  // "copyText"
        QT_MOC_LITERAL(184, 4),  // "text"
        QT_MOC_LITERAL(189, 8),  // "logEvent"
        QT_MOC_LITERAL(198, 6),  // "action"
        QT_MOC_LITERAL(205, 7),  // "logTail"
        QT_MOC_LITERAL(213, 5),  // "lines"
        QT_MOC_LITERAL(219, 9),  // "startSync"
        QT_MOC_LITERAL(229, 7),  // "session"
        QT_MOC_LITERAL(237, 8),  // "Session*"
        QT_MOC_LITERAL(246, 4),  // "auth"
        QT_MOC_LITERAL(251, 12),  // "AuthService*"
        QT_MOC_LITERAL(264, 4),  // "chat"
        QT_MOC_LITERAL(269, 12),  // "ChatService*"
        QT_MOC_LITERAL(282, 4),  // "call"
        QT_MOC_LITERAL(287, 12),  // "CallService*"
        QT_MOC_LITERAL(300, 7),  // "gallery"
        QT_MOC_LITERAL(308, 15),  // "GalleryService*"
        QT_MOC_LITERAL(324, 5),  // "prefs"
        QT_MOC_LITERAL(330, 11),  // "PrefsStore*"
        QT_MOC_LITERAL(342, 5),  // "chats"
        QT_MOC_LITERAL(348, 14),  // "ChatListModel*"
        QT_MOC_LITERAL(363, 8),  // "messages"
        QT_MOC_LITERAL(372, 17),  // "MessageListModel*"
        QT_MOC_LITERAL(390, 6),  // "groups"
        QT_MOC_LITERAL(397, 15),  // "GroupListModel*"
        QT_MOC_LITERAL(413, 5),  // "ready"
        QT_MOC_LITERAL(419, 10),  // "fontFamily"
        QT_MOC_LITERAL(430, 9),  // "activeFps"
        QT_MOC_LITERAL(440, 6)   // "online"
    },
    "Application",
    "readyChanged",
    "",
    "presentationChanged",
    "onlineChanged",
    "previewIncomingSound",
    "playOutgoingSound",
    "applyPresentation",
    "listAppIcons",
    "appIconPath",
    "key",
    "setAppIcon",
    "localFileUrl",
    "path",
    "copyText",
    "text",
    "logEvent",
    "action",
    "logTail",
    "lines",
    "startSync",
    "session",
    "Session*",
    "auth",
    "AuthService*",
    "chat",
    "ChatService*",
    "call",
    "CallService*",
    "gallery",
    "GalleryService*",
    "prefs",
    "PrefsStore*",
    "chats",
    "ChatListModel*",
    "messages",
    "MessageListModel*",
    "groups",
    "GroupListModel*",
    "ready",
    "fontFamily",
    "activeFps",
    "online"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSApplicationENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
      15,   14, // methods
      13,  131, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,  104,    2, 0x06,   14 /* Public */,
       3,    0,  105,    2, 0x06,   15 /* Public */,
       4,    0,  106,    2, 0x06,   16 /* Public */,

 // methods: name, argc, parameters, tag, flags, initial metatype offsets
       5,    0,  107,    2, 0x02,   17 /* Public */,
       6,    0,  108,    2, 0x02,   18 /* Public */,
       7,    0,  109,    2, 0x02,   19 /* Public */,
       8,    0,  110,    2, 0x102,   20 /* Public | MethodIsConst  */,
       9,    1,  111,    2, 0x102,   21 /* Public | MethodIsConst  */,
      11,    1,  114,    2, 0x02,   23 /* Public */,
      12,    1,  117,    2, 0x102,   25 /* Public | MethodIsConst  */,
      14,    1,  120,    2, 0x02,   27 /* Public */,
      16,    1,  123,    2, 0x02,   29 /* Public */,
      18,    1,  126,    2, 0x102,   31 /* Public | MethodIsConst  */,
      18,    0,  129,    2, 0x122,   33 /* Public | MethodCloned | MethodIsConst  */,
      20,    0,  130,    2, 0x02,   34 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // methods: parameters
    QMetaType::QString,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::QVariantList,
    QMetaType::QString, QMetaType::QString,   10,
    QMetaType::Void, QMetaType::QString,   10,
    QMetaType::QString, QMetaType::QString,   13,
    QMetaType::Void, QMetaType::QString,   15,
    QMetaType::Void, QMetaType::QString,   17,
    QMetaType::QString, QMetaType::Int,   19,
    QMetaType::QString,
    QMetaType::Void,

 // properties: name, type, flags
      21, 0x80000000 | 22, 0x00015409, uint(-1), 0,
      23, 0x80000000 | 24, 0x00015409, uint(-1), 0,
      25, 0x80000000 | 26, 0x00015409, uint(-1), 0,
      27, 0x80000000 | 28, 0x00015409, uint(-1), 0,
      29, 0x80000000 | 30, 0x00015409, uint(-1), 0,
      31, 0x80000000 | 32, 0x00015409, uint(-1), 0,
      33, 0x80000000 | 34, 0x00015409, uint(-1), 0,
      35, 0x80000000 | 36, 0x00015409, uint(-1), 0,
      37, 0x80000000 | 38, 0x00015409, uint(-1), 0,
      39, QMetaType::Bool, 0x00015001, uint(0), 0,
      40, QMetaType::QString, 0x00015401, uint(-1), 0,
      41, QMetaType::Int, 0x00015001, uint(1), 0,
      42, QMetaType::Bool, 0x00015001, uint(2), 0,

       0        // eod
};

Q_CONSTINIT const QMetaObject Application::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_CLASSApplicationENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSApplicationENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSApplicationENDCLASS_t,
        // property 'session'
        QtPrivate::TypeAndForceComplete<Session*, std::true_type>,
        // property 'auth'
        QtPrivate::TypeAndForceComplete<AuthService*, std::true_type>,
        // property 'chat'
        QtPrivate::TypeAndForceComplete<ChatService*, std::true_type>,
        // property 'call'
        QtPrivate::TypeAndForceComplete<CallService*, std::true_type>,
        // property 'gallery'
        QtPrivate::TypeAndForceComplete<GalleryService*, std::true_type>,
        // property 'prefs'
        QtPrivate::TypeAndForceComplete<PrefsStore*, std::true_type>,
        // property 'chats'
        QtPrivate::TypeAndForceComplete<ChatListModel*, std::true_type>,
        // property 'messages'
        QtPrivate::TypeAndForceComplete<MessageListModel*, std::true_type>,
        // property 'groups'
        QtPrivate::TypeAndForceComplete<GroupListModel*, std::true_type>,
        // property 'ready'
        QtPrivate::TypeAndForceComplete<bool, std::true_type>,
        // property 'fontFamily'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'activeFps'
        QtPrivate::TypeAndForceComplete<int, std::true_type>,
        // property 'online'
        QtPrivate::TypeAndForceComplete<bool, std::true_type>,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<Application, std::true_type>,
        // method 'readyChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'presentationChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onlineChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'previewIncomingSound'
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        // method 'playOutgoingSound'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'applyPresentation'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'listAppIcons'
        QtPrivate::TypeAndForceComplete<QVariantList, std::false_type>,
        // method 'appIconPath'
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'setAppIcon'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'localFileUrl'
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'copyText'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'logEvent'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'logTail'
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'logTail'
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        // method 'startSync'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void Application::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<Application *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->readyChanged(); break;
        case 1: _t->presentationChanged(); break;
        case 2: _t->onlineChanged(); break;
        case 3: { QString _r = _t->previewIncomingSound();
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = std::move(_r); }  break;
        case 4: _t->playOutgoingSound(); break;
        case 5: _t->applyPresentation(); break;
        case 6: { QVariantList _r = _t->listAppIcons();
            if (_a[0]) *reinterpret_cast< QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 7: { QString _r = _t->appIconPath((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = std::move(_r); }  break;
        case 8: _t->setAppIcon((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 9: { QString _r = _t->localFileUrl((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = std::move(_r); }  break;
        case 10: _t->copyText((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 11: _t->logEvent((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 12: { QString _r = _t->logTail((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = std::move(_r); }  break;
        case 13: { QString _r = _t->logTail();
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = std::move(_r); }  break;
        case 14: _t->startSync(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (Application::*)();
            if (_t _q_method = &Application::readyChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (Application::*)();
            if (_t _q_method = &Application::presentationChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (Application::*)();
            if (_t _q_method = &Application::onlineChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
    } else if (_c == QMetaObject::RegisterPropertyMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 1:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< AuthService* >(); break;
        case 3:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< CallService* >(); break;
        case 6:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< ChatListModel* >(); break;
        case 2:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< ChatService* >(); break;
        case 4:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< GalleryService* >(); break;
        case 8:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< GroupListModel* >(); break;
        case 7:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< MessageListModel* >(); break;
        case 5:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< PrefsStore* >(); break;
        case 0:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< Session* >(); break;
        }
    } else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<Application *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< Session**>(_v) = _t->session(); break;
        case 1: *reinterpret_cast< AuthService**>(_v) = _t->auth(); break;
        case 2: *reinterpret_cast< ChatService**>(_v) = _t->chat(); break;
        case 3: *reinterpret_cast< CallService**>(_v) = _t->call(); break;
        case 4: *reinterpret_cast< GalleryService**>(_v) = _t->gallery(); break;
        case 5: *reinterpret_cast< PrefsStore**>(_v) = _t->prefs(); break;
        case 6: *reinterpret_cast< ChatListModel**>(_v) = _t->chats(); break;
        case 7: *reinterpret_cast< MessageListModel**>(_v) = _t->messages(); break;
        case 8: *reinterpret_cast< GroupListModel**>(_v) = _t->groups(); break;
        case 9: *reinterpret_cast< bool*>(_v) = _t->ready(); break;
        case 10: *reinterpret_cast< QString*>(_v) = _t->fontFamily(); break;
        case 11: *reinterpret_cast< int*>(_v) = _t->activeFps(); break;
        case 12: *reinterpret_cast< bool*>(_v) = _t->online(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    } else if (_c == QMetaObject::BindableProperty) {
    }
}

const QMetaObject *Application::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Application::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSApplicationENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int Application::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 15)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 15;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 15)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 15;
    }else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 13;
    }
    return _id;
}

// SIGNAL 0
void Application::readyChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void Application::presentationChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void Application::onlineChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}
QT_WARNING_POP
