#pragma once

#include <QImage>
#include <QObject>
#include <QQuickPaintedItem>
#include <QtQml/qqmlregistration.h>

class VideoStage : public QQuickPaintedItem
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QObject *source READ source WRITE setSource NOTIFY sourceChanged)
    Q_PROPERTY(bool hasFrame READ hasFrame NOTIFY frameUpdated)

public:
    explicit VideoStage(QQuickItem *parent = nullptr);

    void paint(QPainter *painter) override;
    QObject *source() const { return source_; }
    void setSource(QObject *source);
    bool hasFrame() const { return !frame_.isNull(); }

signals:
    void sourceChanged();
    void frameUpdated();

private slots:
    void pullFrame();

private:
    QObject *source_ = nullptr;
    QImage frame_;
};
