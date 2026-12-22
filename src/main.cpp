#include "app/Application.hpp"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFont>
#include <QFontDatabase>
#include <QGuiApplication>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLibraryInfo>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QStandardPaths>
#include <QStringList>
#include <QTextStream>

#ifdef Q_OS_WIN
#include <windows.h>
#include <dwmapi.h>
#ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#endif
#ifndef DWMWCP_ROUND
#define DWMWCP_ROUND 2
#endif
#endif

static QFile g_logFile;

static void fileMessageHandler(QtMsgType type, const QMessageLogContext &ctx, const QString &msg)
{
    if (type == QtDebugMsg)
        return;
    if (!g_logFile.isOpen())
        return;
    QTextStream ts(&g_logFile);
    ts << msg;
    if (ctx.file)
        ts << " (" << ctx.file << ':' << ctx.line << ')';
    ts << '\n';
    ts.flush();
}

static int peekSavedFps()
{
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QFile f(dir + QStringLiteral("/prefs.json"));
    if (!f.open(QIODevice::ReadOnly))
        return 120;
    const auto doc = QJsonDocument::fromJson(f.readAll());
    if (!doc.isObject())
        return 120;
    const QJsonValue v = doc.object().value(QStringLiteral("fps"));
    const int fps = v.isString() ? v.toString().toInt() : v.toInt(120);
    return fps >= 120 ? 120 : 60;
}

int main(int argc, char *argv[])
{
    QCoreApplication::setOrganizationName(QStringLiteral("RaiseHand"));
    QCoreApplication::setOrganizationDomain(QStringLiteral("raisehand.local"));
    QCoreApplication::setApplicationName(QStringLiteral("RaiseHand"));

    const int bootFps = peekSavedFps();
    Application::configureSurfaceFormatForFps(bootFps);

    QGuiApplication app(argc, argv);
    app.setApplicationVersion(QStringLiteral("0.1.0"));

    const QString logPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
                            + QStringLiteral("/startup.log");
    QDir().mkpath(QFileInfo(logPath).absolutePath());
    g_logFile.setFileName(logPath);
    g_logFile.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text);
    qInstallMessageHandler(fileMessageHandler);
    qInfo() << "log" << logPath << "bootFps" << bootFps;

    QQuickStyle::setStyle(QStringLiteral("Basic"));

    const QStringList fontFiles = {
        QStringLiteral(":/assets/fonts/bundled/RaiseHandUI-Regular.otf"),
        QStringLiteral(":/assets/fonts/bundled/RaiseHandUI-Medium.otf"),
        QStringLiteral(":/assets/fonts/bundled/RaiseHandUI-Semibold.otf"),
        QStringLiteral(":/assets/fonts/bundled/RaiseHandUI-Bold.otf"),
    };
    QString fontFamily = QStringLiteral("RaiseHand UI");
    for (const QString &path : fontFiles) {
        const int id = QFontDatabase::addApplicationFont(path);
        if (id < 0) {
            qWarning("font load failed: %s", qPrintable(path));
            continue;
        }
        const QStringList families = QFontDatabase::applicationFontFamilies(id);
        if (!families.isEmpty())
            fontFamily = families.first();
        qInfo() << "font loaded" << path << "->" << families
                << "styles" << QFontDatabase().styles(fontFamily);
    }
    if (QFontDatabase::families().contains(QStringLiteral("SF Pro Text"))) {
        fontFamily = QStringLiteral("SF Pro Text");
        qInfo() << "font family" << fontFamily
                << "styles" << QFontDatabase().styles(fontFamily);
    }

    QFont appFont = QFontDatabase().font(fontFamily, QStringLiteral("Regular"), -1);
    if (appFont.family().isEmpty())
        appFont = QFont(fontFamily);
    appFont.setStyle(QFont::StyleNormal);
    appFont.setItalic(false);
    appFont.setBold(false);
    appFont.setWeight(QFont::Normal);
    appFont.setStyleStrategy(static_cast<QFont::StyleStrategy>(
        QFont::PreferAntialias | QFont::NoFontMerging | QFont::PreferMatch));
    app.setFont(appFont);

    Application application;
    application.setFontFamily(fontFamily);
    if (!application.initialize()) {
        qCritical("Failed to open database");
        return 1;
    }

    QQmlApplicationEngine engine;
    engine.addImportPath(QLibraryInfo::path(QLibraryInfo::QmlImportsPath));
    engine.rootContext()->setContextProperty(QStringLiteral("App"), &application);
#ifdef RAISEHAND_PC
    engine.rootContext()->setContextProperty(QStringLiteral("PcBuild"), QVariant(true));
#else
    engine.rootContext()->setContextProperty(QStringLiteral("PcBuild"), QVariant(false));
#endif

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::warnings,
        &app,
        [](const QList<QQmlError> &warnings) {
            for (const QQmlError &e : warnings)
                qCritical() << e.toString();
        });

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    engine.loadFromModule(QStringLiteral("RaiseHand"), QStringLiteral("Main"));
    if (engine.rootObjects().isEmpty()) {
        qCritical("Failed to load QML module RaiseHand/Main");
        return 1;
    }

    if (auto *win = qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst())) {
        application.setMainWindow(win);
        qInfo() << "main window ready, targetFps" << application.activeFps();

#ifdef Q_OS_WIN
        // Скруглённые углы окна на Windows 11
        if (HWND hwnd = reinterpret_cast<HWND>(win->winId())) {
            const int pref = DWMWCP_ROUND;
            DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &pref, sizeof(pref));
        }
#endif
    } else {
        qWarning("root object is not QQuickWindow");
    }

    qInfo("QML loaded, entering event loop");
    return app.exec();
}
