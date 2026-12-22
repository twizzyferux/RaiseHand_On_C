#include "core/CallService.hpp"

#include "core/ChatService.hpp"
#include "core/RemoteApi.hpp"
#include "core/Session.hpp"
#include "core/SoundFx.hpp"
#include "db/Database.hpp"

#include <QAudioFormat>
#include <QAudioSink>
#include <QAudioSource>
#include <QBuffer>
#include <QCamera>
#include <QDateTime>
#include <QFileInfo>
#include <QMediaCaptureSession>
#include <QMediaDevices>
#include <QPainter>
#include <QPainterPath>
#include <QSqlQuery>
#include <QTimer>
#include <QJsonDocument>
#include <QUrl>
#include <QVideoFrame>
#include <QVideoSink>
#include <QtMath>

CallService::CallService(Database *db, Session *session, ChatService *chat, SoundFx *sounds, QObject *parent)
    : QObject(parent)
    , db_(db)
    , session_(session)
    , chat_(chat)
    , sounds_(sounds)
{
    ringTimer_ = new QTimer(this);
    ringTimer_->setInterval(2000);
    connect(ringTimer_, &QTimer::timeout, this, &CallService::ringPulse);
    clockTimer_ = new QTimer(this);
    clockTimer_->setInterval(1000);
    connect(clockTimer_, &QTimer::timeout, this, &CallService::tick);
    cameraCount_ = QMediaDevices::videoInputs().size();
}

CallService::~CallService()
{
    stopAll();
}

void CallService::setState(const QString &state)
{
    if (state_ == state)
        return;
    state_ = state;
    emit stateChanged();
}

void CallService::setDetail(const QString &text)
{
    if (detail_ == text)
        return;
    detail_ = text;
    emit stateChanged();
}

QString CallService::formatClock(int secs) const
{
    secs = qMax(0, secs);
    return QStringLiteral("%1:%2")
        .arg(secs / 60)
        .arg(secs % 60, 2, 10, QLatin1Char('0'));
}

void CallService::loadPeer(int peerId, const QString &name)
{
    peerId_ = peerId;
    peerName_ = name.trimmed();
    peerAvatar_.clear();
    if (!db_ || peerId <= 0)
        return;
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral("SELECT first_name, last_name, avatar_path FROM users WHERE id = ?"));
    q.addBindValue(peerId);
    if (!q.exec() || !q.next())
        return;
    if (peerName_.isEmpty())
        peerName_ = (q.value(0).toString() + QLatin1Char(' ') + q.value(1).toString()).trimmed();
    const QString path = q.value(2).toString();
    if (!path.isEmpty() && QFileInfo::exists(path))
        peerAvatar_ = QUrl::fromLocalFile(path).toString();
}

void CallService::start(int peerId, const QString &name, bool video)
{
    if (!session_ || !session_->loggedIn() || peerId <= 0)
        return;
    if (state_ != QLatin1String("idle"))
        hangup();
    loadPeer(peerId, name);
    video_ = video;
    muted_ = false;
    speakerOn_ = true;
    cameraOn_ = video;
    elapsedSec_ = 0;
    logged_ = false;
    clock_ = QStringLiteral("0:00");
    micLevel_ = 0;
    frame_ = QImage();
    cameraCount_ = QMediaDevices::videoInputs().size();
    incoming_ = false;
    callId_ = 0;
    mediaSeq_ = 0;
    remoteFrame_ = QImage();
    const int token = ++token_;
    Q_UNUSED(token);
    setState(QStringLiteral("ringing"));
    emit controlsChanged();
    emit clockChanged();
    emit micLevelChanged();
    if (video_)
        startCamera();
    if (remote_ && RemoteApi::active(session_)) {
        QJsonObject body;
        body.insert(QStringLiteral("peer_id"), peerId);
        body.insert(QStringLiteral("video"), video_);
        QJsonObject reply;
        QString netError;
        if (!remote_->post(QStringLiteral("/api/calls"), body, session_->token(), reply, netError)) {
            logged_ = true;
            finishLocal();
            return;
        }
        applyRemote(reply, true);
        setDetail(QStringLiteral("Ждём ответа"));
        ringTimer_->start();
        return;
    }
    setDetail(QStringLiteral("Нет связи с сервером"));
    ringTimer_->start();
}

void CallService::goActive()
{
    if (state_ != QLatin1String("ringing"))
        return;
    ringTimer_->stop();
    setDetail(QStringLiteral("На связи"));
    setState(QStringLiteral("active"));
    elapsedSec_ = 0;
    clock_ = formatClock(0);
    emit clockChanged();
    clockTimer_->start();
    if (!muted_)
        startMic();
}

void CallService::accept()
{
    if (!incoming_ || state_ != QLatin1String("ringing") || callId_ <= 0 || !remote_)
        return;
    QJsonObject pulse;
    pulse.insert(QStringLiteral("id"), callId_);
    pulse.insert(QStringLiteral("action"), QStringLiteral("accept"));
    QJsonObject reply;
    QString netError;
    if (!remote_->post(QStringLiteral("/api/calls/pulse"), pulse, session_->token(), reply, netError)) {
        setDetail(netError);
        return;
    }
    incoming_ = false;
    applyRemote(reply, false);
}

void CallService::hangup()
{
    if (state_ == QLatin1String("idle"))
        return;
    if (remote_ && RemoteApi::active(session_) && callId_ > 0 && !ending_) {
        ending_ = true;
        QJsonObject pulse;
        pulse.insert(QStringLiteral("id"), callId_);
        pulse.insert(QStringLiteral("action"), QStringLiteral("end"));
        QJsonObject reply;
        QString netError;
        remote_->post(QStringLiteral("/api/calls/pulse"), pulse, session_->token(), reply, netError);
        ending_ = false;
    }
    finishLocal();
}

void CallService::stopAll()
{
    ringTimer_->stop();
    clockTimer_->stop();
    stopMic();
    stopCamera();
}

void CallService::toggleMute()
{
    if (state_ == QLatin1String("idle"))
        return;
    muted_ = !muted_;
    if (muted_)
        stopMic();
    else if (state_ == QLatin1String("active"))
        startMic();
    if (muted_) {
        micLevel_ = 0;
        emit micLevelChanged();
    }
    emit controlsChanged();
}

void CallService::toggleCamera()
{
    if (state_ == QLatin1String("idle"))
        return;
    cameraOn_ = !cameraOn_;
    video_ = cameraOn_ || video_;
    if (cameraOn_)
        startCamera();
    else
        stopCamera();
    emit controlsChanged();
    emit stateChanged();
}

void CallService::toggleSpeaker()
{
    speakerOn_ = !speakerOn_;
    emit controlsChanged();
}

void CallService::switchCamera()
{
    const auto cams = QMediaDevices::videoInputs();
    cameraCount_ = cams.size();
    if (cams.size() < 2 || !camera_)
        return;
    cameraIndex_ = (cameraIndex_ + 1) % cams.size();
    camera_->setCameraDevice(cams.at(cameraIndex_));
    emit controlsChanged();
}

void CallService::ringPulse()
{
    if (state_ != QLatin1String("ringing") || !sounds_)
        return;
    sounds_->playRing(speakerOn_);
}

void CallService::tick()
{
    if (state_ != QLatin1String("active"))
        return;
    ++elapsedSec_;
    clock_ = formatClock(elapsedSec_);
    emit clockChanged();
}

void CallService::startCamera()
{
    const auto cams = QMediaDevices::videoInputs();
    cameraCount_ = cams.size();
    if (cams.isEmpty()) {
        cameraOn_ = false;
        setDetail(QStringLiteral("Камера не найдена"));
        emit controlsChanged();
        return;
    }
    if (cameraIndex_ >= cams.size())
        cameraIndex_ = 0;
    if (!capture_)
        capture_ = new QMediaCaptureSession(this);
    if (!sink_) {
        sink_ = new QVideoSink(this);
        connect(sink_, &QVideoSink::videoFrameChanged, this, [this](const QVideoFrame &incoming) {
            const qint64 now = QDateTime::currentMSecsSinceEpoch();
            if (now - lastFrameMs_ < 50)
                return;
            lastFrameMs_ = now;
            QVideoFrame frame = incoming;
            QImage img = frame.toImage();
            if (img.isNull())
                return;
            if (img.width() > 720)
                img = img.scaled(720, 720, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            frame_ = img.mirrored(true, false);
            emit frameChanged();
        });
    }
    if (!camera_)
        camera_ = new QCamera(cams.at(cameraIndex_), this);
    else
        camera_->setCameraDevice(cams.at(cameraIndex_));
    capture_->setCamera(camera_);
    capture_->setVideoSink(sink_);
    camera_->start();
    cameraOn_ = true;
    emit controlsChanged();
}

void CallService::stopCamera()
{
    if (camera_)
        camera_->stop();
    frame_ = QImage();
    emit frameChanged();
}

void CallService::startMic()
{
    if (mic_)
        return;
    const QAudioDevice device = QMediaDevices::defaultAudioInput();
    if (device.isNull()) {
        setDetail(QStringLiteral("Микрофон не найден"));
        return;
    }
    QAudioFormat fmt;
    fmt.setSampleRate(16000);
    fmt.setChannelCount(1);
    fmt.setSampleFormat(QAudioFormat::Int16);
    if (!device.isFormatSupported(fmt)) {
        setDetail(QStringLiteral("Микрофон не поддерживает запись"));
        return;
    }
    mic_ = new QAudioSource(device, fmt, this);
    micIo_ = mic_->start();
    if (!micIo_) {
        mic_->deleteLater();
        mic_ = nullptr;
        setDetail(QStringLiteral("Не удалось открыть микрофон"));
        return;
    }
    connect(micIo_, &QIODevice::readyRead, this, [this]() {
        if (!micIo_ || muted_)
            return;
        const QByteArray bytes = micIo_->readAll();
        if (micPending_.size() < 16000)
            micPending_.append(bytes);
        const int n = bytes.size() / int(sizeof(qint16));
        if (n < 8)
            return;
        const auto *samples = reinterpret_cast<const qint16 *>(bytes.constData());
        double acc = 0;
        int used = 0;
        for (int i = 0; i < n; i += 8) {
            const double v = samples[i] / 32768.0;
            acc += v * v;
            ++used;
        }
        const qreal level = qBound(0.0, qSqrt(acc / qMax(1, used)) * 6.0, 1.0);
        if (qAbs(level - micLevel_) > 0.04) {
            micLevel_ = level;
            emit micLevelChanged();
        }
    });
}

void CallService::poll()
{
    if (ending_ || !remote_ || !session_ || !RemoteApi::active(session_))
        return;
    QJsonObject pulse;
    pulse.insert(QStringLiteral("id"), callId_);
    if (state_ == QLatin1String("active")) {
        const QString audio = captureAudio();
        const QString image = captureImage();
        if (!audio.isEmpty())
            pulse.insert(QStringLiteral("audio_b64"), audio);
        if (!image.isEmpty())
            pulse.insert(QStringLiteral("image_b64"), image);
    }
    QJsonObject reply;
    QString netError;
    if (!remote_->post(QStringLiteral("/api/calls/pulse"), pulse, session_->token(), reply, netError))
        return;
    applyRemote(reply, false);
}

void CallService::applyRemote(const QJsonObject &reply, bool fromCreate)
{
    const QJsonObject call = reply.value(QStringLiteral("call")).toObject();
    if (call.isEmpty()) {
        if (!fromCreate && state_ != QLatin1String("idle"))
            finishLocal();
        return;
    }
    const QString remoteState = call.value(QStringLiteral("state")).toString();
    if (remoteState == QLatin1String("ended")) {
        finishLocal();
        return;
    }
    callId_ = call.value(QStringLiteral("id")).toInt();
    const bool wasIncoming = incoming_;
    incoming_ = call.value(QStringLiteral("incoming")).toBool();
    if (state_ == QLatin1String("idle")) {
        video_ = call.value(QStringLiteral("video")).toBool();
        cameraOn_ = video_;
        loadPeer(call.value(QStringLiteral("peer_id")).toInt(),
                 call.value(QStringLiteral("peer_name")).toString());
        setState(QStringLiteral("ringing"));
        setDetail(incoming_ ? QStringLiteral("Входящий звонок") : QStringLiteral("Ждём ответа"));
        ringTimer_->start();
        if (video_)
            startCamera();
        emit controlsChanged();
    }
    if (remoteState == QLatin1String("active") && state_ == QLatin1String("ringing")) {
        incoming_ = false;
        goActive();
    } else if (wasIncoming != incoming_) {
        emit stateChanged();
    }
    const int seq = reply.value(QStringLiteral("media_seq")).toInt();
    if (seq > 0 && seq != mediaSeq_ && state_ == QLatin1String("active")) {
        mediaSeq_ = seq;
        const QByteArray audio = QByteArray::fromBase64(reply.value(QStringLiteral("audio_b64")).toString().toLatin1());
        if (!audio.isEmpty() && speakerOn_)
            playRemoteAudio(audio);
        const QByteArray jpg = QByteArray::fromBase64(reply.value(QStringLiteral("image_b64")).toString().toLatin1());
        if (!jpg.isEmpty()) {
            QImage img;
            img.loadFromData(jpg, "JPEG");
            if (!img.isNull()) {
                remoteFrame_ = img;
                emit frameChanged();
            }
        }
    }
}

void CallService::finishLocal()
{
    const bool wasVideo = video_;
    const int peer = peerId_;
    const bool missed = state_ == QLatin1String("ringing");
    const int secs = elapsedSec_;
    stopAll();
    if (speaker_) {
        speaker_->stop();
        speaker_->deleteLater();
        speaker_ = nullptr;
        speakerIo_ = nullptr;
    }
    video_ = false;
    incoming_ = false;
    callId_ = 0;
    mediaSeq_ = 0;
    peerId_ = 0;
    peerName_.clear();
    peerAvatar_.clear();
    frame_ = QImage();
    remoteFrame_ = QImage();
    micPending_.clear();
    micLevel_ = 0;
    setDetail(QString());
    setState(QStringLiteral("idle"));
    emit controlsChanged();
    emit micLevelChanged();
    emit frameChanged();
    if (!logged_ && chat_ && peer > 0) {
        logged_ = true;
        const QString text = missed
                                 ? (wasVideo ? QStringLiteral("Пропущенный видеозвонок")
                                             : QStringLiteral("Пропущенный звонок"))
                                 : QStringLiteral("%1 · %2")
                                       .arg(wasVideo ? QStringLiteral("Видеозвонок") : QStringLiteral("Звонок"))
                                       .arg(formatClock(secs));
        chat_->recordCall(peer, text, wasVideo);
    }
}

QString CallService::captureAudio()
{
    if (micPending_.isEmpty())
        return {};
    const QByteArray chunk = micPending_.left(8000);
    micPending_.remove(0, chunk.size());
    return QString::fromLatin1(chunk.toBase64());
}

QString CallService::captureImage()
{
    if (!video_ || !cameraOn_ || frame_.isNull())
        return {};
    QImage small = frame_;
    if (small.width() > 320)
        small = small.scaled(320, 320, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    QByteArray bytes;
    QBuffer buffer(&bytes);
    buffer.open(QIODevice::WriteOnly);
    small.save(&buffer, "JPEG", 40);
    if (bytes.isEmpty())
        return {};
    return QString::fromLatin1(bytes.toBase64());
}

void CallService::playRemoteAudio(const QByteArray &pcm)
{
    if (pcm.isEmpty() || !speakerOn_)
        return;
    if (!speaker_) {
        QAudioFormat fmt;
        fmt.setSampleRate(16000);
        fmt.setChannelCount(1);
        fmt.setSampleFormat(QAudioFormat::Int16);
        const QAudioDevice device = QMediaDevices::defaultAudioOutput();
        if (device.isNull())
            return;
        speaker_ = new QAudioSink(device, fmt, this);
        speakerIo_ = speaker_->start();
    }
    if (speakerIo_)
        speakerIo_->write(pcm);
}

void CallService::stopMic()
{
    if (mic_) {
        mic_->stop();
        mic_->deleteLater();
        mic_ = nullptr;
    }
    micIo_ = nullptr;
    if (micLevel_ != 0) {
        micLevel_ = 0;
        emit micLevelChanged();
    }
}

CallVideoItem::CallVideoItem(QQuickItem *parent)
    : QQuickPaintedItem(parent)
{
    setAntialiasing(true);
}

void CallVideoItem::setCall(QObject *call)
{
    if (call_ == call)
        return;
    if (call_)
        disconnect(call_, nullptr, this, nullptr);
    call_ = call;
    if (auto *svc = qobject_cast<CallService *>(call_)) {
        connect(svc, &CallService::frameChanged, this, [this]() { update(); }, Qt::QueuedConnection);
    }
    emit callChanged();
    update();
}

void CallVideoItem::setRadius(qreal radius)
{
    if (qAbs(radius_ - radius) < 0.5)
        return;
    radius_ = radius;
    emit radiusChanged();
    update();
}

void CallVideoItem::paint(QPainter *painter)
{
    painter->setRenderHint(QPainter::Antialiasing, true);
    const QRectF box = boundingRect();
    if (radius_ > 0) {
        QPainterPath path;
        path.addRoundedRect(box, radius_, radius_);
        painter->setClipPath(path);
    }
    painter->fillRect(box, QColor(QStringLiteral("#1A1922")));
    auto *svc = qobject_cast<CallService *>(call_);
    if (!svc)
        return;
    const QImage img = svc->frame();
    if (img.isNull())
        return;
    QSizeF fitted(img.size());
    fitted.scale(box.size(), Qt::KeepAspectRatioByExpanding);
    const QRectF dst(box.center().x() - fitted.width() / 2.0,
                     box.center().y() - fitted.height() / 2.0,
                     fitted.width(),
                     fitted.height());
    painter->drawImage(dst, img);
}
