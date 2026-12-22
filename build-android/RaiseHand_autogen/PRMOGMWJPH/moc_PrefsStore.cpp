/****************************************************************************
** Meta object code from reading C++ file 'PrefsStore.hpp'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/core/PrefsStore.hpp"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'PrefsStore.hpp' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASSPrefsStoreENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSPrefsStoreENDCLASS = QtMocHelpers::stringData(
    "PrefsStore",
    "changed",
    "",
    "getBool",
    "key",
    "setBoolKey",
    "v",
    "toggleKey",
    "getString",
    "setString",
    "getNumber",
    "setNumber",
    "load",
    "save",
    "clearSearchHistory",
    "isBlocked",
    "ownerPublicId",
    "targetPublicId",
    "blockUser",
    "name",
    "unblockUser",
    "listBlocked",
    "isMuted",
    "peerId",
    "setMuted",
    "muted",
    "reportUser",
    "reason",
    "privacyFor",
    "publicId",
    "setPrivacyFor",
    "value",
    "visibleInSearch",
    "mediaCacheBytes",
    "clearMediaCache",
    "mediaAutodownloadAllowed",
    "inQuietHours",
    "soundGain",
    "outgoingSoundAllowed",
    "incomingSoundAllowed",
    "rememberLogin",
    "language",
    "accentColor",
    "bubbleColor",
    "whoCanWrite",
    "inactivityPeriod",
    "volumeLevel",
    "notifSound",
    "bubbleCorners",
    "fps",
    "appIconKey",
    "textScale",
    "chatDim"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSPrefsStoreENDCLASS_t {
    uint offsetsAndSizes[106];
    char stringdata0[11];
    char stringdata1[8];
    char stringdata2[1];
    char stringdata3[8];
    char stringdata4[4];
    char stringdata5[11];
    char stringdata6[2];
    char stringdata7[10];
    char stringdata8[10];
    char stringdata9[10];
    char stringdata10[10];
    char stringdata11[10];
    char stringdata12[5];
    char stringdata13[5];
    char stringdata14[19];
    char stringdata15[10];
    char stringdata16[14];
    char stringdata17[15];
    char stringdata18[10];
    char stringdata19[5];
    char stringdata20[12];
    char stringdata21[12];
    char stringdata22[8];
    char stringdata23[7];
    char stringdata24[9];
    char stringdata25[6];
    char stringdata26[11];
    char stringdata27[7];
    char stringdata28[11];
    char stringdata29[9];
    char stringdata30[14];
    char stringdata31[6];
    char stringdata32[16];
    char stringdata33[16];
    char stringdata34[16];
    char stringdata35[25];
    char stringdata36[13];
    char stringdata37[10];
    char stringdata38[21];
    char stringdata39[21];
    char stringdata40[14];
    char stringdata41[9];
    char stringdata42[12];
    char stringdata43[12];
    char stringdata44[12];
    char stringdata45[17];
    char stringdata46[12];
    char stringdata47[11];
    char stringdata48[14];
    char stringdata49[4];
    char stringdata50[11];
    char stringdata51[10];
    char stringdata52[8];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSPrefsStoreENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSPrefsStoreENDCLASS_t qt_meta_stringdata_CLASSPrefsStoreENDCLASS = {
    {
        QT_MOC_LITERAL(0, 10),  // "PrefsStore"
        QT_MOC_LITERAL(11, 7),  // "changed"
        QT_MOC_LITERAL(19, 0),  // ""
        QT_MOC_LITERAL(20, 7),  // "getBool"
        QT_MOC_LITERAL(28, 3),  // "key"
        QT_MOC_LITERAL(32, 10),  // "setBoolKey"
        QT_MOC_LITERAL(43, 1),  // "v"
        QT_MOC_LITERAL(45, 9),  // "toggleKey"
        QT_MOC_LITERAL(55, 9),  // "getString"
        QT_MOC_LITERAL(65, 9),  // "setString"
        QT_MOC_LITERAL(75, 9),  // "getNumber"
        QT_MOC_LITERAL(85, 9),  // "setNumber"
        QT_MOC_LITERAL(95, 4),  // "load"
        QT_MOC_LITERAL(100, 4),  // "save"
        QT_MOC_LITERAL(105, 18),  // "clearSearchHistory"
        QT_MOC_LITERAL(124, 9),  // "isBlocked"
        QT_MOC_LITERAL(134, 13),  // "ownerPublicId"
        QT_MOC_LITERAL(148, 14),  // "targetPublicId"
        QT_MOC_LITERAL(163, 9),  // "blockUser"
        QT_MOC_LITERAL(173, 4),  // "name"
        QT_MOC_LITERAL(178, 11),  // "unblockUser"
        QT_MOC_LITERAL(190, 11),  // "listBlocked"
        QT_MOC_LITERAL(202, 7),  // "isMuted"
        QT_MOC_LITERAL(210, 6),  // "peerId"
        QT_MOC_LITERAL(217, 8),  // "setMuted"
        QT_MOC_LITERAL(226, 5),  // "muted"
        QT_MOC_LITERAL(232, 10),  // "reportUser"
        QT_MOC_LITERAL(243, 6),  // "reason"
        QT_MOC_LITERAL(250, 10),  // "privacyFor"
        QT_MOC_LITERAL(261, 8),  // "publicId"
        QT_MOC_LITERAL(270, 13),  // "setPrivacyFor"
        QT_MOC_LITERAL(284, 5),  // "value"
        QT_MOC_LITERAL(290, 15),  // "visibleInSearch"
        QT_MOC_LITERAL(306, 15),  // "mediaCacheBytes"
        QT_MOC_LITERAL(322, 15),  // "clearMediaCache"
        QT_MOC_LITERAL(338, 24),  // "mediaAutodownloadAllowed"
        QT_MOC_LITERAL(363, 12),  // "inQuietHours"
        QT_MOC_LITERAL(376, 9),  // "soundGain"
        QT_MOC_LITERAL(386, 20),  // "outgoingSoundAllowed"
        QT_MOC_LITERAL(407, 20),  // "incomingSoundAllowed"
        QT_MOC_LITERAL(428, 13),  // "rememberLogin"
        QT_MOC_LITERAL(442, 8),  // "language"
        QT_MOC_LITERAL(451, 11),  // "accentColor"
        QT_MOC_LITERAL(463, 11),  // "bubbleColor"
        QT_MOC_LITERAL(475, 11),  // "whoCanWrite"
        QT_MOC_LITERAL(487, 16),  // "inactivityPeriod"
        QT_MOC_LITERAL(504, 11),  // "volumeLevel"
        QT_MOC_LITERAL(516, 10),  // "notifSound"
        QT_MOC_LITERAL(527, 13),  // "bubbleCorners"
        QT_MOC_LITERAL(541, 3),  // "fps"
        QT_MOC_LITERAL(545, 10),  // "appIconKey"
        QT_MOC_LITERAL(556, 9),  // "textScale"
        QT_MOC_LITERAL(566, 7)   // "chatDim"
    },
    "PrefsStore",
    "changed",
    "",
    "getBool",
    "key",
    "setBoolKey",
    "v",
    "toggleKey",
    "getString",
    "setString",
    "getNumber",
    "setNumber",
    "load",
    "save",
    "clearSearchHistory",
    "isBlocked",
    "ownerPublicId",
    "targetPublicId",
    "blockUser",
    "name",
    "unblockUser",
    "listBlocked",
    "isMuted",
    "peerId",
    "setMuted",
    "muted",
    "reportUser",
    "reason",
    "privacyFor",
    "publicId",
    "setPrivacyFor",
    "value",
    "visibleInSearch",
    "mediaCacheBytes",
    "clearMediaCache",
    "mediaAutodownloadAllowed",
    "inQuietHours",
    "soundGain",
    "outgoingSoundAllowed",
    "incomingSoundAllowed",
    "rememberLogin",
    "language",
    "accentColor",
    "bubbleColor",
    "whoCanWrite",
    "inactivityPeriod",
    "volumeLevel",
    "notifSound",
    "bubbleCorners",
    "fps",
    "appIconKey",
    "textScale",
    "chatDim"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSPrefsStoreENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
      29,   14, // methods
      13,  285, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,  188,    2, 0x06,   14 /* Public */,

 // methods: name, argc, parameters, tag, flags, initial metatype offsets
       3,    1,  189,    2, 0x102,   15 /* Public | MethodIsConst  */,
       5,    2,  192,    2, 0x02,   17 /* Public */,
       7,    1,  197,    2, 0x02,   20 /* Public */,
       8,    1,  200,    2, 0x102,   22 /* Public | MethodIsConst  */,
       9,    2,  203,    2, 0x02,   24 /* Public */,
      10,    1,  208,    2, 0x102,   27 /* Public | MethodIsConst  */,
      11,    2,  211,    2, 0x02,   29 /* Public */,
      12,    0,  216,    2, 0x02,   32 /* Public */,
      13,    0,  217,    2, 0x02,   33 /* Public */,
      14,    0,  218,    2, 0x02,   34 /* Public */,
      15,    2,  219,    2, 0x102,   35 /* Public | MethodIsConst  */,
      18,    3,  224,    2, 0x02,   38 /* Public */,
      18,    2,  231,    2, 0x22,   42 /* Public | MethodCloned */,
      20,    2,  236,    2, 0x02,   45 /* Public */,
      21,    1,  241,    2, 0x102,   48 /* Public | MethodIsConst  */,
      22,    2,  244,    2, 0x102,   50 /* Public | MethodIsConst  */,
      24,    3,  249,    2, 0x02,   53 /* Public */,
      26,    4,  256,    2, 0x02,   57 /* Public */,
      28,    1,  265,    2, 0x102,   62 /* Public | MethodIsConst  */,
      30,    3,  268,    2, 0x02,   64 /* Public */,
      32,    1,  275,    2, 0x102,   68 /* Public | MethodIsConst  */,
      33,    0,  278,    2, 0x102,   70 /* Public | MethodIsConst  */,
      34,    0,  279,    2, 0x02,   71 /* Public */,
      35,    0,  280,    2, 0x102,   72 /* Public | MethodIsConst  */,
      36,    0,  281,    2, 0x102,   73 /* Public | MethodIsConst  */,
      37,    0,  282,    2, 0x102,   74 /* Public | MethodIsConst  */,
      38,    0,  283,    2, 0x102,   75 /* Public | MethodIsConst  */,
      39,    0,  284,    2, 0x102,   76 /* Public | MethodIsConst  */,

 // signals: parameters
    QMetaType::Void,

 // methods: parameters
    QMetaType::Bool, QMetaType::QString,    4,
    QMetaType::Void, QMetaType::QString, QMetaType::Bool,    4,    6,
    QMetaType::Void, QMetaType::QString,    4,
    QMetaType::QString, QMetaType::QString,    4,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,    4,    6,
    QMetaType::Double, QMetaType::QString,    4,
    QMetaType::Void, QMetaType::QString, QMetaType::Double,    4,    6,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Bool, QMetaType::QString, QMetaType::QString,   16,   17,
    QMetaType::Bool, QMetaType::QString, QMetaType::QString, QMetaType::QString,   16,   17,   19,
    QMetaType::Bool, QMetaType::QString, QMetaType::QString,   16,   17,
    QMetaType::Bool, QMetaType::QString, QMetaType::QString,   16,   17,
    QMetaType::QVariantList, QMetaType::QString,   16,
    QMetaType::Bool, QMetaType::QString, QMetaType::Int,   16,   23,
    QMetaType::Void, QMetaType::QString, QMetaType::Int, QMetaType::Bool,   16,   23,   25,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString,   16,   17,   19,   27,
    QMetaType::QVariantMap, QMetaType::QString,   29,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::QVariant,   29,    4,   31,
    QMetaType::Bool, QMetaType::QString,   29,
    QMetaType::LongLong,
    QMetaType::Int,
    QMetaType::Bool,
    QMetaType::Bool,
    QMetaType::Float,
    QMetaType::Bool,
    QMetaType::Bool,

 // properties: name, type, flags
      40, QMetaType::Bool, 0x00015103, uint(0), 0,
      41, QMetaType::QString, 0x00015103, uint(0), 0,
      42, QMetaType::QString, 0x00015103, uint(0), 0,
      43, QMetaType::QString, 0x00015103, uint(0), 0,
      44, QMetaType::QString, 0x00015103, uint(0), 0,
      45, QMetaType::QString, 0x00015103, uint(0), 0,
      46, QMetaType::QString, 0x00015103, uint(0), 0,
      47, QMetaType::QString, 0x00015103, uint(0), 0,
      48, QMetaType::QString, 0x00015103, uint(0), 0,
      49, QMetaType::Int, 0x00015103, uint(0), 0,
      50, QMetaType::QString, 0x00015103, uint(0), 0,
      51, QMetaType::Double, 0x00015103, uint(0), 0,
      52, QMetaType::Int, 0x00015103, uint(0), 0,

       0        // eod
};

Q_CONSTINIT const QMetaObject PrefsStore::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_CLASSPrefsStoreENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSPrefsStoreENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSPrefsStoreENDCLASS_t,
        // property 'rememberLogin'
        QtPrivate::TypeAndForceComplete<bool, std::true_type>,
        // property 'language'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'accentColor'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'bubbleColor'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'whoCanWrite'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'inactivityPeriod'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'volumeLevel'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'notifSound'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'bubbleCorners'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'fps'
        QtPrivate::TypeAndForceComplete<int, std::true_type>,
        // property 'appIconKey'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'textScale'
        QtPrivate::TypeAndForceComplete<double, std::true_type>,
        // property 'chatDim'
        QtPrivate::TypeAndForceComplete<int, std::true_type>,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<PrefsStore, std::true_type>,
        // method 'changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'getBool'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'setBoolKey'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'toggleKey'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'getString'
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'setString'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'getNumber'
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'setNumber'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        // method 'load'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'save'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'clearSearchHistory'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'isBlocked'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'blockUser'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'blockUser'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'unblockUser'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'listBlocked'
        QtPrivate::TypeAndForceComplete<QVariantList, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'isMuted'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'setMuted'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'reportUser'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'privacyFor'
        QtPrivate::TypeAndForceComplete<QVariantMap, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'setPrivacyFor'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QVariant &, std::false_type>,
        // method 'visibleInSearch'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'mediaCacheBytes'
        QtPrivate::TypeAndForceComplete<qint64, std::false_type>,
        // method 'clearMediaCache'
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'mediaAutodownloadAllowed'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'inQuietHours'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'soundGain'
        QtPrivate::TypeAndForceComplete<float, std::false_type>,
        // method 'outgoingSoundAllowed'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'incomingSoundAllowed'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>
    >,
    nullptr
} };

void PrefsStore::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<PrefsStore *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->changed(); break;
        case 1: { bool _r = _t->getBool((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 2: _t->setBoolKey((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[2]))); break;
        case 3: _t->toggleKey((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 4: { QString _r = _t->getString((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = std::move(_r); }  break;
        case 5: _t->setString((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2]))); break;
        case 6: { double _r = _t->getNumber((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< double*>(_a[0]) = std::move(_r); }  break;
        case 7: _t->setNumber((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<double>>(_a[2]))); break;
        case 8: _t->load(); break;
        case 9: _t->save(); break;
        case 10: _t->clearSearchHistory(); break;
        case 11: { bool _r = _t->isBlocked((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 12: { bool _r = _t->blockUser((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[3])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 13: { bool _r = _t->blockUser((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 14: { bool _r = _t->unblockUser((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 15: { QVariantList _r = _t->listBlocked((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 16: { bool _r = _t->isMuted((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 17: _t->setMuted((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[3]))); break;
        case 18: _t->reportUser((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[3])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[4]))); break;
        case 19: { QVariantMap _r = _t->privacyFor((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 20: _t->setPrivacyFor((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<QVariant>>(_a[3]))); break;
        case 21: { bool _r = _t->visibleInSearch((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 22: { qint64 _r = _t->mediaCacheBytes();
            if (_a[0]) *reinterpret_cast< qint64*>(_a[0]) = std::move(_r); }  break;
        case 23: { int _r = _t->clearMediaCache();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 24: { bool _r = _t->mediaAutodownloadAllowed();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 25: { bool _r = _t->inQuietHours();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 26: { float _r = _t->soundGain();
            if (_a[0]) *reinterpret_cast< float*>(_a[0]) = std::move(_r); }  break;
        case 27: { bool _r = _t->outgoingSoundAllowed();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 28: { bool _r = _t->incomingSoundAllowed();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (PrefsStore::*)();
            if (_t _q_method = &PrefsStore::changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
    }else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<PrefsStore *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< bool*>(_v) = _t->rememberLogin(); break;
        case 1: *reinterpret_cast< QString*>(_v) = _t->language(); break;
        case 2: *reinterpret_cast< QString*>(_v) = _t->accentColor(); break;
        case 3: *reinterpret_cast< QString*>(_v) = _t->bubbleColor(); break;
        case 4: *reinterpret_cast< QString*>(_v) = _t->whoCanWrite(); break;
        case 5: *reinterpret_cast< QString*>(_v) = _t->inactivityPeriod(); break;
        case 6: *reinterpret_cast< QString*>(_v) = _t->volumeLevel(); break;
        case 7: *reinterpret_cast< QString*>(_v) = _t->notifSound(); break;
        case 8: *reinterpret_cast< QString*>(_v) = _t->bubbleCorners(); break;
        case 9: *reinterpret_cast< int*>(_v) = _t->fps(); break;
        case 10: *reinterpret_cast< QString*>(_v) = _t->appIconKey(); break;
        case 11: *reinterpret_cast< double*>(_v) = _t->textScale(); break;
        case 12: *reinterpret_cast< int*>(_v) = _t->chatDim(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
        auto *_t = static_cast<PrefsStore *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setRememberLogin(*reinterpret_cast< bool*>(_v)); break;
        case 1: _t->setLanguage(*reinterpret_cast< QString*>(_v)); break;
        case 2: _t->setAccentColor(*reinterpret_cast< QString*>(_v)); break;
        case 3: _t->setBubbleColor(*reinterpret_cast< QString*>(_v)); break;
        case 4: _t->setWhoCanWrite(*reinterpret_cast< QString*>(_v)); break;
        case 5: _t->setInactivityPeriod(*reinterpret_cast< QString*>(_v)); break;
        case 6: _t->setVolumeLevel(*reinterpret_cast< QString*>(_v)); break;
        case 7: _t->setNotifSound(*reinterpret_cast< QString*>(_v)); break;
        case 8: _t->setBubbleCorners(*reinterpret_cast< QString*>(_v)); break;
        case 9: _t->setFps(*reinterpret_cast< int*>(_v)); break;
        case 10: _t->setAppIconKey(*reinterpret_cast< QString*>(_v)); break;
        case 11: _t->setTextScale(*reinterpret_cast< double*>(_v)); break;
        case 12: _t->setChatDim(*reinterpret_cast< int*>(_v)); break;
        default: break;
        }
    } else if (_c == QMetaObject::ResetProperty) {
    } else if (_c == QMetaObject::BindableProperty) {
    }
}

const QMetaObject *PrefsStore::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *PrefsStore::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSPrefsStoreENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int PrefsStore::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 29)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 29;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 29)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 29;
    }else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 13;
    }
    return _id;
}

// SIGNAL 0
void PrefsStore::changed()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}
QT_WARNING_POP
