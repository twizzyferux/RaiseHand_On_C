#pragma once

#include "core/AuthService.hpp"
#include "core/ChatService.hpp"
#include "core/CallService.hpp"
#include "core/GalleryService.hpp"
#include "core/PrefsStore.hpp"
#include "core/Session.hpp"
#include "models/ChatListModel.hpp"
#include "models/GroupListModel.hpp"
#include "models/MessageListModel.hpp"

#include <QObject>
#include <QPointer>
#include <QString>
#include <QVariantList>

class Database;
class QQuickWindow;
class QTimer;
class RemoteApi;
class SoundFx;
class NoticeBoard;

class Application : public QObject
{
    Q_OBJECT
    Q_PROPERTY(Session *session READ session CONSTANT)
    Q_PROPERTY(AuthService *auth READ auth CONSTANT)
    Q_PROPERTY(ChatService *chat READ chat CONSTANT)
    Q_PROPERTY(CallService *call READ call CONSTANT)
    Q_PROPERTY(GalleryService *gallery READ gallery CONSTANT)
    Q_PROPERTY(PrefsStore *prefs READ prefs CONSTANT)
    Q_PROPERTY(ChatListModel *chats READ chats CONSTANT)
    Q_PROPERTY(MessageListModel *messages READ messages CONSTANT)
    Q_PROPERTY(GroupListModel *groups READ groups CONSTANT)
    Q_PROPERTY(bool ready READ ready NOTIFY readyChanged)
    Q_PROPERTY(QString fontFamily READ fontFamily CONSTANT)
    Q_PROPERTY(int activeFps READ activeFps NOTIFY presentationChanged)
    Q_PROPERTY(bool online READ online NOTIFY onlineChanged)

public:
    explicit Application(QObject *parent = nullptr);
    ~Application() override;

    bool initialize();
    void setFontFamily(const QString &family) { fontFamily_ = family; }
    void setMainWindow(QQuickWindow *window);

    Session *session() const { return session_; }
    AuthService *auth() const { return auth_; }
    ChatService *chat() const { return chat_; }
    CallService *call() const { return call_; }
    GalleryService *gallery() const { return gallery_; }
    PrefsStore *prefs() const { return prefs_; }
    ChatListModel *chats() const { return chats_; }
    MessageListModel *messages() const { return messages_; }
    GroupListModel *groups() const { return groups_; }
    bool ready() const { return ready_; }
    QString fontFamily() const { return fontFamily_; }
    int activeFps() const { return activeFps_; }
    bool online() const { return online_; }

    Q_INVOKABLE QString previewIncomingSound();
    Q_INVOKABLE void playOutgoingSound();
    Q_INVOKABLE void applyPresentation();
    Q_INVOKABLE QVariantList listAppIcons() const;
    Q_INVOKABLE QString appIconPath(const QString &key) const;
    Q_INVOKABLE void setAppIcon(const QString &key);
    Q_INVOKABLE QString localFileUrl(const QString &path) const;
    Q_INVOKABLE void copyText(const QString &text);
    Q_INVOKABLE void logEvent(const QString &action);
    Q_INVOKABLE QString logTail(int lines = 200) const;
    Q_INVOKABLE void startSync();

    /** Вызвать до QGuiApplication: vsync/swapInterval под выбранную герцовку. */
    static void configureSurfaceFormatForFps(int fps);

signals:
    void readyChanged();
    void presentationChanged();
    void onlineChanged();

private:
    QString resolveIconsDir() const;
    QString logFilePath() const;
    void applyFrameRate();
    void watchNetwork();
    bool reachOnline() const;
    void applyWindowIcon();

    Database *db_ = nullptr;
    Session *session_ = nullptr;
    AuthService *auth_ = nullptr;
    RemoteApi *remote_ = nullptr;
    ChatService *chat_ = nullptr;
    CallService *call_ = nullptr;
    GalleryService *gallery_ = nullptr;
    PrefsStore *prefs_ = nullptr;
    ChatListModel *chats_ = nullptr;
    MessageListModel *messages_ = nullptr;
    GroupListModel *groups_ = nullptr;
    QPointer<QQuickWindow> window_;
    bool ready_ = false;
    int activeFps_ = 120;
    bool online_ = true;
    QString fontFamily_ = QStringLiteral("RaiseHand UI");
    QString iconsDir_;
    SoundFx *sounds_ = nullptr;
    NoticeBoard *notices_ = nullptr;
    QTimer *live_ = nullptr;
};
