#include "core/GalleryService.hpp"

#include <QCamera>
#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QImageCapture>
#include <QMediaCaptureSession>
#include <QMediaDevices>
#include <QPainter>
#include <QStandardPaths>
#include <QUrl>
#include <QUuid>
#include <QVideoFrame>
#include <QVideoSink>

#include <algorithm>

namespace {

bool isExt(const QString &ext, const QStringList &list)
{
    return list.contains(ext, Qt::CaseInsensitive);
}

void takeFiles(const QString &dirPath, QList<QFileInfo> *out, int cap)
{
    QDir dir(dirPath);
    if (!dir.exists() || out->size() >= cap)
        return;
    const auto files = dir.entryInfoList(QDir::Files | QDir::NoDotAndDotDot, QDir::Time);
    for (const QFileInfo &fi : files) {
        if (out->size() >= cap)
            return;
        if (fi.size() > 0)
            out->push_back(fi);
    }
    const auto subs = dir.entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Time);
    int folders = 0;
    for (const QFileInfo &sub : subs) {
        if (out->size() >= cap || ++folders > 6)
            return;
        const auto inner = QDir(sub.absoluteFilePath()).entryInfoList(QDir::Files | QDir::NoDotAndDotDot, QDir::Time);
        int n = 0;
        for (const QFileInfo &fi : inner) {
            if (out->size() >= cap || ++n > 30)
                break;
            if (fi.size() > 0)
                out->push_back(fi);
        }
    }
}

QString fileUrl(const QString &path)
{
    return QUrl::fromLocalFile(path).toString();
}

} // namespace

GalleryService::GalleryService(QObject *parent)
    : QObject(parent)
{
}

GalleryService::~GalleryService()
{
    stopCamera();
}

void GalleryService::refresh()
{
    const QStringList roots = {
        QStandardPaths::writableLocation(QStandardPaths::PicturesLocation),
        QStandardPaths::writableLocation(QStandardPaths::MoviesLocation),
        QStandardPaths::writableLocation(QStandardPaths::DownloadLocation),
        QStandardPaths::writableLocation(QStandardPaths::DesktopLocation),
        QStandardPaths::writableLocation(QStandardPaths::HomeLocation) + QStringLiteral("/Pictures"),
        QStandardPaths::writableLocation(QStandardPaths::HomeLocation) + QStringLiteral("/Videos")
    };
    QList<QFileInfo> found;
    for (const QString &root : roots)
        takeFiles(root, &found, 240);
    std::sort(found.begin(), found.end(), [](const QFileInfo &a, const QFileInfo &b) {
        return a.lastModified() > b.lastModified();
    });

    const QStringList imageExt = {QStringLiteral("jpg"), QStringLiteral("jpeg"), QStringLiteral("png"),
                                  QStringLiteral("webp"), QStringLiteral("gif")};
    const QStringList videoExt = {QStringLiteral("mp4"), QStringLiteral("mov"), QStringLiteral("webm")};
    const QStringList fileExt = {QStringLiteral("pdf"), QStringLiteral("txt"), QStringLiteral("zip"),
                                 QStringLiteral("doc"), QStringLiteral("docx"),
                                 QStringLiteral("mp3"), QStringLiteral("m4a"), QStringLiteral("ogg")};

    QStringList photos;
    QStringList videos;
    QStringList files;
    for (const QFileInfo &fi : found) {
        const QString ext = fi.suffix().toLower();
        const QString url = fileUrl(fi.absoluteFilePath());
        if (isExt(ext, imageExt) && photos.size() < 60)
            photos.push_back(url);
        else if (isExt(ext, videoExt) && videos.size() < 60)
            videos.push_back(url);
        else if (isExt(ext, fileExt) && files.size() < 40)
            files.push_back(url);
    }
    photos_ = photos;
    videos_ = videos;
    files_ = files;
    emit libraryChanged();
}

void GalleryService::startCamera()
{
    const auto cams = QMediaDevices::videoInputs();
    if (cams.isEmpty()) {
        cameraReady_ = false;
        emit cameraChanged();
        emit errorChanged(QStringLiteral("Камера не найдена"));
        return;
    }
    if (!session_)
        session_ = new QMediaCaptureSession(this);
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
            if (img.width() > 640)
                img = img.scaled(640, 640, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            frame_ = img.mirrored(true, false);
            emit frameChanged();
        });
    }
    if (!still_) {
        still_ = new QImageCapture(this);
        connect(still_, &QImageCapture::imageSaved, this, [this](int, const QString &path) {
            emit shotReady(fileUrl(path));
        });
        connect(still_, &QImageCapture::errorOccurred, this, [this](int, QImageCapture::Error, const QString &text) {
            emit errorChanged(text);
        });
    }
    if (!camera_)
        camera_ = new QCamera(cams.first(), this);
    session_->setCamera(camera_);
    session_->setVideoSink(sink_);
    session_->setImageCapture(still_);
    camera_->start();
    cameraReady_ = true;
    emit cameraChanged();
}

void GalleryService::stopCamera()
{
    if (camera_)
        camera_->stop();
    frame_ = QImage();
    if (cameraReady_) {
        cameraReady_ = false;
        emit cameraChanged();
    }
    emit frameChanged();
}

void GalleryService::snap()
{
    if (!still_ || !cameraReady_) {
        emit errorChanged(QStringLiteral("Камера не готова"));
        return;
    }
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
                        + QStringLiteral("/uploads/chat");
    QDir().mkpath(dir);
    const QString path = dir + QLatin1Char('/')
                         + QUuid::createUuid().toString(QUuid::WithoutBraces)
                         + QStringLiteral(".jpg");
    still_->captureToFile(path);
}

GalleryPreview::GalleryPreview(QQuickItem *parent)
    : QQuickPaintedItem(parent)
{
    setAntialiasing(true);
}

void GalleryPreview::setGallery(QObject *gallery)
{
    if (gallery_ == gallery)
        return;
    if (gallery_)
        disconnect(gallery_, nullptr, this, nullptr);
    gallery_ = gallery;
    if (auto *svc = qobject_cast<GalleryService *>(gallery_)) {
        connect(svc, &GalleryService::frameChanged, this, [this]() { update(); }, Qt::QueuedConnection);
    }
    emit galleryChanged();
    update();
}

void GalleryPreview::paint(QPainter *painter)
{
    painter->setRenderHint(QPainter::Antialiasing, true);
    const QRectF box = boundingRect();
    painter->fillRect(box, QColor(QStringLiteral("#1A1922")));
    auto *svc = qobject_cast<GalleryService *>(gallery_);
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
