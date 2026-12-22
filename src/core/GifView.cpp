#include "core/GifView.hpp"

#include <QImageReader>
#include <QMetaObject>
#include <QPainter>
#include <QThread>
#include <QUrl>

#include <QVector>

#include <atomic>

class GifDecoder : public QObject
{
    Q_OBJECT

public:
    int bump() { return ticket_.fetch_add(1) + 1; }

public slots:
    void startFile(const QString &path, int ticket)
    {
        if (path.isEmpty() || ticket_.load() != ticket)
            return;
        QImageReader reader(path);
        const QSize size = reader.size();
        if (size.isValid() && size.width() > 420) {
            reader.setScaledSize(QSize(420, qMax(1, size.height() * 420 / qMax(1, size.width()))));
        }
        QVector<QImage> frames;
        frames.reserve(24);
        while (frames.size() < 24 && ticket_.load() == ticket) {
            QImage image = reader.read();
            if (image.isNull())
                break;
            frames.append(image);
            if (frames.size() == 1)
                emit frameReady(image);
        }
        if (frames.size() < 2 || ticket_.load() != ticket)
            return;
        while (ticket_.load() == ticket) {
            for (const QImage &image : frames) {
                if (ticket_.load() != ticket)
                    return;
                emit frameReady(image);
                QThread::msleep(100);
            }
        }
    }

signals:
    void frameReady(const QImage &image);

private:
    std::atomic<int> ticket_{0};
};

GifView::GifView(QQuickItem *parent)
    : QQuickPaintedItem(parent)
    , thread_(new QThread(this))
    , decoder_(new GifDecoder)
{
    decoder_->moveToThread(thread_);
    connect(decoder_, &GifDecoder::frameReady, this, &GifView::showFrame, Qt::QueuedConnection);
    connect(thread_, &QThread::finished, decoder_, &QObject::deleteLater);
    connect(this, &QQuickItem::visibleChanged, this, [this]() { restart(); });
    thread_->start();
}

GifView::~GifView()
{
    if (decoder_)
        decoder_->bump();
    thread_->quit();
    thread_->wait(1500);
}

QString GifView::localPath() const
{
    if (source_.startsWith(QLatin1String("file:"), Qt::CaseInsensitive))
        return QUrl(source_).toLocalFile();
    return source_;
}

void GifView::setSource(const QString &source)
{
    if (source_ == source)
        return;
    source_ = source;
    emit sourceChanged();
    restart();
}

void GifView::setPlaying(bool playing)
{
    if (playing_ == playing)
        return;
    playing_ = playing;
    emit playingChanged();
    restart();
}

void GifView::restart()
{
    if (!decoder_)
        return;
    const int ticket = decoder_->bump();
    const QString path = localPath();
    if (path.isEmpty() || !playing_ || !isVisible())
        return;
    QMetaObject::invokeMethod(
        decoder_,
        "startFile",
        Qt::QueuedConnection,
        Q_ARG(QString, path),
        Q_ARG(int, ticket));
}

void GifView::showFrame(const QImage &image)
{
    if (image.isNull())
        return;
    frame_ = image;
    if (frameWidth_ != image.width() || frameHeight_ != image.height()) {
        frameWidth_ = image.width();
        frameHeight_ = image.height();
        emit frameUpdated();
    }
    update();
}

void GifView::paint(QPainter *painter)
{
    if (frame_.isNull() || width() < 1 || height() < 1)
        return;
    painter->setRenderHint(QPainter::SmoothPixmapTransform, true);
    painter->setClipRect(QRectF(0, 0, width(), height()));
    const qreal scale = qMax(width() / frame_.width(), height() / frame_.height());
    const QSizeF drawn(frame_.width() * scale, frame_.height() * scale);
    const QRectF dest((width() - drawn.width()) / 2.0, (height() - drawn.height()) / 2.0,
                      drawn.width(), drawn.height());
    painter->drawImage(dest, frame_);
}

#include "GifView.moc"
