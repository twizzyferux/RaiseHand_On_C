/****************************************************************************
** Meta object code from reading C++ file 'AuthService.hpp'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/core/AuthService.hpp"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'AuthService.hpp' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASSAuthServiceENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSAuthServiceENDCLASS = QtMocHelpers::stringData(
    "AuthService",
    "lastErrorChanged",
    "",
    "infoMessageChanged",
    "avatarChanged",
    "draftChanged",
    "loginSucceeded",
    "loginFailed",
    "reason",
    "registered",
    "login",
    "password",
    "remember",
    "logout",
    "restoreSession",
    "changePassword",
    "currentPassword",
    "newPassword",
    "repeatPassword",
    "setNewPassword",
    "savePasswordDraft",
    "repeat",
    "applySchool",
    "city",
    "inviteCode",
    "applyWork",
    "school",
    "formatInvite",
    "raw",
    "citySuggestions",
    "query",
    "limit",
    "schoolSuggestions",
    "setProofPath",
    "path",
    "submitTeacherProof",
    "checkTeacherProofStatus",
    "sendRegistrationCode",
    "contact",
    "sendReport",
    "targetPublicId",
    "details",
    "sendSupport",
    "message",
    "pollPhoneCall",
    "completeRegistration",
    "code",
    "registerWithPassword",
    "searchUsers",
    "byNickname",
    "addContactByAddress",
    "address",
    "alias",
    "addContactByPublicId",
    "publicId",
    "deleteAccount",
    "setInactiveDeleteMonths",
    "months",
    "rememberSearchUser",
    "targetUserId",
    "searchHistory",
    "clearSearchHistory",
    "listAccounts",
    "updateStatusText",
    "status",
    "myProfile",
    "updateMyProfile",
    "firstName",
    "lastName",
    "nickname",
    "setMyAvatar",
    "sourceUrl",
    "clearMyAvatar",
    "syncSelfPrivacy",
    "accountCard",
    "acceptTerms",
    "lastError",
    "infoMessage",
    "myAvatarUrl",
    "draftRole",
    "draftFirstName",
    "draftLastName",
    "draftCity",
    "draftInvite",
    "draftClassName",
    "draftSchoolName",
    "draftContactValue",
    "proofFileName",
    "teacherApproved",
    "codeSent",
    "lastDevCode",
    "callPhone",
    "callPhoneAlt",
    "callConfirmed"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSAuthServiceENDCLASS_t {
    uint offsetsAndSizes[188];
    char stringdata0[12];
    char stringdata1[17];
    char stringdata2[1];
    char stringdata3[19];
    char stringdata4[14];
    char stringdata5[13];
    char stringdata6[15];
    char stringdata7[12];
    char stringdata8[7];
    char stringdata9[11];
    char stringdata10[6];
    char stringdata11[9];
    char stringdata12[9];
    char stringdata13[7];
    char stringdata14[15];
    char stringdata15[15];
    char stringdata16[16];
    char stringdata17[12];
    char stringdata18[15];
    char stringdata19[15];
    char stringdata20[18];
    char stringdata21[7];
    char stringdata22[12];
    char stringdata23[5];
    char stringdata24[11];
    char stringdata25[10];
    char stringdata26[7];
    char stringdata27[13];
    char stringdata28[4];
    char stringdata29[16];
    char stringdata30[6];
    char stringdata31[6];
    char stringdata32[18];
    char stringdata33[13];
    char stringdata34[5];
    char stringdata35[19];
    char stringdata36[24];
    char stringdata37[21];
    char stringdata38[8];
    char stringdata39[11];
    char stringdata40[15];
    char stringdata41[8];
    char stringdata42[12];
    char stringdata43[8];
    char stringdata44[14];
    char stringdata45[21];
    char stringdata46[5];
    char stringdata47[21];
    char stringdata48[12];
    char stringdata49[11];
    char stringdata50[20];
    char stringdata51[8];
    char stringdata52[6];
    char stringdata53[21];
    char stringdata54[9];
    char stringdata55[14];
    char stringdata56[24];
    char stringdata57[7];
    char stringdata58[19];
    char stringdata59[13];
    char stringdata60[14];
    char stringdata61[19];
    char stringdata62[13];
    char stringdata63[17];
    char stringdata64[7];
    char stringdata65[10];
    char stringdata66[16];
    char stringdata67[10];
    char stringdata68[9];
    char stringdata69[9];
    char stringdata70[12];
    char stringdata71[10];
    char stringdata72[14];
    char stringdata73[16];
    char stringdata74[12];
    char stringdata75[12];
    char stringdata76[10];
    char stringdata77[12];
    char stringdata78[12];
    char stringdata79[10];
    char stringdata80[15];
    char stringdata81[14];
    char stringdata82[10];
    char stringdata83[12];
    char stringdata84[15];
    char stringdata85[16];
    char stringdata86[18];
    char stringdata87[14];
    char stringdata88[16];
    char stringdata89[9];
    char stringdata90[12];
    char stringdata91[10];
    char stringdata92[13];
    char stringdata93[14];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSAuthServiceENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSAuthServiceENDCLASS_t qt_meta_stringdata_CLASSAuthServiceENDCLASS = {
    {
        QT_MOC_LITERAL(0, 11),  // "AuthService"
        QT_MOC_LITERAL(12, 16),  // "lastErrorChanged"
        QT_MOC_LITERAL(29, 0),  // ""
        QT_MOC_LITERAL(30, 18),  // "infoMessageChanged"
        QT_MOC_LITERAL(49, 13),  // "avatarChanged"
        QT_MOC_LITERAL(63, 12),  // "draftChanged"
        QT_MOC_LITERAL(76, 14),  // "loginSucceeded"
        QT_MOC_LITERAL(91, 11),  // "loginFailed"
        QT_MOC_LITERAL(103, 6),  // "reason"
        QT_MOC_LITERAL(110, 10),  // "registered"
        QT_MOC_LITERAL(121, 5),  // "login"
        QT_MOC_LITERAL(127, 8),  // "password"
        QT_MOC_LITERAL(136, 8),  // "remember"
        QT_MOC_LITERAL(145, 6),  // "logout"
        QT_MOC_LITERAL(152, 14),  // "restoreSession"
        QT_MOC_LITERAL(167, 14),  // "changePassword"
        QT_MOC_LITERAL(182, 15),  // "currentPassword"
        QT_MOC_LITERAL(198, 11),  // "newPassword"
        QT_MOC_LITERAL(210, 14),  // "repeatPassword"
        QT_MOC_LITERAL(225, 14),  // "setNewPassword"
        QT_MOC_LITERAL(240, 17),  // "savePasswordDraft"
        QT_MOC_LITERAL(258, 6),  // "repeat"
        QT_MOC_LITERAL(265, 11),  // "applySchool"
        QT_MOC_LITERAL(277, 4),  // "city"
        QT_MOC_LITERAL(282, 10),  // "inviteCode"
        QT_MOC_LITERAL(293, 9),  // "applyWork"
        QT_MOC_LITERAL(303, 6),  // "school"
        QT_MOC_LITERAL(310, 12),  // "formatInvite"
        QT_MOC_LITERAL(323, 3),  // "raw"
        QT_MOC_LITERAL(327, 15),  // "citySuggestions"
        QT_MOC_LITERAL(343, 5),  // "query"
        QT_MOC_LITERAL(349, 5),  // "limit"
        QT_MOC_LITERAL(355, 17),  // "schoolSuggestions"
        QT_MOC_LITERAL(373, 12),  // "setProofPath"
        QT_MOC_LITERAL(386, 4),  // "path"
        QT_MOC_LITERAL(391, 18),  // "submitTeacherProof"
        QT_MOC_LITERAL(410, 23),  // "checkTeacherProofStatus"
        QT_MOC_LITERAL(434, 20),  // "sendRegistrationCode"
        QT_MOC_LITERAL(455, 7),  // "contact"
        QT_MOC_LITERAL(463, 10),  // "sendReport"
        QT_MOC_LITERAL(474, 14),  // "targetPublicId"
        QT_MOC_LITERAL(489, 7),  // "details"
        QT_MOC_LITERAL(497, 11),  // "sendSupport"
        QT_MOC_LITERAL(509, 7),  // "message"
        QT_MOC_LITERAL(517, 13),  // "pollPhoneCall"
        QT_MOC_LITERAL(531, 20),  // "completeRegistration"
        QT_MOC_LITERAL(552, 4),  // "code"
        QT_MOC_LITERAL(557, 20),  // "registerWithPassword"
        QT_MOC_LITERAL(578, 11),  // "searchUsers"
        QT_MOC_LITERAL(590, 10),  // "byNickname"
        QT_MOC_LITERAL(601, 19),  // "addContactByAddress"
        QT_MOC_LITERAL(621, 7),  // "address"
        QT_MOC_LITERAL(629, 5),  // "alias"
        QT_MOC_LITERAL(635, 20),  // "addContactByPublicId"
        QT_MOC_LITERAL(656, 8),  // "publicId"
        QT_MOC_LITERAL(665, 13),  // "deleteAccount"
        QT_MOC_LITERAL(679, 23),  // "setInactiveDeleteMonths"
        QT_MOC_LITERAL(703, 6),  // "months"
        QT_MOC_LITERAL(710, 18),  // "rememberSearchUser"
        QT_MOC_LITERAL(729, 12),  // "targetUserId"
        QT_MOC_LITERAL(742, 13),  // "searchHistory"
        QT_MOC_LITERAL(756, 18),  // "clearSearchHistory"
        QT_MOC_LITERAL(775, 12),  // "listAccounts"
        QT_MOC_LITERAL(788, 16),  // "updateStatusText"
        QT_MOC_LITERAL(805, 6),  // "status"
        QT_MOC_LITERAL(812, 9),  // "myProfile"
        QT_MOC_LITERAL(822, 15),  // "updateMyProfile"
        QT_MOC_LITERAL(838, 9),  // "firstName"
        QT_MOC_LITERAL(848, 8),  // "lastName"
        QT_MOC_LITERAL(857, 8),  // "nickname"
        QT_MOC_LITERAL(866, 11),  // "setMyAvatar"
        QT_MOC_LITERAL(878, 9),  // "sourceUrl"
        QT_MOC_LITERAL(888, 13),  // "clearMyAvatar"
        QT_MOC_LITERAL(902, 15),  // "syncSelfPrivacy"
        QT_MOC_LITERAL(918, 11),  // "accountCard"
        QT_MOC_LITERAL(930, 11),  // "acceptTerms"
        QT_MOC_LITERAL(942, 9),  // "lastError"
        QT_MOC_LITERAL(952, 11),  // "infoMessage"
        QT_MOC_LITERAL(964, 11),  // "myAvatarUrl"
        QT_MOC_LITERAL(976, 9),  // "draftRole"
        QT_MOC_LITERAL(986, 14),  // "draftFirstName"
        QT_MOC_LITERAL(1001, 13),  // "draftLastName"
        QT_MOC_LITERAL(1015, 9),  // "draftCity"
        QT_MOC_LITERAL(1025, 11),  // "draftInvite"
        QT_MOC_LITERAL(1037, 14),  // "draftClassName"
        QT_MOC_LITERAL(1052, 15),  // "draftSchoolName"
        QT_MOC_LITERAL(1068, 17),  // "draftContactValue"
        QT_MOC_LITERAL(1086, 13),  // "proofFileName"
        QT_MOC_LITERAL(1100, 15),  // "teacherApproved"
        QT_MOC_LITERAL(1116, 8),  // "codeSent"
        QT_MOC_LITERAL(1125, 11),  // "lastDevCode"
        QT_MOC_LITERAL(1137, 9),  // "callPhone"
        QT_MOC_LITERAL(1147, 12),  // "callPhoneAlt"
        QT_MOC_LITERAL(1160, 13)   // "callConfirmed"
    },
    "AuthService",
    "lastErrorChanged",
    "",
    "infoMessageChanged",
    "avatarChanged",
    "draftChanged",
    "loginSucceeded",
    "loginFailed",
    "reason",
    "registered",
    "login",
    "password",
    "remember",
    "logout",
    "restoreSession",
    "changePassword",
    "currentPassword",
    "newPassword",
    "repeatPassword",
    "setNewPassword",
    "savePasswordDraft",
    "repeat",
    "applySchool",
    "city",
    "inviteCode",
    "applyWork",
    "school",
    "formatInvite",
    "raw",
    "citySuggestions",
    "query",
    "limit",
    "schoolSuggestions",
    "setProofPath",
    "path",
    "submitTeacherProof",
    "checkTeacherProofStatus",
    "sendRegistrationCode",
    "contact",
    "sendReport",
    "targetPublicId",
    "details",
    "sendSupport",
    "message",
    "pollPhoneCall",
    "completeRegistration",
    "code",
    "registerWithPassword",
    "searchUsers",
    "byNickname",
    "addContactByAddress",
    "address",
    "alias",
    "addContactByPublicId",
    "publicId",
    "deleteAccount",
    "setInactiveDeleteMonths",
    "months",
    "rememberSearchUser",
    "targetUserId",
    "searchHistory",
    "clearSearchHistory",
    "listAccounts",
    "updateStatusText",
    "status",
    "myProfile",
    "updateMyProfile",
    "firstName",
    "lastName",
    "nickname",
    "setMyAvatar",
    "sourceUrl",
    "clearMyAvatar",
    "syncSelfPrivacy",
    "accountCard",
    "acceptTerms",
    "lastError",
    "infoMessage",
    "myAvatarUrl",
    "draftRole",
    "draftFirstName",
    "draftLastName",
    "draftCity",
    "draftInvite",
    "draftClassName",
    "draftSchoolName",
    "draftContactValue",
    "proofFileName",
    "teacherApproved",
    "codeSent",
    "lastDevCode",
    "callPhone",
    "callPhoneAlt",
    "callConfirmed"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSAuthServiceENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
      51,   14, // methods
      18,  481, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       7,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,  320,    2, 0x06,   19 /* Public */,
       3,    0,  321,    2, 0x06,   20 /* Public */,
       4,    0,  322,    2, 0x06,   21 /* Public */,
       5,    0,  323,    2, 0x06,   22 /* Public */,
       6,    0,  324,    2, 0x06,   23 /* Public */,
       7,    1,  325,    2, 0x06,   24 /* Public */,
       9,    0,  328,    2, 0x06,   26 /* Public */,

 // methods: name, argc, parameters, tag, flags, initial metatype offsets
      10,    3,  329,    2, 0x02,   27 /* Public */,
      10,    2,  336,    2, 0x22,   31 /* Public | MethodCloned */,
      13,    0,  341,    2, 0x02,   34 /* Public */,
      14,    0,  342,    2, 0x02,   35 /* Public */,
      15,    3,  343,    2, 0x02,   36 /* Public */,
      19,    2,  350,    2, 0x02,   40 /* Public */,
      20,    2,  355,    2, 0x02,   43 /* Public */,
      22,    2,  360,    2, 0x02,   46 /* Public */,
      25,    2,  365,    2, 0x02,   49 /* Public */,
      27,    1,  370,    2, 0x102,   52 /* Public | MethodIsConst  */,
      29,    2,  373,    2, 0x102,   54 /* Public | MethodIsConst  */,
      29,    1,  378,    2, 0x122,   57 /* Public | MethodCloned | MethodIsConst  */,
      32,    3,  381,    2, 0x102,   59 /* Public | MethodIsConst  */,
      32,    2,  388,    2, 0x122,   63 /* Public | MethodCloned | MethodIsConst  */,
      33,    1,  393,    2, 0x02,   66 /* Public */,
      35,    0,  396,    2, 0x02,   68 /* Public */,
      36,    0,  397,    2, 0x02,   69 /* Public */,
      37,    1,  398,    2, 0x02,   70 /* Public */,
      39,    3,  401,    2, 0x02,   72 /* Public */,
      42,    1,  408,    2, 0x02,   76 /* Public */,
      44,    0,  411,    2, 0x02,   78 /* Public */,
      45,    1,  412,    2, 0x02,   79 /* Public */,
      47,    2,  415,    2, 0x02,   81 /* Public */,
      48,    3,  420,    2, 0x02,   84 /* Public */,
      48,    2,  427,    2, 0x22,   88 /* Public | MethodCloned */,
      48,    1,  432,    2, 0x22,   91 /* Public | MethodCloned */,
      50,    2,  435,    2, 0x02,   93 /* Public */,
      53,    1,  440,    2, 0x02,   96 /* Public */,
      55,    0,  443,    2, 0x02,   98 /* Public */,
      56,    1,  444,    2, 0x02,   99 /* Public */,
      58,    1,  447,    2, 0x02,  101 /* Public */,
      60,    1,  450,    2, 0x02,  103 /* Public */,
      60,    0,  453,    2, 0x22,  105 /* Public | MethodCloned */,
      61,    0,  454,    2, 0x02,  106 /* Public */,
      62,    1,  455,    2, 0x02,  107 /* Public */,
      62,    0,  458,    2, 0x22,  109 /* Public | MethodCloned */,
      63,    1,  459,    2, 0x02,  110 /* Public */,
      65,    0,  462,    2, 0x102,  112 /* Public | MethodIsConst  */,
      66,    5,  463,    2, 0x02,  113 /* Public */,
      70,    1,  474,    2, 0x02,  119 /* Public */,
      72,    0,  477,    2, 0x02,  121 /* Public */,
      73,    0,  478,    2, 0x02,  122 /* Public */,
      74,    0,  479,    2, 0x102,  123 /* Public | MethodIsConst  */,
      75,    0,  480,    2, 0x02,  124 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    8,
    QMetaType::Void,

 // methods: parameters
    QMetaType::Bool, QMetaType::QString, QMetaType::QString, QMetaType::Bool,   10,   11,   12,
    QMetaType::Bool, QMetaType::QString, QMetaType::QString,   10,   11,
    QMetaType::Void,
    QMetaType::Bool,
    QMetaType::Bool, QMetaType::QString, QMetaType::QString, QMetaType::QString,   16,   17,   18,
    QMetaType::Bool, QMetaType::QString, QMetaType::QString,   17,   18,
    QMetaType::Bool, QMetaType::QString, QMetaType::QString,   11,   21,
    QMetaType::Bool, QMetaType::QString, QMetaType::QString,   23,   24,
    QMetaType::Bool, QMetaType::QString, QMetaType::QString,   23,   26,
    QMetaType::QString, QMetaType::QString,   28,
    QMetaType::QStringList, QMetaType::QString, QMetaType::Int,   30,   31,
    QMetaType::QStringList, QMetaType::QString,   30,
    QMetaType::QStringList, QMetaType::QString, QMetaType::QString, QMetaType::Int,   23,   30,   31,
    QMetaType::QStringList, QMetaType::QString, QMetaType::QString,   23,   30,
    QMetaType::Void, QMetaType::QString,   34,
    QMetaType::Bool,
    QMetaType::Bool,
    QMetaType::Bool, QMetaType::QString,   38,
    QMetaType::Bool, QMetaType::QString, QMetaType::QString, QMetaType::QString,   40,    8,   41,
    QMetaType::Bool, QMetaType::QString,   43,
    QMetaType::Bool,
    QMetaType::Bool, QMetaType::QString,   46,
    QMetaType::Bool, QMetaType::QString, QMetaType::QString,   11,   21,
    QMetaType::QVariantList, QMetaType::QString, QMetaType::Int, QMetaType::Bool,   30,   31,   49,
    QMetaType::QVariantList, QMetaType::QString, QMetaType::Int,   30,   31,
    QMetaType::QVariantList, QMetaType::QString,   30,
    QMetaType::Int, QMetaType::QString, QMetaType::QString,   51,   52,
    QMetaType::Bool, QMetaType::QString,   54,
    QMetaType::Bool,
    QMetaType::Void, QMetaType::Int,   57,
    QMetaType::Void, QMetaType::Int,   59,
    QMetaType::QVariantList, QMetaType::Int,   31,
    QMetaType::QVariantList,
    QMetaType::Void,
    QMetaType::QVariantList, QMetaType::Int,   31,
    QMetaType::QVariantList,
    QMetaType::Bool, QMetaType::QString,   64,
    QMetaType::QVariantMap,
    QMetaType::Bool, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString,   67,   68,   69,   38,   64,
    QMetaType::Bool, QMetaType::QString,   71,
    QMetaType::Bool,
    QMetaType::Void,
    QMetaType::QVariantMap,
    QMetaType::Bool,

 // properties: name, type, flags
      76, QMetaType::QString, 0x00015001, uint(0), 0,
      77, QMetaType::QString, 0x00015001, uint(1), 0,
      78, QMetaType::QString, 0x00015001, uint(2), 0,
      79, QMetaType::QString, 0x00015103, uint(3), 0,
      80, QMetaType::QString, 0x00015103, uint(3), 0,
      81, QMetaType::QString, 0x00015103, uint(3), 0,
      82, QMetaType::QString, 0x00015103, uint(3), 0,
      83, QMetaType::QString, 0x00015103, uint(3), 0,
      84, QMetaType::QString, 0x00015001, uint(3), 0,
      85, QMetaType::QString, 0x00015103, uint(3), 0,
      86, QMetaType::QString, 0x00015001, uint(3), 0,
      87, QMetaType::QString, 0x00015001, uint(3), 0,
      88, QMetaType::Bool, 0x00015001, uint(3), 0,
      89, QMetaType::Bool, 0x00015001, uint(3), 0,
      90, QMetaType::QString, 0x00015001, uint(1), 0,
      91, QMetaType::QString, 0x00015001, uint(3), 0,
      92, QMetaType::QString, 0x00015001, uint(3), 0,
      93, QMetaType::Bool, 0x00015001, uint(3), 0,

       0        // eod
};

Q_CONSTINIT const QMetaObject AuthService::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_CLASSAuthServiceENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSAuthServiceENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSAuthServiceENDCLASS_t,
        // property 'lastError'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'infoMessage'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'myAvatarUrl'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'draftRole'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'draftFirstName'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'draftLastName'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'draftCity'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'draftInvite'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'draftClassName'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'draftSchoolName'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'draftContactValue'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'proofFileName'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'teacherApproved'
        QtPrivate::TypeAndForceComplete<bool, std::true_type>,
        // property 'codeSent'
        QtPrivate::TypeAndForceComplete<bool, std::true_type>,
        // property 'lastDevCode'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'callPhone'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'callPhoneAlt'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'callConfirmed'
        QtPrivate::TypeAndForceComplete<bool, std::true_type>,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<AuthService, std::true_type>,
        // method 'lastErrorChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'infoMessageChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'avatarChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'draftChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'loginSucceeded'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'loginFailed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'registered'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'login'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'login'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'logout'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'restoreSession'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'changePassword'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'setNewPassword'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'savePasswordDraft'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'applySchool'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'applyWork'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'formatInvite'
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'citySuggestions'
        QtPrivate::TypeAndForceComplete<QStringList, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'citySuggestions'
        QtPrivate::TypeAndForceComplete<QStringList, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'schoolSuggestions'
        QtPrivate::TypeAndForceComplete<QStringList, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'schoolSuggestions'
        QtPrivate::TypeAndForceComplete<QStringList, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'setProofPath'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'submitTeacherProof'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'checkTeacherProofStatus'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'sendRegistrationCode'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'sendReport'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'sendSupport'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'pollPhoneCall'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'completeRegistration'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'registerWithPassword'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'searchUsers'
        QtPrivate::TypeAndForceComplete<QVariantList, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'searchUsers'
        QtPrivate::TypeAndForceComplete<QVariantList, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'searchUsers'
        QtPrivate::TypeAndForceComplete<QVariantList, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'addContactByAddress'
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'addContactByPublicId'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'deleteAccount'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'setInactiveDeleteMonths'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'rememberSearchUser'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'searchHistory'
        QtPrivate::TypeAndForceComplete<QVariantList, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'searchHistory'
        QtPrivate::TypeAndForceComplete<QVariantList, std::false_type>,
        // method 'clearSearchHistory'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'listAccounts'
        QtPrivate::TypeAndForceComplete<QVariantList, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'listAccounts'
        QtPrivate::TypeAndForceComplete<QVariantList, std::false_type>,
        // method 'updateStatusText'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'myProfile'
        QtPrivate::TypeAndForceComplete<QVariantMap, std::false_type>,
        // method 'updateMyProfile'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'setMyAvatar'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'clearMyAvatar'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'syncSelfPrivacy'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'accountCard'
        QtPrivate::TypeAndForceComplete<QVariantMap, std::false_type>,
        // method 'acceptTerms'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>
    >,
    nullptr
} };

void AuthService::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<AuthService *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->lastErrorChanged(); break;
        case 1: _t->infoMessageChanged(); break;
        case 2: _t->avatarChanged(); break;
        case 3: _t->draftChanged(); break;
        case 4: _t->loginSucceeded(); break;
        case 5: _t->loginFailed((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 6: _t->registered(); break;
        case 7: { bool _r = _t->login((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[3])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 8: { bool _r = _t->login((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 9: _t->logout(); break;
        case 10: { bool _r = _t->restoreSession();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 11: { bool _r = _t->changePassword((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[3])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 12: { bool _r = _t->setNewPassword((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 13: { bool _r = _t->savePasswordDraft((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 14: { bool _r = _t->applySchool((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 15: { bool _r = _t->applyWork((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 16: { QString _r = _t->formatInvite((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = std::move(_r); }  break;
        case 17: { QStringList _r = _t->citySuggestions((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2])));
            if (_a[0]) *reinterpret_cast< QStringList*>(_a[0]) = std::move(_r); }  break;
        case 18: { QStringList _r = _t->citySuggestions((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< QStringList*>(_a[0]) = std::move(_r); }  break;
        case 19: { QStringList _r = _t->schoolSuggestions((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[3])));
            if (_a[0]) *reinterpret_cast< QStringList*>(_a[0]) = std::move(_r); }  break;
        case 20: { QStringList _r = _t->schoolSuggestions((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast< QStringList*>(_a[0]) = std::move(_r); }  break;
        case 21: _t->setProofPath((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 22: { bool _r = _t->submitTeacherProof();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 23: { bool _r = _t->checkTeacherProofStatus();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 24: { bool _r = _t->sendRegistrationCode((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 25: { bool _r = _t->sendReport((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[3])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 26: { bool _r = _t->sendSupport((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 27: { bool _r = _t->pollPhoneCall();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 28: { bool _r = _t->completeRegistration((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 29: { bool _r = _t->registerWithPassword((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 30: { QVariantList _r = _t->searchUsers((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[3])));
            if (_a[0]) *reinterpret_cast< QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 31: { QVariantList _r = _t->searchUsers((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2])));
            if (_a[0]) *reinterpret_cast< QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 32: { QVariantList _r = _t->searchUsers((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 33: { int _r = _t->addContactByAddress((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 34: { bool _r = _t->addContactByPublicId((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 35: { bool _r = _t->deleteAccount();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 36: _t->setInactiveDeleteMonths((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 37: _t->rememberSearchUser((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 38: { QVariantList _r = _t->searchHistory((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast< QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 39: { QVariantList _r = _t->searchHistory();
            if (_a[0]) *reinterpret_cast< QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 40: _t->clearSearchHistory(); break;
        case 41: { QVariantList _r = _t->listAccounts((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast< QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 42: { QVariantList _r = _t->listAccounts();
            if (_a[0]) *reinterpret_cast< QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 43: { bool _r = _t->updateStatusText((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 44: { QVariantMap _r = _t->myProfile();
            if (_a[0]) *reinterpret_cast< QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 45: { bool _r = _t->updateMyProfile((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[3])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[4])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[5])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 46: { bool _r = _t->setMyAvatar((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 47: { bool _r = _t->clearMyAvatar();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 48: _t->syncSelfPrivacy(); break;
        case 49: { QVariantMap _r = _t->accountCard();
            if (_a[0]) *reinterpret_cast< QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 50: { bool _r = _t->acceptTerms();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (AuthService::*)();
            if (_t _q_method = &AuthService::lastErrorChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (AuthService::*)();
            if (_t _q_method = &AuthService::infoMessageChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (AuthService::*)();
            if (_t _q_method = &AuthService::avatarChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (AuthService::*)();
            if (_t _q_method = &AuthService::draftChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (AuthService::*)();
            if (_t _q_method = &AuthService::loginSucceeded; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (AuthService::*)(const QString & );
            if (_t _q_method = &AuthService::loginFailed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (AuthService::*)();
            if (_t _q_method = &AuthService::registered; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 6;
                return;
            }
        }
    }else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<AuthService *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QString*>(_v) = _t->lastError(); break;
        case 1: *reinterpret_cast< QString*>(_v) = _t->infoMessage(); break;
        case 2: *reinterpret_cast< QString*>(_v) = _t->myAvatarUrl(); break;
        case 3: *reinterpret_cast< QString*>(_v) = _t->draftRole(); break;
        case 4: *reinterpret_cast< QString*>(_v) = _t->draftFirstName(); break;
        case 5: *reinterpret_cast< QString*>(_v) = _t->draftLastName(); break;
        case 6: *reinterpret_cast< QString*>(_v) = _t->draftCity(); break;
        case 7: *reinterpret_cast< QString*>(_v) = _t->draftInvite(); break;
        case 8: *reinterpret_cast< QString*>(_v) = _t->draftClassName(); break;
        case 9: *reinterpret_cast< QString*>(_v) = _t->draftSchoolName(); break;
        case 10: *reinterpret_cast< QString*>(_v) = _t->draftContactValue(); break;
        case 11: *reinterpret_cast< QString*>(_v) = _t->proofFileName(); break;
        case 12: *reinterpret_cast< bool*>(_v) = _t->teacherApproved(); break;
        case 13: *reinterpret_cast< bool*>(_v) = _t->codeSent(); break;
        case 14: *reinterpret_cast< QString*>(_v) = _t->lastDevCode(); break;
        case 15: *reinterpret_cast< QString*>(_v) = _t->callPhone(); break;
        case 16: *reinterpret_cast< QString*>(_v) = _t->callPhoneAlt(); break;
        case 17: *reinterpret_cast< bool*>(_v) = _t->callConfirmed(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
        auto *_t = static_cast<AuthService *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 3: _t->setDraftRole(*reinterpret_cast< QString*>(_v)); break;
        case 4: _t->setDraftFirstName(*reinterpret_cast< QString*>(_v)); break;
        case 5: _t->setDraftLastName(*reinterpret_cast< QString*>(_v)); break;
        case 6: _t->setDraftCity(*reinterpret_cast< QString*>(_v)); break;
        case 7: _t->setDraftInvite(*reinterpret_cast< QString*>(_v)); break;
        case 9: _t->setDraftSchoolName(*reinterpret_cast< QString*>(_v)); break;
        default: break;
        }
    } else if (_c == QMetaObject::ResetProperty) {
    } else if (_c == QMetaObject::BindableProperty) {
    }
}

const QMetaObject *AuthService::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AuthService::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSAuthServiceENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int AuthService::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 51)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 51;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 51)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 51;
    }else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 18;
    }
    return _id;
}

// SIGNAL 0
void AuthService::lastErrorChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void AuthService::infoMessageChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void AuthService::avatarChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void AuthService::draftChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void AuthService::loginSucceeded()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void AuthService::loginFailed(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SIGNAL 6
void AuthService::registered()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}
QT_WARNING_POP
