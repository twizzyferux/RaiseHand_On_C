pragma Singleton
import QtQuick

QtObject {
    id: theme

    property var prefs: null

    property color primary: "#6A5AC8"
    property color primarySoft: "#E8E4F4"
    property color primaryText: "#FFFBFF"
    property color link: "#6A5AC8"
    property color bg: "#EFEBE6"
    property color surface: "#E6E1DA"
    property color card: "#FFFFFF"
    property color fieldBg: "#E2DDD6"
    property color ink: "#2E2A36"
    property color muted: "#564F62"
    property color hint: "#655E72"
    property color stroke: "#C8C2B8"
    property color bubbleIn: "#E8E4DE"
    property color bubbleOut: "#6A5AC8"
    property color timeIn: "#5C5670"
    property color timeOut: "#F3EEF8"
    property color divider: "#C8C2B8"
    property color badge: "#C46B8A"
    readonly property color danger: badge
    readonly property color stop: "#D92D3A"
    property color teacherTag: "#D8F5E4"
    property color teacherTagText: "#0B9858"
    property color navIdle: "#6E6878"
    property color dotOn: "#6A5AC8"
    property color dotOff: "#C4BED8"
    property color whiteGlass: "#FFFCFA"
    property color navGlass: "#F6F3EE"
    property color shadowSoft: "#332A2438"
    property color shadowPrimary: "#406A5AC8"
    property bool dark: false
    property real textScale: 1.0
    property bool reduceMotion: false
    property int fps: 120
    property bool showMsgTime: true
    property string appIconKey: "violet"
    property string iconStyle: ""

    readonly property int phoneWidth: 393
    readonly property int phoneHeight: 852
    readonly property int pagePadding: 24
    // Main подставляет реальные insets: клавиатура и, на Android, системные полосы
    property int safeTop: 12
    property int homePad: 28
    property int keyboardInset: 0
    readonly property int avatarSize: 60
    readonly property int radiusField: 28
    property int radiusBubble: 18
    readonly property int radiusCard: 22
    readonly property int radiusChip: 16
    property string fontFamily: "SF Pro Text"
    property string fontStyle: "Regular"
    readonly property int fontWeight: Font.Normal

    function sp(px) { return Math.round(px * textScale) }
    function wash(c, lightPaper) {
        var t = 0.84
        var pr = lightPaper ? 1.0 : 0.09
        var pg = lightPaper ? 1.0 : 0.086
        var pb = lightPaper ? 1.0 : 0.114
        return Qt.rgba(c.r + (pr - c.r) * t, c.g + (pg - c.g) * t, c.b + (pb - c.b) * t, 1)
    }
    function anim(ms) {
        if (reduceMotion)
            return 0
        if (fps <= 60)
            return Math.round(ms * 1.2)
        return ms
    }

    // 12 пар как core/gradients.py (6 kit + 6 light)
    readonly property var bubbleColors: ["#4F97F3", "#EF756A", "#0EC874", "#F57A28", "#EC679D", "#836EF4"]
    readonly property var avatarTops: [
        "#4F97F3", "#EF756A", "#0EC874", "#F57A28", "#EC679D", "#836EF4",
        "#8BB6F7", "#F49E96", "#4AD89B", "#F8A06A", "#F294BB", "#A89AF7"
    ]
    readonly property var avatarBottoms: [
        "#1F7BF0", "#EA4B3C", "#0B9858", "#E0600A", "#E63A80", "#5B3FF0",
        "#5C9CF3", "#EF7A6E", "#48B882", "#E8884B", "#EC6A9D", "#8470F3"
    ]

    function avatarIndex(seed) {
        var key = String(seed || "")
        var h = 0
        for (var i = 0; i < key.length; ++i)
            h = ((h * 33) + key.charCodeAt(i)) >>> 0
        return h % avatarTops.length
    }
    function avatarTop(seed) { return avatarTops[avatarIndex(seed)] }
    function avatarBottom(seed) { return avatarBottoms[avatarIndex(seed)] }

    function spriteName(name) {
        var map = {
            "mute": "bell-off",
            "back": "arrow-left",
            "more": "more-h",
            "attach": "paperclip",
            "speaker": "volume",
            "chats": "chat-dots",
            "settings": "gear",
            "profile": "user",
            "favorites": "bookmark-filled",
            "appearance": "palette",
            "notifications": "bell",
            "privacy": "shield",
            "blacklist": "block",
            "data": "database",
            "language": "globe",
            "password": "key",
            "tips": "lightbulb",
            "help": "help-circle",
            "faq": "chat-text",
            "logs": "document-text",
            "logout": "logout"
        }
        return map[name] || name
    }
    function kit(name, variant) {
        var style = dark ? "duo-dark" : "duo-light"
        if (variant === "onaccent")
            style = "duo-white"
        else if (variant === "idle")
            style = dark ? "mono-gray-dark" : "mono-gray-light"
        else if (variant === "active")
            style = dark ? "mono-violet-dark" : "mono-violet-light"
        return "qrc:/sprites/" + style + "/" + spriteName(name) + ".png"
    }
    function icon(name, onAccent) {
        if (onAccent)
            return kit(name, "onaccent")
        if (name === "search" || name === "chats" || name === "groups" || name === "settings")
            return kit(name, "idle")
        return kit(name, "")
    }
    function settingsIcon(name) {
        return kit(name, "")
    }
    function buttonSprite(kind) {
        return "qrc:/assets/buttons/btn_" + kind + ".png"
    }
    function roleTitle(role) {
        if (role === "admin")
            return "Админ"
        if (role === "teacher")
            return "Учитель"
        return "Ученик"
    }

    readonly property string logo: "qrc:/assets/branding/logo.png"
    readonly property string wordmark: "qrc:/assets/branding/wordmark.png"
    readonly property string wordmarkHi: "qrc:/assets/branding/wordmark-hi.png"
    readonly property string bubblesArt: "qrc:/assets/raisehand/bubbles.png"
    readonly property string appIcon: "qrc:/assets/branding/appicon.png"

    function bindPrefs(p) {
        prefs = p
        syncFromPrefs()
        if (p && p.changed)
            p.changed.connect(syncFromPrefs)
    }

    function syncFromPrefs() {
        if (!prefs)
            return
        dark = !!prefs.getBool("dark")
        reduceMotion = !!prefs.getBool("reduce_motion")
        showMsgTime = prefs.getBool("show_msg_time") !== false
        textScale = Math.min(1.3, Math.max(0.85, Number(prefs.textScale) || 1.0))
        fps = Number(prefs.fps) >= 120 ? 120 : 60
        appIconKey = prefs.getString("app_icon") || "violet"
        iconStyle = prefs.getString("icon_style") || ""

        var accent = prefs.accentColor || "#6A5AC8"
        primary = accent
        link = accent
        dotOn = accent
        primarySoft = wash(primary, !dark)
        shadowPrimary = Qt.rgba(primary.r, primary.g, primary.b, 0.25)
        bubbleOut = prefs.bubbleColor || accent

        var corners = prefs.bubbleCorners || "rounded"
        if (corners === "sharp")
            radiusBubble = 8
        else if (corners === "super")
            radiusBubble = 24
        else
            radiusBubble = 18

        if (dark) {
            bg = "#0F0E14"
            surface = "#17161D"
            card = "#1E1C26"
            fieldBg = "#2A2833"
            ink = "#F0ECF7"
            muted = "#A69EB8"
            hint = "#7E778F"
            stroke = "#3A3745"
            bubbleIn = "#2A2834"
            timeIn = "#8A8496"
            timeOut = "#E4DFF0"
            divider = "#2E2C38"
            whiteGlass = "#24222C"
            navGlass = "#17161D"
            navIdle = "#9A94A8"
            teacherTag = "#1A3A2A"
            teacherTagText = "#3DDB8A"
            shadowSoft = "#66000000"
            badge = "#D4789A"
        } else {
            bg = "#EFEBE6"
            surface = "#E6E1DA"
            card = "#FFFFFF"
            fieldBg = "#E2DDD6"
            ink = "#2E2A36"
            muted = "#6E6878"
            hint = "#8F8998"
            stroke = "#C8C2B8"
            bubbleIn = "#E8E4DE"
            timeIn = "#8A8496"
            timeOut = "#F3EEF8"
            divider = "#C8C2B8"
            whiteGlass = "#FFFCFA"
            navGlass = "#F6F3EE"
            navIdle = "#6E6878"
            teacherTag = "#D8F5E4"
            teacherTagText = "#0B9858"
            shadowSoft = "#332A2438"
            badge = "#C46B8A"
        }
    }
}
