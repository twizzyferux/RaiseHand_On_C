/****************************************************************************
** Meta object code from reading C++ file 'ChatService.hpp'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/core/ChatService.hpp"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'ChatService.hpp' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASSChatServiceENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSChatServiceENDCLASS = QtMocHelpers::stringData(
    "ChatService",
    "activePeerChanged",
    "",
    "lastErrorChanged",
    "lastNoticeChanged",
    "recordingChanged",
    "voiceTick",
    "playbackChanged",
    "videoFrameChanged",
    "messageSent",
    "incomingMessage",
    "name",
    "body",
    "composeChanged",
    "questionsChanged",
    "likesChanged",
    "chatSearchRequested",
    "pendingChanged",
    "messageWaiting",
    "id",
    "group",
    "clearError",
    "refreshChats",
    "refreshGroups",
    "openChat",
    "peerId",
    "peerName",
    "openGroup",
    "groupId",
    "title",
    "openFavorites",
    "refreshMessages",
    "setThreadVisible",
    "visible",
    "sendMessage",
    "text",
    "sendAttachment",
    "localPath",
    "caption",
    "sendAlbum",
    "paths",
    "deleteMessage",
    "messageId",
    "editMessage",
    "setReplyTo",
    "preview",
    "setEditing",
    "clearCompose",
    "closeChat",
    "togglePin",
    "createGroup",
    "about",
    "avatarUrl",
    "memberIds",
    "sharedWithPeer",
    "kind",
    "setTyping",
    "on",
    "peerIsTyping",
    "startVoice",
    "stopVoice",
    "cancelVoice",
    "playFile",
    "path",
    "copyVideoFrame",
    "togglePlay",
    "seekPlay",
    "ratio",
    "voiceFileMs",
    "fileBytes",
    "recordCall",
    "video",
    "requestChatSearch",
    "peerProfile",
    "groupProfile",
    "listGroupMembers",
    "updateGroup",
    "setGroupAvatar",
    "listInviteCandidates",
    "inviteGroupMembers",
    "joinGroup",
    "code",
    "listQuestions",
    "addQuestion",
    "answerQuestion",
    "questionId",
    "toggleQuestionLike",
    "toggleMessageLike",
    "reactionChoices",
    "setMessageReaction",
    "emoji",
    "messageReaction",
    "myReaction",
    "messageLiked",
    "refreshQuestions",
    "activePeerId",
    "activePeerName",
    "activeIsFavorites",
    "activeIsGroup",
    "activeGroupId",
    "activeGroupMembers",
    "groupInviteCode",
    "questionsCount",
    "activePeerPublicId",
    "activePeerStatus",
    "pendingTick",
    "activePeerRole",
    "replyToId",
    "replyPreview",
    "editingMessageId",
    "lastError",
    "lastNotice",
    "recording",
    "voiceMs",
    "voiceLevel",
    "playing",
    "playMs",
    "playDurMs",
    "playingPath"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSChatServiceENDCLASS_t {
    uint offsetsAndSizes[238];
    char stringdata0[12];
    char stringdata1[18];
    char stringdata2[1];
    char stringdata3[17];
    char stringdata4[18];
    char stringdata5[17];
    char stringdata6[10];
    char stringdata7[16];
    char stringdata8[18];
    char stringdata9[12];
    char stringdata10[16];
    char stringdata11[5];
    char stringdata12[5];
    char stringdata13[15];
    char stringdata14[17];
    char stringdata15[13];
    char stringdata16[20];
    char stringdata17[15];
    char stringdata18[15];
    char stringdata19[3];
    char stringdata20[6];
    char stringdata21[11];
    char stringdata22[13];
    char stringdata23[14];
    char stringdata24[9];
    char stringdata25[7];
    char stringdata26[9];
    char stringdata27[10];
    char stringdata28[8];
    char stringdata29[6];
    char stringdata30[14];
    char stringdata31[16];
    char stringdata32[17];
    char stringdata33[8];
    char stringdata34[12];
    char stringdata35[5];
    char stringdata36[15];
    char stringdata37[10];
    char stringdata38[8];
    char stringdata39[10];
    char stringdata40[6];
    char stringdata41[14];
    char stringdata42[10];
    char stringdata43[12];
    char stringdata44[11];
    char stringdata45[8];
    char stringdata46[11];
    char stringdata47[13];
    char stringdata48[10];
    char stringdata49[10];
    char stringdata50[12];
    char stringdata51[6];
    char stringdata52[10];
    char stringdata53[10];
    char stringdata54[15];
    char stringdata55[5];
    char stringdata56[10];
    char stringdata57[3];
    char stringdata58[13];
    char stringdata59[11];
    char stringdata60[10];
    char stringdata61[12];
    char stringdata62[9];
    char stringdata63[5];
    char stringdata64[15];
    char stringdata65[11];
    char stringdata66[9];
    char stringdata67[6];
    char stringdata68[12];
    char stringdata69[10];
    char stringdata70[11];
    char stringdata71[6];
    char stringdata72[18];
    char stringdata73[12];
    char stringdata74[13];
    char stringdata75[17];
    char stringdata76[12];
    char stringdata77[15];
    char stringdata78[21];
    char stringdata79[19];
    char stringdata80[10];
    char stringdata81[5];
    char stringdata82[14];
    char stringdata83[12];
    char stringdata84[15];
    char stringdata85[11];
    char stringdata86[19];
    char stringdata87[18];
    char stringdata88[16];
    char stringdata89[19];
    char stringdata90[6];
    char stringdata91[16];
    char stringdata92[11];
    char stringdata93[13];
    char stringdata94[17];
    char stringdata95[13];
    char stringdata96[15];
    char stringdata97[18];
    char stringdata98[14];
    char stringdata99[14];
    char stringdata100[19];
    char stringdata101[16];
    char stringdata102[15];
    char stringdata103[19];
    char stringdata104[17];
    char stringdata105[12];
    char stringdata106[15];
    char stringdata107[10];
    char stringdata108[13];
    char stringdata109[17];
    char stringdata110[10];
    char stringdata111[11];
    char stringdata112[10];
    char stringdata113[8];
    char stringdata114[11];
    char stringdata115[8];
    char stringdata116[7];
    char stringdata117[10];
    char stringdata118[12];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSChatServiceENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSChatServiceENDCLASS_t qt_meta_stringdata_CLASSChatServiceENDCLASS = {
    {
        QT_MOC_LITERAL(0, 11),  // "ChatService"
        QT_MOC_LITERAL(12, 17),  // "activePeerChanged"
        QT_MOC_LITERAL(30, 0),  // ""
        QT_MOC_LITERAL(31, 16),  // "lastErrorChanged"
        QT_MOC_LITERAL(48, 17),  // "lastNoticeChanged"
        QT_MOC_LITERAL(66, 16),  // "recordingChanged"
        QT_MOC_LITERAL(83, 9),  // "voiceTick"
        QT_MOC_LITERAL(93, 15),  // "playbackChanged"
        QT_MOC_LITERAL(109, 17),  // "videoFrameChanged"
        QT_MOC_LITERAL(127, 11),  // "messageSent"
        QT_MOC_LITERAL(139, 15),  // "incomingMessage"
        QT_MOC_LITERAL(155, 4),  // "name"
        QT_MOC_LITERAL(160, 4),  // "body"
        QT_MOC_LITERAL(165, 14),  // "composeChanged"
        QT_MOC_LITERAL(180, 16),  // "questionsChanged"
        QT_MOC_LITERAL(197, 12),  // "likesChanged"
        QT_MOC_LITERAL(210, 19),  // "chatSearchRequested"
        QT_MOC_LITERAL(230, 14),  // "pendingChanged"
        QT_MOC_LITERAL(245, 14),  // "messageWaiting"
        QT_MOC_LITERAL(260, 2),  // "id"
        QT_MOC_LITERAL(263, 5),  // "group"
        QT_MOC_LITERAL(269, 10),  // "clearError"
        QT_MOC_LITERAL(280, 12),  // "refreshChats"
        QT_MOC_LITERAL(293, 13),  // "refreshGroups"
        QT_MOC_LITERAL(307, 8),  // "openChat"
        QT_MOC_LITERAL(316, 6),  // "peerId"
        QT_MOC_LITERAL(323, 8),  // "peerName"
        QT_MOC_LITERAL(332, 9),  // "openGroup"
        QT_MOC_LITERAL(342, 7),  // "groupId"
        QT_MOC_LITERAL(350, 5),  // "title"
        QT_MOC_LITERAL(356, 13),  // "openFavorites"
        QT_MOC_LITERAL(370, 15),  // "refreshMessages"
        QT_MOC_LITERAL(386, 16),  // "setThreadVisible"
        QT_MOC_LITERAL(403, 7),  // "visible"
        QT_MOC_LITERAL(411, 11),  // "sendMessage"
        QT_MOC_LITERAL(423, 4),  // "text"
        QT_MOC_LITERAL(428, 14),  // "sendAttachment"
        QT_MOC_LITERAL(443, 9),  // "localPath"
        QT_MOC_LITERAL(453, 7),  // "caption"
        QT_MOC_LITERAL(461, 9),  // "sendAlbum"
        QT_MOC_LITERAL(471, 5),  // "paths"
        QT_MOC_LITERAL(477, 13),  // "deleteMessage"
        QT_MOC_LITERAL(491, 9),  // "messageId"
        QT_MOC_LITERAL(501, 11),  // "editMessage"
        QT_MOC_LITERAL(513, 10),  // "setReplyTo"
        QT_MOC_LITERAL(524, 7),  // "preview"
        QT_MOC_LITERAL(532, 10),  // "setEditing"
        QT_MOC_LITERAL(543, 12),  // "clearCompose"
        QT_MOC_LITERAL(556, 9),  // "closeChat"
        QT_MOC_LITERAL(566, 9),  // "togglePin"
        QT_MOC_LITERAL(576, 11),  // "createGroup"
        QT_MOC_LITERAL(588, 5),  // "about"
        QT_MOC_LITERAL(594, 9),  // "avatarUrl"
        QT_MOC_LITERAL(604, 9),  // "memberIds"
        QT_MOC_LITERAL(614, 14),  // "sharedWithPeer"
        QT_MOC_LITERAL(629, 4),  // "kind"
        QT_MOC_LITERAL(634, 9),  // "setTyping"
        QT_MOC_LITERAL(644, 2),  // "on"
        QT_MOC_LITERAL(647, 12),  // "peerIsTyping"
        QT_MOC_LITERAL(660, 10),  // "startVoice"
        QT_MOC_LITERAL(671, 9),  // "stopVoice"
        QT_MOC_LITERAL(681, 11),  // "cancelVoice"
        QT_MOC_LITERAL(693, 8),  // "playFile"
        QT_MOC_LITERAL(702, 4),  // "path"
        QT_MOC_LITERAL(707, 14),  // "copyVideoFrame"
        QT_MOC_LITERAL(722, 10),  // "togglePlay"
        QT_MOC_LITERAL(733, 8),  // "seekPlay"
        QT_MOC_LITERAL(742, 5),  // "ratio"
        QT_MOC_LITERAL(748, 11),  // "voiceFileMs"
        QT_MOC_LITERAL(760, 9),  // "fileBytes"
        QT_MOC_LITERAL(770, 10),  // "recordCall"
        QT_MOC_LITERAL(781, 5),  // "video"
        QT_MOC_LITERAL(787, 17),  // "requestChatSearch"
        QT_MOC_LITERAL(805, 11),  // "peerProfile"
        QT_MOC_LITERAL(817, 12),  // "groupProfile"
        QT_MOC_LITERAL(830, 16),  // "listGroupMembers"
        QT_MOC_LITERAL(847, 11),  // "updateGroup"
        QT_MOC_LITERAL(859, 14),  // "setGroupAvatar"
        QT_MOC_LITERAL(874, 20),  // "listInviteCandidates"
        QT_MOC_LITERAL(895, 18),  // "inviteGroupMembers"
        QT_MOC_LITERAL(914, 9),  // "joinGroup"
        QT_MOC_LITERAL(924, 4),  // "code"
        QT_MOC_LITERAL(929, 13),  // "listQuestions"
        QT_MOC_LITERAL(943, 11),  // "addQuestion"
        QT_MOC_LITERAL(955, 14),  // "answerQuestion"
        QT_MOC_LITERAL(970, 10),  // "questionId"
        QT_MOC_LITERAL(981, 18),  // "toggleQuestionLike"
        QT_MOC_LITERAL(1000, 17),  // "toggleMessageLike"
        QT_MOC_LITERAL(1018, 15),  // "reactionChoices"
        QT_MOC_LITERAL(1034, 18),  // "setMessageReaction"
        QT_MOC_LITERAL(1053, 5),  // "emoji"
        QT_MOC_LITERAL(1059, 15),  // "messageReaction"
        QT_MOC_LITERAL(1075, 10),  // "myReaction"
        QT_MOC_LITERAL(1086, 12),  // "messageLiked"
        QT_MOC_LITERAL(1099, 16),  // "refreshQuestions"
        QT_MOC_LITERAL(1116, 12),  // "activePeerId"
        QT_MOC_LITERAL(1129, 14),  // "activePeerName"
        QT_MOC_LITERAL(1144, 17),  // "activeIsFavorites"
        QT_MOC_LITERAL(1162, 13),  // "activeIsGroup"
        QT_MOC_LITERAL(1176, 13),  // "activeGroupId"
        QT_MOC_LITERAL(1190, 18),  // "activeGroupMembers"
        QT_MOC_LITERAL(1209, 15),  // "groupInviteCode"
        QT_MOC_LITERAL(1225, 14),  // "questionsCount"
        QT_MOC_LITERAL(1240, 18),  // "activePeerPublicId"
        QT_MOC_LITERAL(1259, 16),  // "activePeerStatus"
        QT_MOC_LITERAL(1276, 11),  // "pendingTick"
        QT_MOC_LITERAL(1288, 14),  // "activePeerRole"
        QT_MOC_LITERAL(1303, 9),  // "replyToId"
        QT_MOC_LITERAL(1313, 12),  // "replyPreview"
        QT_MOC_LITERAL(1326, 16),  // "editingMessageId"
        QT_MOC_LITERAL(1343, 9),  // "lastError"
        QT_MOC_LITERAL(1353, 10),  // "lastNotice"
        QT_MOC_LITERAL(1364, 9),  // "recording"
        QT_MOC_LITERAL(1374, 7),  // "voiceMs"
        QT_MOC_LITERAL(1382, 10),  // "voiceLevel"
        QT_MOC_LITERAL(1393, 7),  // "playing"
        QT_MOC_LITERAL(1401, 6),  // "playMs"
        QT_MOC_LITERAL(1408, 9),  // "playDurMs"
        QT_MOC_LITERAL(1418, 11)   // "playingPath"
    },
    "ChatService",
    "activePeerChanged",
    "",
    "lastErrorChanged",
    "lastNoticeChanged",
    "recordingChanged",
    "voiceTick",
    "playbackChanged",
    "videoFrameChanged",
    "messageSent",
    "incomingMessage",
    "name",
    "body",
    "composeChanged",
    "questionsChanged",
    "likesChanged",
    "chatSearchRequested",
    "pendingChanged",
    "messageWaiting",
    "id",
    "group",
    "clearError",
    "refreshChats",
    "refreshGroups",
    "openChat",
    "peerId",
    "peerName",
    "openGroup",
    "groupId",
    "title",
    "openFavorites",
    "refreshMessages",
    "setThreadVisible",
    "visible",
    "sendMessage",
    "text",
    "sendAttachment",
    "localPath",
    "caption",
    "sendAlbum",
    "paths",
    "deleteMessage",
    "messageId",
    "editMessage",
    "setReplyTo",
    "preview",
    "setEditing",
    "clearCompose",
    "closeChat",
    "togglePin",
    "createGroup",
    "about",
    "avatarUrl",
    "memberIds",
    "sharedWithPeer",
    "kind",
    "setTyping",
    "on",
    "peerIsTyping",
    "startVoice",
    "stopVoice",
    "cancelVoice",
    "playFile",
    "path",
    "copyVideoFrame",
    "togglePlay",
    "seekPlay",
    "ratio",
    "voiceFileMs",
    "fileBytes",
    "recordCall",
    "video",
    "requestChatSearch",
    "peerProfile",
    "groupProfile",
    "listGroupMembers",
    "updateGroup",
    "setGroupAvatar",
    "listInviteCandidates",
    "inviteGroupMembers",
    "joinGroup",
    "code",
    "listQuestions",
    "addQuestion",
    "answerQuestion",
    "questionId",
    "toggleQuestionLike",
    "toggleMessageLike",
    "reactionChoices",
    "setMessageReaction",
    "emoji",
    "messageReaction",
    "myReaction",
    "messageLiked",
    "refreshQuestions",
    "activePeerId",
    "activePeerName",
    "activeIsFavorites",
    "activeIsGroup",
    "activeGroupId",
    "activeGroupMembers",
    "groupInviteCode",
    "questionsCount",
    "activePeerPublicId",
    "activePeerStatus",
    "pendingTick",
    "activePeerRole",
    "replyToId",
    "replyPreview",
    "editingMessageId",
    "lastError",
    "lastNotice",
    "recording",
    "voiceMs",
    "voiceLevel",
    "playing",
    "playMs",
    "playDurMs",
    "playingPath"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSChatServiceENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
      72,   14, // methods
      24,  640, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
      14,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,  446,    2, 0x06,   25 /* Public */,
       3,    0,  447,    2, 0x06,   26 /* Public */,
       4,    0,  448,    2, 0x06,   27 /* Public */,
       5,    0,  449,    2, 0x06,   28 /* Public */,
       6,    0,  450,    2, 0x06,   29 /* Public */,
       7,    0,  451,    2, 0x06,   30 /* Public */,
       8,    0,  452,    2, 0x06,   31 /* Public */,
       9,    0,  453,    2, 0x06,   32 /* Public */,
      10,    2,  454,    2, 0x06,   33 /* Public */,
      13,    0,  459,    2, 0x06,   36 /* Public */,
      14,    0,  460,    2, 0x06,   37 /* Public */,
      15,    0,  461,    2, 0x06,   38 /* Public */,
      16,    0,  462,    2, 0x06,   39 /* Public */,
      17,    0,  463,    2, 0x06,   40 /* Public */,

 // methods: name, argc, parameters, tag, flags, initial metatype offsets
      18,    2,  464,    2, 0x102,   41 /* Public | MethodIsConst  */,
      21,    0,  469,    2, 0x02,   44 /* Public */,
      22,    0,  470,    2, 0x02,   45 /* Public */,
      23,    0,  471,    2, 0x02,   46 /* Public */,
      24,    2,  472,    2, 0x02,   47 /* Public */,
      27,    2,  477,    2, 0x02,   50 /* Public */,
      30,    0,  482,    2, 0x02,   53 /* Public */,
      31,    0,  483,    2, 0x02,   54 /* Public */,
      32,    1,  484,    2, 0x02,   55 /* Public */,
      34,    1,  487,    2, 0x02,   57 /* Public */,
      36,    2,  490,    2, 0x02,   59 /* Public */,
      36,    1,  495,    2, 0x22,   62 /* Public | MethodCloned */,
      39,    2,  498,    2, 0x02,   64 /* Public */,
      39,    1,  503,    2, 0x22,   67 /* Public | MethodCloned */,
      41,    1,  506,    2, 0x02,   69 /* Public */,
      43,    2,  509,    2, 0x02,   71 /* Public */,
      44,    2,  514,    2, 0x02,   74 /* Public */,
      46,    2,  519,    2, 0x02,   77 /* Public */,
      47,    0,  524,    2, 0x02,   80 /* Public */,
      48,    0,  525,    2, 0x02,   81 /* Public */,
      49,    1,  526,    2, 0x02,   82 /* Public */,
      50,    4,  529,    2, 0x02,   84 /* Public */,
      50,    3,  538,    2, 0x22,   89 /* Public | MethodCloned */,
      50,    2,  545,    2, 0x22,   93 /* Public | MethodCloned */,
      50,    1,  550,    2, 0x22,   96 /* Public | MethodCloned */,
      54,    1,  553,    2, 0x102,   98 /* Public | MethodIsConst  */,
      56,    1,  556,    2, 0x02,  100 /* Public */,
      58,    0,  559,    2, 0x102,  102 /* Public | MethodIsConst  */,
      59,    0,  560,    2, 0x02,  103 /* Public */,
      60,    0,  561,    2, 0x02,  104 /* Public */,
      61,    0,  562,    2, 0x02,  105 /* Public */,
      62,    1,  563,    2, 0x02,  106 /* Public */,
      64,    0,  566,    2, 0x102,  108 /* Public | MethodIsConst  */,
      65,    1,  567,    2, 0x02,  109 /* Public */,
      66,    2,  570,    2, 0x02,  111 /* Public */,
      68,    1,  575,    2, 0x102,  114 /* Public | MethodIsConst  */,
      69,    1,  578,    2, 0x102,  116 /* Public | MethodIsConst  */,
      70,    3,  581,    2, 0x02,  118 /* Public */,
      72,    0,  588,    2, 0x02,  122 /* Public */,
      73,    1,  589,    2, 0x102,  123 /* Public | MethodIsConst  */,
      74,    0,  592,    2, 0x102,  125 /* Public | MethodIsConst  */,
      75,    0,  593,    2, 0x102,  126 /* Public | MethodIsConst  */,
      76,    2,  594,    2, 0x02,  127 /* Public */,
      77,    1,  599,    2, 0x02,  130 /* Public */,
      78,    0,  602,    2, 0x102,  132 /* Public | MethodIsConst  */,
      79,    1,  603,    2, 0x02,  133 /* Public */,
      80,    1,  606,    2, 0x02,  135 /* Public */,
      82,    0,  609,    2, 0x102,  137 /* Public | MethodIsConst  */,
      83,    1,  610,    2, 0x02,  138 /* Public */,
      84,    2,  613,    2, 0x02,  140 /* Public */,
      86,    1,  618,    2, 0x02,  143 /* Public */,
      87,    1,  621,    2, 0x02,  145 /* Public */,
      88,    0,  624,    2, 0x102,  147 /* Public | MethodIsConst  */,
      89,    2,  625,    2, 0x02,  148 /* Public */,
      91,    1,  630,    2, 0x102,  151 /* Public | MethodIsConst  */,
      92,    1,  633,    2, 0x102,  153 /* Public | MethodIsConst  */,
      93,    1,  636,    2, 0x102,  155 /* Public | MethodIsConst  */,
      94,    0,  639,    2, 0x02,  157 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,   11,   12,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // methods: parameters
    QMetaType::Bool, QMetaType::Int, QMetaType::Bool,   19,   20,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int, QMetaType::QString,   25,   26,
    QMetaType::Void, QMetaType::Int, QMetaType::QString,   28,   29,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Bool,   33,
    QMetaType::Bool, QMetaType::QString,   35,
    QMetaType::Bool, QMetaType::QString, QMetaType::QString,   37,   38,
    QMetaType::Bool, QMetaType::QString,   37,
    QMetaType::Bool, QMetaType::QVariantList, QMetaType::QString,   40,   38,
    QMetaType::Bool, QMetaType::QVariantList,   40,
    QMetaType::Bool, QMetaType::Int,   42,
    QMetaType::Bool, QMetaType::Int, QMetaType::QString,   42,   35,
    QMetaType::Void, QMetaType::Int, QMetaType::QString,   42,   45,
    QMetaType::Void, QMetaType::Int, QMetaType::QString,   42,   35,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   25,
    QMetaType::Int, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QVariantList,   29,   51,   52,   53,
    QMetaType::Int, QMetaType::QString, QMetaType::QString, QMetaType::QString,   29,   51,   52,
    QMetaType::Int, QMetaType::QString, QMetaType::QString,   29,   51,
    QMetaType::Int, QMetaType::QString,   29,
    QMetaType::QVariantList, QMetaType::QString,   55,
    QMetaType::Void, QMetaType::Bool,   57,
    QMetaType::Bool,
    QMetaType::Bool,
    QMetaType::Bool,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,   63,
    QMetaType::QImage,
    QMetaType::Void, QMetaType::QString,   63,
    QMetaType::Void, QMetaType::QString, QMetaType::QReal,   63,   67,
    QMetaType::Int, QMetaType::QString,   63,
    QMetaType::QString, QMetaType::QString,   63,
    QMetaType::Void, QMetaType::Int, QMetaType::QString, QMetaType::Bool,   25,   12,   71,
    QMetaType::Void,
    QMetaType::QVariantMap, QMetaType::Int,   25,
    QMetaType::QVariantMap,
    QMetaType::QVariantList,
    QMetaType::Bool, QMetaType::QString, QMetaType::QString,   29,   51,
    QMetaType::Bool, QMetaType::QString,   52,
    QMetaType::QVariantList,
    QMetaType::Int, QMetaType::QVariantList,   53,
    QMetaType::Bool, QMetaType::QString,   81,
    QMetaType::QVariantList,
    QMetaType::Bool, QMetaType::QString,   35,
    QMetaType::Bool, QMetaType::Int, QMetaType::QString,   85,   35,
    QMetaType::Void, QMetaType::Int,   85,
    QMetaType::Void, QMetaType::Int,   42,
    QMetaType::QStringList,
    QMetaType::Void, QMetaType::Int, QMetaType::QString,   42,   90,
    QMetaType::QString, QMetaType::Int,   42,
    QMetaType::QString, QMetaType::Int,   42,
    QMetaType::Bool, QMetaType::Int,   42,
    QMetaType::Void,

 // properties: name, type, flags
      95, QMetaType::Int, 0x00015001, uint(0), 0,
      96, QMetaType::QString, 0x00015001, uint(0), 0,
      97, QMetaType::Bool, 0x00015001, uint(0), 0,
      98, QMetaType::Bool, 0x00015001, uint(0), 0,
      99, QMetaType::Int, 0x00015001, uint(0), 0,
     100, QMetaType::Int, 0x00015001, uint(0), 0,
     101, QMetaType::QString, 0x00015001, uint(0), 0,
     102, QMetaType::Int, 0x00015001, uint(10), 0,
     103, QMetaType::QString, 0x00015001, uint(0), 0,
     104, QMetaType::QString, 0x00015001, uint(0), 0,
     105, QMetaType::Int, 0x00015001, uint(13), 0,
     106, QMetaType::QString, 0x00015001, uint(0), 0,
     107, QMetaType::Int, 0x00015001, uint(9), 0,
     108, QMetaType::QString, 0x00015001, uint(9), 0,
     109, QMetaType::Int, 0x00015001, uint(9), 0,
     110, QMetaType::QString, 0x00015001, uint(1), 0,
     111, QMetaType::QString, 0x00015001, uint(2), 0,
     112, QMetaType::Bool, 0x00015001, uint(3), 0,
     113, QMetaType::Int, 0x00015001, uint(4), 0,
     114, QMetaType::QReal, 0x00015001, uint(4), 0,
     115, QMetaType::Bool, 0x00015001, uint(5), 0,
     116, QMetaType::Int, 0x00015001, uint(5), 0,
     117, QMetaType::Int, 0x00015001, uint(5), 0,
     118, QMetaType::QString, 0x00015001, uint(5), 0,

       0        // eod
};

Q_CONSTINIT const QMetaObject ChatService::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_CLASSChatServiceENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSChatServiceENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSChatServiceENDCLASS_t,
        // property 'activePeerId'
        QtPrivate::TypeAndForceComplete<int, std::true_type>,
        // property 'activePeerName'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'activeIsFavorites'
        QtPrivate::TypeAndForceComplete<bool, std::true_type>,
        // property 'activeIsGroup'
        QtPrivate::TypeAndForceComplete<bool, std::true_type>,
        // property 'activeGroupId'
        QtPrivate::TypeAndForceComplete<int, std::true_type>,
        // property 'activeGroupMembers'
        QtPrivate::TypeAndForceComplete<int, std::true_type>,
        // property 'groupInviteCode'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'questionsCount'
        QtPrivate::TypeAndForceComplete<int, std::true_type>,
        // property 'activePeerPublicId'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'activePeerStatus'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'pendingTick'
        QtPrivate::TypeAndForceComplete<int, std::true_type>,
        // property 'activePeerRole'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'replyToId'
        QtPrivate::TypeAndForceComplete<int, std::true_type>,
        // property 'replyPreview'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'editingMessageId'
        QtPrivate::TypeAndForceComplete<int, std::true_type>,
        // property 'lastError'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'lastNotice'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // property 'recording'
        QtPrivate::TypeAndForceComplete<bool, std::true_type>,
        // property 'voiceMs'
        QtPrivate::TypeAndForceComplete<int, std::true_type>,
        // property 'voiceLevel'
        QtPrivate::TypeAndForceComplete<qreal, std::true_type>,
        // property 'playing'
        QtPrivate::TypeAndForceComplete<bool, std::true_type>,
        // property 'playMs'
        QtPrivate::TypeAndForceComplete<int, std::true_type>,
        // property 'playDurMs'
        QtPrivate::TypeAndForceComplete<int, std::true_type>,
        // property 'playingPath'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<ChatService, std::true_type>,
        // method 'activePeerChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'lastErrorChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'lastNoticeChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'recordingChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'voiceTick'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'playbackChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'videoFrameChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'messageSent'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'incomingMessage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'composeChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'questionsChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'likesChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'chatSearchRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'pendingChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'messageWaiting'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'clearError'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'refreshChats'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'refreshGroups'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'openChat'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'openGroup'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'openFavorites'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'refreshMessages'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'setThreadVisible'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'sendMessage'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'sendAttachment'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'sendAttachment'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'sendAlbum'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QVariantList &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'sendAlbum'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QVariantList &, std::false_type>,
        // method 'deleteMessage'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'editMessage'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'setReplyTo'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'setEditing'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'clearCompose'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'closeChat'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'togglePin'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'createGroup'
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QVariantList &, std::false_type>,
        // method 'createGroup'
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'createGroup'
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'createGroup'
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'sharedWithPeer'
        QtPrivate::TypeAndForceComplete<QVariantList, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'setTyping'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'peerIsTyping'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'startVoice'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'stopVoice'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'cancelVoice'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'playFile'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'copyVideoFrame'
        QtPrivate::TypeAndForceComplete<QImage, std::false_type>,
        // method 'togglePlay'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'seekPlay'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<qreal, std::false_type>,
        // method 'voiceFileMs'
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'fileBytes'
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'recordCall'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'requestChatSearch'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'peerProfile'
        QtPrivate::TypeAndForceComplete<QVariantMap, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'groupProfile'
        QtPrivate::TypeAndForceComplete<QVariantMap, std::false_type>,
        // method 'listGroupMembers'
        QtPrivate::TypeAndForceComplete<QVariantList, std::false_type>,
        // method 'updateGroup'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'setGroupAvatar'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'listInviteCandidates'
        QtPrivate::TypeAndForceComplete<QVariantList, std::false_type>,
        // method 'inviteGroupMembers'
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QVariantList &, std::false_type>,
        // method 'joinGroup'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'listQuestions'
        QtPrivate::TypeAndForceComplete<QVariantList, std::false_type>,
        // method 'addQuestion'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'answerQuestion'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'toggleQuestionLike'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'toggleMessageLike'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'reactionChoices'
        QtPrivate::TypeAndForceComplete<QStringList, std::false_type>,
        // method 'setMessageReaction'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'messageReaction'
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'myReaction'
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'messageLiked'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'refreshQuestions'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void ChatService::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ChatService *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->activePeerChanged(); break;
        case 1: _t->lastErrorChanged(); break;
        case 2: _t->lastNoticeChanged(); break;
        case 3: _t->recordingChanged(); break;
        case 4: _t->voiceTick(); break;
        case 5: _t->playbackChanged(); break;
        case 6: _t->videoFrameChanged(); break;
        case 7: _t->messageSent(); break;
        case 8: _t->incomingMessage((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2]))); break;
        case 9: _t->composeChanged(); break;
        case 10: _t->questionsChanged(); break;
        case 11: _t->likesChanged(); break;
        case 12: _t->chatSearchRequested(); break;
        case 13: _t->pendingChanged(); break;
        case 14: { bool _r = _t->messageWaiting((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[2])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 15: _t->clearError(); break;
        case 16: _t->refreshChats(); break;
        case 17: _t->refreshGroups(); break;
        case 18: _t->openChat((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2]))); break;
        case 19: _t->openGroup((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2]))); break;
        case 20: _t->openFavorites(); break;
        case 21: _t->refreshMessages(); break;
        case 22: _t->setThreadVisible((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 23: { bool _r = _t->sendMessage((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 24: { bool _r = _t->sendAttachment((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 25: { bool _r = _t->sendAttachment((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 26: { bool _r = _t->sendAlbum((*reinterpret_cast< std::add_pointer_t<QVariantList>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 27: { bool _r = _t->sendAlbum((*reinterpret_cast< std::add_pointer_t<QVariantList>>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 28: { bool _r = _t->deleteMessage((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 29: { bool _r = _t->editMessage((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 30: _t->setReplyTo((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2]))); break;
        case 31: _t->setEditing((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2]))); break;
        case 32: _t->clearCompose(); break;
        case 33: _t->closeChat(); break;
        case 34: _t->togglePin((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 35: { int _r = _t->createGroup((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[3])),(*reinterpret_cast< std::add_pointer_t<QVariantList>>(_a[4])));
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 36: { int _r = _t->createGroup((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[3])));
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 37: { int _r = _t->createGroup((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 38: { int _r = _t->createGroup((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 39: { QVariantList _r = _t->sharedWithPeer((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 40: _t->setTyping((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 41: { bool _r = _t->peerIsTyping();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 42: { bool _r = _t->startVoice();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 43: { bool _r = _t->stopVoice();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 44: _t->cancelVoice(); break;
        case 45: _t->playFile((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 46: { QImage _r = _t->copyVideoFrame();
            if (_a[0]) *reinterpret_cast< QImage*>(_a[0]) = std::move(_r); }  break;
        case 47: _t->togglePlay((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 48: _t->seekPlay((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<qreal>>(_a[2]))); break;
        case 49: { int _r = _t->voiceFileMs((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 50: { QString _r = _t->fileBytes((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = std::move(_r); }  break;
        case 51: _t->recordCall((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[3]))); break;
        case 52: _t->requestChatSearch(); break;
        case 53: { QVariantMap _r = _t->peerProfile((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast< QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 54: { QVariantMap _r = _t->groupProfile();
            if (_a[0]) *reinterpret_cast< QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 55: { QVariantList _r = _t->listGroupMembers();
            if (_a[0]) *reinterpret_cast< QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 56: { bool _r = _t->updateGroup((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 57: { bool _r = _t->setGroupAvatar((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 58: { QVariantList _r = _t->listInviteCandidates();
            if (_a[0]) *reinterpret_cast< QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 59: { int _r = _t->inviteGroupMembers((*reinterpret_cast< std::add_pointer_t<QVariantList>>(_a[1])));
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 60: { bool _r = _t->joinGroup((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 61: { QVariantList _r = _t->listQuestions();
            if (_a[0]) *reinterpret_cast< QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 62: { bool _r = _t->addQuestion((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 63: { bool _r = _t->answerQuestion((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 64: _t->toggleQuestionLike((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 65: _t->toggleMessageLike((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 66: { QStringList _r = _t->reactionChoices();
            if (_a[0]) *reinterpret_cast< QStringList*>(_a[0]) = std::move(_r); }  break;
        case 67: _t->setMessageReaction((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2]))); break;
        case 68: { QString _r = _t->messageReaction((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = std::move(_r); }  break;
        case 69: { QString _r = _t->myReaction((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = std::move(_r); }  break;
        case 70: { bool _r = _t->messageLiked((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 71: _t->refreshQuestions(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (ChatService::*)();
            if (_t _q_method = &ChatService::activePeerChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (ChatService::*)();
            if (_t _q_method = &ChatService::lastErrorChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (ChatService::*)();
            if (_t _q_method = &ChatService::lastNoticeChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (ChatService::*)();
            if (_t _q_method = &ChatService::recordingChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (ChatService::*)();
            if (_t _q_method = &ChatService::voiceTick; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (ChatService::*)();
            if (_t _q_method = &ChatService::playbackChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (ChatService::*)();
            if (_t _q_method = &ChatService::videoFrameChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (ChatService::*)();
            if (_t _q_method = &ChatService::messageSent; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 7;
                return;
            }
        }
        {
            using _t = void (ChatService::*)(const QString & , const QString & );
            if (_t _q_method = &ChatService::incomingMessage; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 8;
                return;
            }
        }
        {
            using _t = void (ChatService::*)();
            if (_t _q_method = &ChatService::composeChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 9;
                return;
            }
        }
        {
            using _t = void (ChatService::*)();
            if (_t _q_method = &ChatService::questionsChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 10;
                return;
            }
        }
        {
            using _t = void (ChatService::*)();
            if (_t _q_method = &ChatService::likesChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 11;
                return;
            }
        }
        {
            using _t = void (ChatService::*)();
            if (_t _q_method = &ChatService::chatSearchRequested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 12;
                return;
            }
        }
        {
            using _t = void (ChatService::*)();
            if (_t _q_method = &ChatService::pendingChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 13;
                return;
            }
        }
    }else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<ChatService *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< int*>(_v) = _t->activePeerId(); break;
        case 1: *reinterpret_cast< QString*>(_v) = _t->activePeerName(); break;
        case 2: *reinterpret_cast< bool*>(_v) = _t->activeIsFavorites(); break;
        case 3: *reinterpret_cast< bool*>(_v) = _t->activeIsGroup(); break;
        case 4: *reinterpret_cast< int*>(_v) = _t->activeGroupId(); break;
        case 5: *reinterpret_cast< int*>(_v) = _t->activeGroupMembers(); break;
        case 6: *reinterpret_cast< QString*>(_v) = _t->groupInviteCode(); break;
        case 7: *reinterpret_cast< int*>(_v) = _t->questionsCount(); break;
        case 8: *reinterpret_cast< QString*>(_v) = _t->activePeerPublicId(); break;
        case 9: *reinterpret_cast< QString*>(_v) = _t->activePeerStatus(); break;
        case 10: *reinterpret_cast< int*>(_v) = _t->pendingTick(); break;
        case 11: *reinterpret_cast< QString*>(_v) = _t->activePeerRole(); break;
        case 12: *reinterpret_cast< int*>(_v) = _t->replyToId(); break;
        case 13: *reinterpret_cast< QString*>(_v) = _t->replyPreview(); break;
        case 14: *reinterpret_cast< int*>(_v) = _t->editingMessageId(); break;
        case 15: *reinterpret_cast< QString*>(_v) = _t->lastError(); break;
        case 16: *reinterpret_cast< QString*>(_v) = _t->lastNotice(); break;
        case 17: *reinterpret_cast< bool*>(_v) = _t->recording(); break;
        case 18: *reinterpret_cast< int*>(_v) = _t->voiceMs(); break;
        case 19: *reinterpret_cast< qreal*>(_v) = _t->voiceLevel(); break;
        case 20: *reinterpret_cast< bool*>(_v) = _t->playing(); break;
        case 21: *reinterpret_cast< int*>(_v) = _t->playMs(); break;
        case 22: *reinterpret_cast< int*>(_v) = _t->playDurMs(); break;
        case 23: *reinterpret_cast< QString*>(_v) = _t->playingPath(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    } else if (_c == QMetaObject::BindableProperty) {
    }
}

const QMetaObject *ChatService::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ChatService::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSChatServiceENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int ChatService::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 72)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 72;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 72)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 72;
    }else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 24;
    }
    return _id;
}

// SIGNAL 0
void ChatService::activePeerChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void ChatService::lastErrorChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void ChatService::lastNoticeChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void ChatService::recordingChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void ChatService::voiceTick()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void ChatService::playbackChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void ChatService::videoFrameChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void ChatService::messageSent()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}

// SIGNAL 8
void ChatService::incomingMessage(const QString & _t1, const QString & _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}

// SIGNAL 9
void ChatService::composeChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 9, nullptr);
}

// SIGNAL 10
void ChatService::questionsChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 10, nullptr);
}

// SIGNAL 11
void ChatService::likesChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 11, nullptr);
}

// SIGNAL 12
void ChatService::chatSearchRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 12, nullptr);
}

// SIGNAL 13
void ChatService::pendingChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 13, nullptr);
}
QT_WARNING_POP
