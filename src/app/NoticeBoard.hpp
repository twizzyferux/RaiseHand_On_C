#pragma once

#include <QObject>
#include <QPixmap>
#include <QString>

class QQuickWindow;
class QRasterWindow;

class NoticeBoard : public QObject
{
    Q_OBJECT
public:
    explicit NoticeBoard(QObject *parent = nullptr);

    void setWindow(QQuickWindow *window);
    void push(const QString &name, const QString &body);
    void clearBadge();

private:
    void showDesktop(const QString &name, const QString &body, const QPixmap &avatar);
    void showAndroid(const QString &name, const QString &body, const QPixmap &avatar);
    void paintBadge(int count);
    QPixmap avatarFor(const QString &name) const;

    QQuickWindow *window_ = nullptr;
    QRasterWindow *toast_ = nullptr;
    int unread_ = 0;
};
