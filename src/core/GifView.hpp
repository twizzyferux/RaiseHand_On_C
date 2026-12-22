#pragma once

#include <QImage>
#include <QQuickPaintedItem>
#include <QtQml/qqmlregistration.h>

class QThread;
class GifDecoder;

class GifView : public QQuickPaintedItem
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QString source READ source WRITE setSource NOTIFY sourceChanged)
    Q_PROPERTY(bool playing READ playing WRITE setPlaying NOTIFY playingChanged)
    Q_PROPERTY(int frameWidth READ frameWidth NOTIFY frameUpdated)
    Q_PROPERTY(int frameHeight READ frameHeight NOTIFY frameUpdated)

public:
    explicit GifView(QQuickItem *parent = nullptr);
    ~GifView() override;

    void paint(QPainter *painter) override;

    QString source() const { return source_; }
    void setSource(const QString &source);
    bool playing() const { return playing_; }
    void setPlaying(bool playing);
    int frameWidth() const { return frameWidth_; }
    int frameHeight() const { return frameHeight_; }

signals:
    void sourceChanged();
    void playingChanged();
    void frameUpdated();

private:
    void restart();
    void showFrame(const QImage &image);
    QString localPath() const;

    QThread *thread_ = nullptr;
    GifDecoder *decoder_ = nullptr;
    QImage frame_;
    QString source_;
    bool playing_ = true;
    int frameWidth_ = 0;
    int frameHeight_ = 0;
};
