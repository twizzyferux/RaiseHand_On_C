#pragma once

#include <QByteArray>
#include <QImage>
#include <QJsonObject>
#include <QObject>
#include <QQuickPaintedItem>
#include <QString>
#include <QtQml/qqmlregistration.h>

class QAudioSink;
class QAudioSource;
class QCamera;
class QIODevice;
class QMediaCaptureSession;
class QTimer;
class QVideoSink;
class Database;
class Session;
class ChatService;
class SoundFx;
class RemoteApi;

class CallService : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString state READ state NOTIFY stateChanged)
    Q_PROPERTY(bool video READ video NOTIFY stateChanged)
    Q_PROPERTY(QString peerName READ peerName NOTIFY stateChanged)
    Q_PROPERTY(QString peerAvatar READ peerAvatar NOTIFY stateChanged)
    Q_PROPERTY(int peerId READ peerId NOTIFY stateChanged)
    Q_PROPERTY(QString clock READ clock NOTIFY clockChanged)
    Q_PROPERTY(qreal micLevel READ micLevel NOTIFY micLevelChanged)
    Q_PROPERTY(bool muted READ muted NOTIFY controlsChanged)
    Q_PROPERTY(bool cameraOn READ cameraOn NOTIFY controlsChanged)
    Q_PROPERTY(bool speakerOn READ speakerOn NOTIFY controlsChanged)
    Q_PROPERTY(int cameraCount READ cameraCount NOTIFY controlsChanged)
    Q_PROPERTY(QString detail READ detail NOTIFY stateChanged)
    Q_PROPERTY(bool incoming READ incoming NOTIFY stateChanged)

public:
    CallService(Database *db, Session *session, ChatService *chat, SoundFx *sounds, QObject *parent = nullptr);
    ~CallService() override;

    QString state() const { return state_; }
    bool video() const { return video_; }
    QString peerName() const { return peerName_; }
    QString peerAvatar() const { return peerAvatar_; }
    int peerId() const { return peerId_; }
    QString clock() const { return clock_; }
    qreal micLevel() const { return micLevel_; }
    bool muted() const { return muted_; }
    bool cameraOn() const { return cameraOn_; }
    bool speakerOn() const { return speakerOn_; }
    int cameraCount() const { return cameraCount_; }
    QString detail() const { return detail_; }
    bool incoming() const { return incoming_; }
    QImage frame() const { return remoteFrame_.isNull() ? frame_ : remoteFrame_; }

    void setRemote(RemoteApi *remote) { remote_ = remote; }

    Q_INVOKABLE void start(int peerId, const QString &name, bool video);
    Q_INVOKABLE void accept();
    Q_INVOKABLE void hangup();
    Q_INVOKABLE void poll();
    Q_INVOKABLE void toggleMute();
    Q_INVOKABLE void toggleCamera();
    Q_INVOKABLE void toggleSpeaker();
    Q_INVOKABLE void switchCamera();

signals:
    void stateChanged();
    void clockChanged();
    void micLevelChanged();
    void controlsChanged();
    void frameChanged();

private:
    void setState(const QString &state);
    void setDetail(const QString &text);
    void goActive();
    void stopAll();
    void startCamera();
    void stopCamera();
    void startMic();
    void stopMic();
    void ringPulse();
    void tick();
    void loadPeer(int peerId, const QString &name);
    void applyRemote(const QJsonObject &reply, bool fromCreate);
    void playRemoteAudio(const QByteArray &pcm);
    QString captureAudio();
    QString captureImage();
    void finishLocal();
    QString formatClock(int secs) const;

    Database *db_ = nullptr;
    Session *session_ = nullptr;
    ChatService *chat_ = nullptr;
    SoundFx *sounds_ = nullptr;
    RemoteApi *remote_ = nullptr;

    QString state_ = QStringLiteral("idle");
    bool video_ = false;
    QString peerName_;
    QString peerAvatar_;
    int peerId_ = 0;
    QString clock_ = QStringLiteral("0:00");
    QString detail_;
    qreal micLevel_ = 0;
    bool muted_ = false;
    bool cameraOn_ = false;
    bool speakerOn_ = true;
    int cameraCount_ = 0;
    int cameraIndex_ = 0;
    int elapsedSec_ = 0;
    int token_ = 0;
    int callId_ = 0;
    int mediaSeq_ = 0;
    bool logged_ = false;
    bool incoming_ = false;
    bool ending_ = false;
    QByteArray micPending_;

    QCamera *camera_ = nullptr;
    QMediaCaptureSession *capture_ = nullptr;
    QVideoSink *sink_ = nullptr;
    QAudioSource *mic_ = nullptr;
    QAudioSink *speaker_ = nullptr;
    QIODevice *micIo_ = nullptr;
    QIODevice *speakerIo_ = nullptr;
    QTimer *ringTimer_ = nullptr;
    QTimer *clockTimer_ = nullptr;
    QImage frame_;
    QImage remoteFrame_;
    qint64 lastFrameMs_ = 0;
};

class CallVideoItem : public QQuickPaintedItem
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QObject *call READ call WRITE setCall NOTIFY callChanged)
    Q_PROPERTY(qreal radius READ radius WRITE setRadius NOTIFY radiusChanged)

public:
    explicit CallVideoItem(QQuickItem *parent = nullptr);
    void paint(QPainter *painter) override;

    QObject *call() const { return call_; }
    void setCall(QObject *call);
    qreal radius() const { return radius_; }
    void setRadius(qreal radius);

signals:
    void callChanged();
    void radiusChanged();

private:
    QObject *call_ = nullptr;
    qreal radius_ = 0;
};
