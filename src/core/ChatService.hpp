#pragma once

#include "models/ChatListModel.hpp"

#include <QObject>
#include <QHash>
#include <QImage>
#include <QSet>
#include <QStringList>
#include <QString>
#include <QVariantList>
#include <QVariantMap>

class QTimer;
class QAudioSource;
class QIODevice;
class QFile;
class QMediaPlayer;
class QAudioOutput;
class QVideoSink;
class QAudioSink;
class QBuffer;
class Database;
class Session;
class PrefsStore;
class RemoteApi;
class ChatListModel;
class MessageListModel;
class GroupListModel;

class ChatService : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int activePeerId READ activePeerId NOTIFY activePeerChanged)
    Q_PROPERTY(QString activePeerName READ activePeerName NOTIFY activePeerChanged)
    Q_PROPERTY(bool activeIsFavorites READ activeIsFavorites NOTIFY activePeerChanged)
    Q_PROPERTY(bool activeIsGroup READ activeIsGroup NOTIFY activePeerChanged)
    Q_PROPERTY(int activeGroupId READ activeGroupId NOTIFY activePeerChanged)
    Q_PROPERTY(int activeGroupMembers READ activeGroupMembers NOTIFY activePeerChanged)
    Q_PROPERTY(QString groupInviteCode READ groupInviteCode NOTIFY activePeerChanged)
    Q_PROPERTY(int questionsCount READ questionsCount NOTIFY questionsChanged)
    Q_PROPERTY(QString activePeerPublicId READ activePeerPublicId NOTIFY activePeerChanged)
    Q_PROPERTY(QString activePeerStatus READ activePeerStatus NOTIFY activePeerChanged)
    Q_PROPERTY(int pendingTick READ pendingTick NOTIFY pendingChanged)
    Q_PROPERTY(QString activePeerRole READ activePeerRole NOTIFY activePeerChanged)
    Q_PROPERTY(int replyToId READ replyToId NOTIFY composeChanged)
    Q_PROPERTY(QString replyPreview READ replyPreview NOTIFY composeChanged)
    Q_PROPERTY(int editingMessageId READ editingMessageId NOTIFY composeChanged)
    Q_PROPERTY(QString lastError READ lastError NOTIFY lastErrorChanged)
    Q_PROPERTY(QString lastNotice READ lastNotice NOTIFY lastNoticeChanged)
    Q_PROPERTY(bool recording READ recording NOTIFY recordingChanged)
    Q_PROPERTY(int voiceMs READ voiceMs NOTIFY voiceTick)
    Q_PROPERTY(qreal voiceLevel READ voiceLevel NOTIFY voiceTick)
    Q_PROPERTY(bool playing READ playing NOTIFY playbackChanged)
    Q_PROPERTY(int playMs READ playMs NOTIFY playbackChanged)
    Q_PROPERTY(int playDurMs READ playDurMs NOTIFY playbackChanged)
    Q_PROPERTY(QString playingPath READ playingPath NOTIFY playbackChanged)

public:
    ChatService(Database *db, Session *session, PrefsStore *prefs, ChatListModel *chats,
                MessageListModel *messages, GroupListModel *groups,
                         QObject *parent = nullptr);
    void setRemote(RemoteApi *remote) { remote_ = remote; }

    int activePeerId() const { return activePeerId_; }
    QString activePeerName() const { return activePeerName_; }
    bool activeIsFavorites() const { return activeIsFavorites_; }
    bool activeIsGroup() const { return activeIsGroup_; }
    int activeGroupId() const { return activeGroupId_; }
    int activeGroupMembers() const { return activeGroupMembers_; }
    QString groupInviteCode() const { return groupInviteCode_; }
    int questionsCount() const { return questionsCount_; }
    QString activePeerPublicId() const { return activePeerPublicId_; }
    QString activePeerStatus() const { return activePeerStatus_; }
    int pendingTick() const { return pendingTick_; }
    Q_INVOKABLE bool messageWaiting(int id, bool group) const;
    void setReachable(bool online);
    void loadPending();
    QString activePeerRole() const { return activePeerRole_; }
    int replyToId() const { return replyToId_; }
    QString replyPreview() const { return replyPreview_; }
    int editingMessageId() const { return editingMessageId_; }
    QString lastError() const { return lastError_; }
    Q_INVOKABLE void clearError();
    QString lastNotice() const { return lastNotice_; }
    bool recording() const { return recording_; }
    int voiceMs() const { return voiceMs_; }
    qreal voiceLevel() const { return voiceLevel_; }
    bool playing() const { return playing_; }
    int playMs() const { return playMs_; }
    int playDurMs() const { return playDurMs_; }
    QString playingPath() const { return playingPath_; }

    Q_INVOKABLE void refreshChats();
    void notePeersChanged();
    Q_INVOKABLE void refreshGroups();
    Q_INVOKABLE void openChat(int peerId, const QString &peerName);
    Q_INVOKABLE void openGroup(int groupId, const QString &title);
    Q_INVOKABLE void openFavorites();
    Q_INVOKABLE void refreshMessages();
    Q_INVOKABLE void setThreadVisible(bool visible);
    Q_INVOKABLE bool sendMessage(const QString &text);
    Q_INVOKABLE bool sendAttachment(const QString &localPath, const QString &caption = QString());
    Q_INVOKABLE bool sendAlbum(const QVariantList &paths, const QString &caption = QString());
    Q_INVOKABLE bool deleteMessage(int messageId);
    Q_INVOKABLE bool editMessage(int messageId, const QString &text);
    Q_INVOKABLE void setReplyTo(int messageId, const QString &preview);
    Q_INVOKABLE void setEditing(int messageId, const QString &text);
    Q_INVOKABLE void clearCompose();
    Q_INVOKABLE void closeChat();
    Q_INVOKABLE void togglePin(int peerId);
    Q_INVOKABLE int createGroup(const QString &title, const QString &about = QString(),
                                const QString &avatarUrl = QString(),
                                const QVariantList &memberIds = QVariantList());
    Q_INVOKABLE QVariantList sharedWithPeer(const QString &kind) const;
    Q_INVOKABLE void setTyping(bool on);
    Q_INVOKABLE bool peerIsTyping() const;
    Q_INVOKABLE bool startVoice();
    Q_INVOKABLE bool stopVoice();
    Q_INVOKABLE void cancelVoice();
    Q_INVOKABLE void playFile(const QString &path);
    Q_INVOKABLE QImage copyVideoFrame() const { return videoFrame_; }
    Q_INVOKABLE void togglePlay(const QString &path);
    Q_INVOKABLE void seekPlay(const QString &path, qreal ratio);
    Q_INVOKABLE int voiceFileMs(const QString &path) const;
    Q_INVOKABLE QString fileBytes(const QString &path) const;
    Q_INVOKABLE void recordCall(int peerId, const QString &body, bool video);
    Q_INVOKABLE void requestChatSearch();
    Q_INVOKABLE QVariantMap peerProfile(int peerId) const;
    Q_INVOKABLE QVariantMap groupProfile() const;
    Q_INVOKABLE QVariantList listGroupMembers() const;
    Q_INVOKABLE bool updateGroup(const QString &title, const QString &about);
    Q_INVOKABLE bool setGroupAvatar(const QString &avatarUrl);
    Q_INVOKABLE QVariantList listInviteCandidates() const;
    Q_INVOKABLE int inviteGroupMembers(const QVariantList &memberIds);
    Q_INVOKABLE bool joinGroup(const QString &code);
    Q_INVOKABLE QVariantList listQuestions() const;
    Q_INVOKABLE bool addQuestion(const QString &text);
    Q_INVOKABLE bool answerQuestion(int questionId, const QString &text);
    Q_INVOKABLE void toggleQuestionLike(int questionId);
    Q_INVOKABLE void toggleMessageLike(int messageId);
    Q_INVOKABLE QStringList reactionChoices() const;
    Q_INVOKABLE void setMessageReaction(int messageId, const QString &emoji);
    Q_INVOKABLE QString messageReaction(int messageId) const;
    Q_INVOKABLE QString myReaction(int messageId) const;
    Q_INVOKABLE bool messageLiked(int messageId) const;
    Q_INVOKABLE void refreshQuestions();

signals:
    void activePeerChanged();
    void lastErrorChanged();
    void lastNoticeChanged();
    void recordingChanged();
    void voiceTick();
    void playbackChanged();
    void videoFrameChanged();
    void messageSent();
    void incomingMessage(const QString &name, const QString &body);
    void composeChanged();
    void questionsChanged();
    void likesChanged();
    void chatSearchRequested();
    void pendingChanged();

private:
    void setError(const QString &error);
    void noteIncoming(const QVector<ChatRow> &rows);
    void setNotice(const QString &notice);
    void loadPeerMeta(int peerId);
    void noteOutgoing(int id, bool group);
    void savePending();
    QString previewForMessage(int messageId) const;

    Database *db_ = nullptr;
    RemoteApi *remote_ = nullptr;
    Session *session_ = nullptr;
    PrefsStore *prefs_ = nullptr;
    ChatListModel *chats_ = nullptr;
    MessageListModel *messages_ = nullptr;
    GroupListModel *groups_ = nullptr;
    int activePeerId_ = 0;
    QString activePeerName_;
    QString activePeerPublicId_;
    QString activePeerStatus_;
    QHash<int, int> seenLast_;
    bool alertsPrimed_ = false;
    QString activePeerRole_;
    bool activeIsFavorites_ = false;
    bool activeIsGroup_ = false;
    bool threadVisible_ = false;
    bool readReceiptsEnabled_ = true;
    bool receiptSettingsLoaded_ = false;
    int activeGroupId_ = 0;
    int activeGroupMembers_ = 0;
    QString groupInviteCode_;
    int questionsCount_ = 0;
    int replyToId_ = 0;
    QString replyPreview_;
    int editingMessageId_ = 0;
    QString lastError_;
    QString lastNotice_;
    bool online_ = true;
    int pendingTick_ = 0;
    QSet<QString> pending_;
    bool recording_ = false;
    int voiceMs_ = 0;
    qreal voiceLevel_ = 0;
    bool playing_ = false;
    int playMs_ = 0;
    int playDurMs_ = 0;
    qreal pendingSeek_ = -1;
    QString playingPath_;
    int playOriginMs_ = 0;
    QTimer *voiceTimer_ = nullptr;
    QTimer *playClock_ = nullptr;
    qint64 voiceStartedMs_ = 0;
    QHash<int, QString> reactions_;
    QHash<int, QString> reactionLine_;
    QAudioSource *mic_ = nullptr;
    QIODevice *micIo_ = nullptr;
    QFile *wavFile_ = nullptr;
    QMediaPlayer *player_ = nullptr;
    QAudioOutput *audioOut_ = nullptr;
    QVideoSink *videoSink_ = nullptr;
    QImage videoFrame_;
    QAudioSink *voiceSink_ = nullptr;
    QBuffer *voicePlayBuf_ = nullptr;

    void stopVoicePlayback();
    void playWav(const QString &shownPath, const QString &localPath, qreal ratio);

    void reloadMessageLikes();
    void touchActivity();
    QString threadKey() const;
    bool finishVoice(bool send);
    void ensurePlayer();
    void clearVideoFrame();
    QString localMediaPath(const QString &path) const;
    void markThreadRead();
    QString likeScope() const;
};
