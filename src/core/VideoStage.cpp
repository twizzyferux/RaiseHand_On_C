#include "core/VideoStage.hpp"

#include <QPainter>

VideoStage::VideoStage(QQuickItem *parent)
    : QQuickPaintedItem(parent)
{
    setFillColor(Qt::transparent);
}

void VideoStage::setSource(QObject *source)
{
    if (source_ == source)
        return;
    if (source_)
        disconnect(source_, nullptr, this, nullptr);
    source_ = source;
    if (source_)
        connect(source_, SIGNAL(videoFrameChanged()), this, SLOT(pullFrame()));
    frame_ = QImage();
    emit sourceChanged();
    emit frameUpdated();
    update();
}

void VideoStage::pullFrame()
{
    if (!source_)
        return;
    QImage next;
    if (!QMetaObject::invokeMethod(source_, "copyVideoFrame", Qt::DirectConnection,
                                   Q_RETURN_ARG(QImage, next)))
        return;
    const bool had = !frame_.isNull();
    frame_ = std::move(next);
    if (had != !frame_.isNull())
        emit frameUpdated();
    update();
}

void VideoStage::paint(QPainter *painter)
{
    if (frame_.isNull())
        return;
    const QRectF box = boundingRect();
    const QSize fitted = frame_.size().scaled(box.size().toSize(), Qt::KeepAspectRatio);
    if (fitted.isEmpty())
        return;
    const QRectF dest((box.width() - fitted.width()) / 2.0,
                      (box.height() - fitted.height()) / 2.0,
                      fitted.width(),
                      fitted.height());
    painter->drawImage(dest, frame_);
}
