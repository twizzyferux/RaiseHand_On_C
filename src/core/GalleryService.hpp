#pragma once

#include <QImage>
#include <QObject>
#include <QQuickPaintedItem>
#include <QStringList>
#include <QtQml/qqmlregistration.h>

class QCamera;
class QImageCapture;
class QMediaCaptureSession;
class QVideoSink;

class GalleryService : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QStringList photos READ photos NOTIFY libraryChanged)
    Q_PROPERTY(QStringList videos READ videos NOTIFY libraryChanged)
    Q_PROPERTY(QStringList files READ files NOTIFY libraryChanged)
    Q_PROPERTY(bool cameraReady READ cameraReady NOTIFY cameraChanged)

public:
    explicit GalleryService(QObject *parent = nullptr);
    ~GalleryService() override;

    QStringList photos() const { return photos_; }
    QStringList videos() const { return videos_; }
    QStringList files() const { return files_; }
    bool cameraReady() const { return cameraReady_; }
    QImage frame() const { return frame_; }

    Q_INVOKABLE void refresh();
    Q_INVOKABLE void startCamera();
    Q_INVOKABLE void stopCamera();
    Q_INVOKABLE void snap();

signals:
    void libraryChanged();
    void cameraChanged();
    void frameChanged();
    void shotReady(const QString &url);
    void errorChanged(const QString &text);

private:
    QStringList photos_;
    QStringList videos_;
    QStringList files_;
    bool cameraReady_ = false;
    QImage frame_;
    qint64 lastFrameMs_ = 0;
    QCamera *camera_ = nullptr;
    QMediaCaptureSession *session_ = nullptr;
    QVideoSink *sink_ = nullptr;
    QImageCapture *still_ = nullptr;
};

class GalleryPreview : public QQuickPaintedItem
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QObject *gallery READ gallery WRITE setGallery NOTIFY galleryChanged)

public:
    explicit GalleryPreview(QQuickItem *parent = nullptr);
    void paint(QPainter *painter) override;
    QObject *gallery() const { return gallery_; }
    void setGallery(QObject *gallery);

signals:
    void galleryChanged();

private:
    QObject *gallery_ = nullptr;
};
