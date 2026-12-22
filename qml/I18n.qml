pragma Singleton
import QtQuick

QtObject {
    id: i18n
    property string language: "ru"

    function bindPrefs(p) {
        if (!p)
            return
        language = p.language || "ru"
        if (p.changed)
            p.changed.connect(function () { language = p.language || "ru" })
    }

    readonly property var packs: ({
        "ru": {
            "search": "Поиск", "chats": "Чаты", "groups": "Группы", "settings": "Настройки",
            "profile": "Мой профиль", "favorites": "Избранное", "appearance": "Оформление",
            "notifications": "Уведомления и звуки", "privacy": "Конфиденциальность",
            "blacklist": "Чёрный список", "data": "Данные и память", "language": "Язык",
            "password": "Пароль", "tips": "Возможности", "help": "Помощь", "faq": "Вопросы", "logs": "Журнал",
            "logout": "Выйти",
            "lang_title": "Язык", "lang_head": "Язык интерфейса",
            "lang_hint": "Меняются меню, вкладки, оформление и конфиденциальность.",
            "lang_current": "Сейчас"
        },
        "en": {
            "search": "Search", "chats": "Chats", "groups": "Groups", "settings": "Settings",
            "profile": "My profile", "favorites": "Favorites", "appearance": "Appearance",
            "notifications": "Notifications & sounds", "privacy": "Privacy",
            "blacklist": "Blacklist", "data": "Data & storage", "language": "Language",
            "password": "Password", "tips": "Features", "help": "Help", "faq": "FAQ", "logs": "Logs",
            "logout": "Log out",
            "lang_title": "Language", "lang_head": "App language",
            "lang_hint": "Menu, tabs, appearance and privacy follow this language.",
            "lang_current": "Current"
        },
        "kk": {
            "search": "Іздеу", "chats": "Чаттар", "groups": "Топтар", "settings": "Баптаулар",
            "profile": "Менің профилім", "favorites": "Таңдаулы", "appearance": "Безендіру",
            "notifications": "Хабарламалар мен дыбыс", "privacy": "Құпиялылық",
            "blacklist": "Қара тізім", "data": "Деректер мен жад", "language": "Тіл",
            "password": "Құпиясөз", "tips": "Мүмкіндіктер", "help": "Көмек", "faq": "Сұрақтар", "logs": "Журнал",
            "logout": "Шығу",
            "lang_title": "Тіл", "lang_head": "Интерфейс тілі",
            "lang_hint": "Мәзір, қойындылар, безендіру және құпиялылық осы тілде.",
            "lang_current": "Қазір"
        },
        "be": {
            "search": "Пошук", "chats": "Чаты", "groups": "Групы", "settings": "Налады",
            "profile": "Мой профіль", "favorites": "Абранае", "appearance": "Афармленне",
            "notifications": "Апавяшчэнні і гукі", "privacy": "Канфідэнцыяльнасць",
            "blacklist": "Чорны спіс", "data": "Даныя і памяць", "language": "Мова",
            "password": "Пароль", "tips": "Магчымасці", "help": "Дапамога", "faq": "Пытанні", "logs": "Журнал",
            "logout": "Выйсці",
            "lang_title": "Мова", "lang_head": "Мова інтэрфейсу",
            "lang_hint": "Мяняюцца меню, укладкі, афармленне і канфідэнцыяльнасць.",
            "lang_current": "Зараз"
        },
        "uk": {
            "search": "Пошук", "chats": "Чати", "groups": "Групи", "settings": "Налаштування",
            "profile": "Мій профіль", "favorites": "Обране", "appearance": "Оформлення",
            "notifications": "Сповіщення та звуки", "privacy": "Конфіденційність",
            "blacklist": "Чорний список", "data": "Дані та пам’ять", "language": "Мова",
            "password": "Пароль", "tips": "Можливості", "help": "Допомога", "faq": "Питання", "logs": "Журнал",
            "logout": "Вийти",
            "lang_title": "Мова", "lang_head": "Мова інтерфейсу",
            "lang_hint": "Міняються меню, вкладки, оформлення і конфіденційність.",
            "lang_current": "Зараз"
        },
        "de": {
            "search": "Suche", "chats": "Chats", "groups": "Gruppen", "settings": "Einstellungen",
            "profile": "Mein Profil", "favorites": "Favoriten", "appearance": "Darstellung",
            "notifications": "Mitteilungen & Töne", "privacy": "Datenschutz",
            "blacklist": "Sperrliste", "data": "Daten & Speicher", "language": "Sprache",
            "password": "Passwort", "tips": "Funktionen", "help": "Hilfe", "faq": "Fragen", "logs": "Protokoll",
            "logout": "Abmelden",
            "lang_title": "Sprache", "lang_head": "Sprache der App",
            "lang_hint": "Menü, Tabs, Darstellung und Datenschutz folgen dieser Sprache.",
            "lang_current": "Aktiv"
        },
        "fr": {
            "search": "Recherche", "chats": "Discussions", "groups": "Groupes", "settings": "Réglages",
            "profile": "Mon profil", "favorites": "Favoris", "appearance": "Apparence",
            "notifications": "Notifications et sons", "privacy": "Confidentialité",
            "blacklist": "Liste noire", "data": "Données et stockage", "language": "Langue",
            "password": "Mot de passe", "tips": "Fonctions", "help": "Aide", "faq": "Questions", "logs": "Journal",
            "logout": "Déconnexion",
            "lang_title": "Langue", "lang_head": "Langue de l’interface",
            "lang_hint": "Le menu, les onglets, l’apparence et la confidentialité suivent cette langue.",
            "lang_current": "Actuelle"
        },
        "es": {
            "search": "Buscar", "chats": "Chats", "groups": "Grupos", "settings": "Ajustes",
            "profile": "Mi perfil", "favorites": "Favoritos", "appearance": "Apariencia",
            "notifications": "Avisos y sonidos", "privacy": "Privacidad",
            "blacklist": "Lista negra", "data": "Datos y almacenamiento", "language": "Idioma",
            "password": "Contraseña", "tips": "Funciones", "help": "Ayuda", "faq": "Preguntas", "logs": "Registro",
            "logout": "Salir",
            "lang_title": "Idioma", "lang_head": "Idioma de la app",
            "lang_hint": "El menú, las pestañas, el aspecto y la privacidad siguen este idioma.",
            "lang_current": "Actual"
        },
        "zh": {
            "search": "搜索", "chats": "聊天", "groups": "群组", "settings": "设置",
            "profile": "我的资料", "favorites": "收藏", "appearance": "外观",
            "notifications": "通知和声音", "privacy": "隐私",
            "blacklist": "黑名单", "data": "数据与存储", "language": "语言",
            "password": "密码", "tips": "功能", "help": "帮助", "faq": "问题", "logs": "日志",
            "logout": "退出",
            "lang_title": "语言", "lang_head": "界面语言",
            "lang_hint": "菜单、标签、外观和隐私会随这个语言切换。",
            "lang_current": "当前"
        },
        "tr": {
            "search": "Ara", "chats": "Sohbetler", "groups": "Gruplar", "settings": "Ayarlar",
            "profile": "Profilim", "favorites": "Favoriler", "appearance": "Görünüm",
            "notifications": "Bildirimler ve sesler", "privacy": "Gizlilik",
            "blacklist": "Kara liste", "data": "Veri ve depolama", "language": "Dil",
            "password": "Parola", "tips": "Özellikler", "help": "Yardım", "faq": "Sorular", "logs": "Günlük",
            "logout": "Çıkış",
            "lang_title": "Dil", "lang_head": "Uygulama dili",
            "lang_hint": "Menü, sekmeler, görünüm ve gizlilik bu dili izler.",
            "lang_current": "Şu an"
        }
    })

    readonly property var inner: ({
        "ru": {
            "appear_color": "Предпочтительный цвет",
            "appear_hint": "Меняет кнопки, акценты, навбар и общий тон.",
            "priv_contact": "Скрыть номер / email",
            "priv_seen": "Скрыть «был(а)»",
            "priv_avatar": "Скрыть аватар",
            "priv_groups": "Скрыть общие группы",
            "priv_search": "Скрыть себя в поиске",
            "priv_who": "Кто может писать",
            "priv_read": "Отправлять прочтения",
            "priv_typing": "Показывать «печатает…»"
        },
        "en": {
            "appear_color": "Preferred color",
            "appear_hint": "Changes buttons, accents, the tab bar and the overall tone.",
            "priv_contact": "Hide phone / email",
            "priv_seen": "Hide last seen",
            "priv_avatar": "Hide avatar",
            "priv_groups": "Hide shared groups",
            "priv_search": "Hide me from search",
            "priv_who": "Who can message me",
            "priv_read": "Send read receipts",
            "priv_typing": "Show typing"
        },
        "de": {
            "appear_color": "Bevorzugte Farbe",
            "appear_hint": "Ändert Schaltflächen, Akzente, die Leiste und den Ton.",
            "priv_contact": "Telefon / E-Mail verbergen",
            "priv_seen": "Zuletzt online verbergen",
            "priv_avatar": "Avatar verbergen",
            "priv_groups": "Gemeinsame Gruppen verbergen",
            "priv_search": "Mich in der Suche verbergen",
            "priv_who": "Wer schreiben darf",
            "priv_read": "Lesebestätigungen senden",
            "priv_typing": "„Schreibt…“ anzeigen"
        },
        "fr": {
            "appear_color": "Couleur préférée",
            "appear_hint": "Change les boutons, les accents, la barre et le ton.",
            "priv_contact": "Masquer téléphone / e-mail",
            "priv_seen": "Masquer la dernière connexion",
            "priv_avatar": "Masquer l’avatar",
            "priv_groups": "Masquer les groupes communs",
            "priv_search": "Me masquer dans la recherche",
            "priv_who": "Qui peut écrire",
            "priv_read": "Envoyer les accusés de lecture",
            "priv_typing": "Afficher « écrit… »"
        },
        "es": {
            "appear_color": "Color preferido",
            "appear_hint": "Cambia botones, acentos, la barra y el tono.",
            "priv_contact": "Ocultar teléfono / correo",
            "priv_seen": "Ocultar última conexión",
            "priv_avatar": "Ocultar avatar",
            "priv_groups": "Ocultar grupos en común",
            "priv_search": "Ocultarme en la búsqueda",
            "priv_who": "Quién puede escribir",
            "priv_read": "Enviar confirmaciones de lectura",
            "priv_typing": "Mostrar «escribiendo…»"
        },
        "uk": {
            "appear_color": "Бажаний колір",
            "appear_hint": "Змінює кнопки, акценти, панель і загальний тон.",
            "priv_contact": "Сховати номер / email",
            "priv_seen": "Сховати час у мережі",
            "priv_avatar": "Сховати аватар",
            "priv_groups": "Сховати спільні групи",
            "priv_search": "Сховати себе в пошуку",
            "priv_who": "Хто може писати",
            "priv_read": "Надсилати прочитання",
            "priv_typing": "Показувати «друкує…»"
        },
        "be": {
            "appear_color": "Пераважны колер",
            "appear_hint": "Мяняе кнопкі, акцэнты, панэль і агульны тон.",
            "priv_contact": "Схаваць нумар / email",
            "priv_seen": "Схаваць час у сетцы",
            "priv_avatar": "Схаваць аватар",
            "priv_groups": "Схаваць агульныя групы",
            "priv_search": "Схаваць сябе ў пошуку",
            "priv_who": "Хто можа пісаць",
            "priv_read": "Адпраўляць прачытанні",
            "priv_typing": "Паказваць «піша…»"
        },
        "kk": {
            "appear_color": "Таңдаулы түс",
            "appear_hint": "Батырмаларды, акценттерді, панельді және жалпы реңкті өзгертеді.",
            "priv_contact": "Нөмір / email жасыру",
            "priv_seen": "Желідегі уақытты жасыру",
            "priv_avatar": "Аватарды жасыру",
            "priv_groups": "Ортақ топтарды жасыру",
            "priv_search": "Іздеуден жасыру",
            "priv_who": "Кім жаза алады",
            "priv_read": "Оқылғанын жіберу",
            "priv_typing": "«Жазып жатыр» көрсету"
        },
        "zh": {
            "appear_color": "首选颜色",
            "appear_hint": "会改变按钮、强调色、导航栏和整体色调。",
            "priv_contact": "隐藏电话 / 邮箱",
            "priv_seen": "隐藏在线时间",
            "priv_avatar": "隐藏头像",
            "priv_groups": "隐藏共同群组",
            "priv_search": "在搜索中隐藏自己",
            "priv_who": "谁可以发消息",
            "priv_read": "发送已读回执",
            "priv_typing": "显示「正在输入」"
        },
        "tr": {
            "appear_color": "Tercih edilen renk",
            "appear_hint": "Düğmeleri, vurguları, çubuğu ve genel tonu değiştirir.",
            "priv_contact": "Telefon / e-postayı gizle",
            "priv_seen": "Son görülmeyi gizle",
            "priv_avatar": "Avatarı gizle",
            "priv_groups": "Ortak grupları gizle",
            "priv_search": "Beni aramada gizle",
            "priv_who": "Kim yazabilir",
            "priv_read": "Okundu bilgisi gönder",
            "priv_typing": "«Yazıyor» göster"
        }
    })

    readonly property var chrome: ({
        "ru": {
            "folder_all": "Все чаты", "folder_personal": "Личные", "folder_unread": "Непрочитанные",
            "empty_chats": "Пока нет диалогов", "empty_personal": "Нет личных чатов", "empty_unread": "Нет непрочитанных",
            "reg_body": "Почта или телефон — это имя для входа. Письмо и SMS не отправляются, код появится на этом экране.",
            "reg_contact": "Почта или телефон", "reg_show_code": "Показать код", "reg_code": "Код на этом экране",
            "reg_note": "Код хранится только здесь и действует 15 минут.",
            "menu_profile": "Профиль", "menu_search": "Поиск в чате",
            "call_event": "Проверка микрофона на этом устройстве", "composer_hint": "Сообщение"
        },
        "en": {
            "folder_all": "All chats", "folder_personal": "Direct", "folder_unread": "Unread",
            "empty_chats": "No chats yet", "empty_personal": "No direct chats", "empty_unread": "No unread chats",
            "reg_body": "Email or phone is the sign-in name. Nothing is sent. The code appears on this screen.",
            "reg_contact": "Email or phone", "reg_show_code": "Show code", "reg_code": "Code on this screen",
            "reg_note": "The code stays on this device for 15 minutes.",
            "menu_profile": "Profile", "menu_search": "Search in chat",
            "call_event": "Mic check on this device", "composer_hint": "Message"
        },
        "kk": {
            "folder_all": "Барлық чат", "folder_personal": "Жеке", "folder_unread": "Оқылмаған",
            "empty_chats": "Әзірге диалог жоқ", "empty_personal": "Жеке чат жоқ", "empty_unread": "Оқылмаған жоқ",
            "reg_body": "Пошта немесе телефон — кіру аты. Хат пен SMS кетпейді, код осы экранда шығады.",
            "reg_contact": "Пошта немесе телефон", "reg_show_code": "Кодты көрсету", "reg_code": "Код осы экранда",
            "reg_note": "Код тек осы құрылғыда, 15 минут.",
            "menu_profile": "Профиль", "menu_search": "Чаттан іздеу",
            "call_event": "Осы құрылғыдағы микрофон тексеруі", "composer_hint": "Хабар"
        },
        "be": {
            "folder_all": "Усе чаты", "folder_personal": "Асабістыя", "folder_unread": "Непрачытаныя",
            "empty_chats": "Пакуль няма дыялогаў", "empty_personal": "Няма асабістых чатаў", "empty_unread": "Няма непрачытаных",
            "reg_body": "Пошта ці тэлефон — імя для ўваходу. Ліст і SMS не адпраўляюцца, код з’явіцца на гэтым экране.",
            "reg_contact": "Пошта ці тэлефон", "reg_show_code": "Паказаць код", "reg_code": "Код на гэтым экране",
            "reg_note": "Код захоўваецца толькі тут і дзейнічае 15 хвілін.",
            "menu_profile": "Профіль", "menu_search": "Пошук у чаце",
            "call_event": "Праверка мікрафона на гэтай прыладзе", "composer_hint": "Паведамленне"
        },
        "uk": {
            "folder_all": "Усі чати", "folder_personal": "Особисті", "folder_unread": "Непрочитані",
            "empty_chats": "Поки немає діалогів", "empty_personal": "Немає особистих чатів", "empty_unread": "Немає непрочитаних",
            "reg_body": "Пошта або телефон — це ім’я для входу. Лист і SMS не надсилаються, код з’явиться на цьому екрані.",
            "reg_contact": "Пошта або телефон", "reg_show_code": "Показати код", "reg_code": "Код на цьому екрані",
            "reg_note": "Код зберігається лише тут і діє 15 хвилин.",
            "menu_profile": "Профіль", "menu_search": "Пошук у чаті",
            "call_event": "Перевірка мікрофона на цьому пристрої", "composer_hint": "Повідомлення"
        },
        "de": {
            "folder_all": "Alle Chats", "folder_personal": "Direkt", "folder_unread": "Ungelesen",
            "empty_chats": "Noch keine Chats", "empty_personal": "Keine Direktchats", "empty_unread": "Nichts ungelesen",
            "reg_body": "E-Mail oder Telefon ist der Anmeldename. Es wird nichts verschickt. Der Code erscheint auf diesem Bildschirm.",
            "reg_contact": "E-Mail oder Telefon", "reg_show_code": "Code zeigen", "reg_code": "Code auf diesem Bildschirm",
            "reg_note": "Der Code bleibt 15 Minuten auf diesem Gerät.",
            "menu_profile": "Profil", "menu_search": "Im Chat suchen",
            "call_event": "Mikrofonprüfung auf diesem Gerät", "composer_hint": "Nachricht"
        },
        "fr": {
            "folder_all": "Toutes", "folder_personal": "Directs", "folder_unread": "Non lus",
            "empty_chats": "Pas encore de discussion", "empty_personal": "Pas de discussion directe", "empty_unread": "Rien de non lu",
            "reg_body": "L’e-mail ou le téléphone est le nom de connexion. Rien n’est envoyé. Le code s’affiche ici.",
            "reg_contact": "E-mail ou téléphone", "reg_show_code": "Afficher le code", "reg_code": "Code sur cet écran",
            "reg_note": "Le code reste sur cet appareil pendant 15 minutes.",
            "menu_profile": "Profil", "menu_search": "Chercher dans le chat",
            "call_event": "Vérification du micro sur cet appareil", "composer_hint": "Message"
        },
        "es": {
            "folder_all": "Todos", "folder_personal": "Directos", "folder_unread": "No leídos",
            "empty_chats": "Aún no hay chats", "empty_personal": "No hay chats directos", "empty_unread": "No hay chats sin leer",
            "reg_body": "El correo o el teléfono es el nombre de acceso. No se envía nada. El código sale en esta pantalla.",
            "reg_contact": "Correo o teléfono", "reg_show_code": "Mostrar código", "reg_code": "Código en esta pantalla",
            "reg_note": "El código se queda en este dispositivo 15 minutos.",
            "menu_profile": "Perfil", "menu_search": "Buscar en el chat",
            "call_event": "Prueba del micrófono en este dispositivo", "composer_hint": "Mensaje"
        },
        "zh": {
            "folder_all": "全部聊天", "folder_personal": "私聊", "folder_unread": "未读",
            "empty_chats": "还没有对话", "empty_personal": "没有私聊", "empty_unread": "没有未读",
            "reg_body": "邮箱或电话是登录名。不会发送邮件或短信，验证码出现在这个屏幕上。",
            "reg_contact": "邮箱或电话", "reg_show_code": "显示验证码", "reg_code": "本屏验证码",
            "reg_note": "验证码只留在这台设备上，15 分钟有效。",
            "menu_profile": "资料", "menu_search": "在聊天中搜索",
            "call_event": "在这台设备上检查麦克风", "composer_hint": "消息"
        },
        "tr": {
            "folder_all": "Tüm sohbetler", "folder_personal": "Kişisel", "folder_unread": "Okunmamış",
            "empty_chats": "Henüz sohbet yok", "empty_personal": "Kişisel sohbet yok", "empty_unread": "Okunmamış yok",
            "reg_body": "E-posta veya telefon giriş adıdır. Mektup ve SMS gitmez, kod bu ekranda görünür.",
            "reg_contact": "E-posta veya telefon", "reg_show_code": "Kodu göster", "reg_code": "Kod bu ekranda",
            "reg_note": "Kod yalnızca bu cihazda 15 dakika durur.",
            "menu_profile": "Profil", "menu_search": "Sohbette ara",
            "call_event": "Bu cihazda mikrofon kontrolü", "composer_hint": "Mesaj"
        }
    })

    function t(key) {
        const pack = packs[language] || packs.ru
        if (pack[key])
            return pack[key]
        const inn = inner[language] || inner.ru
        if (inn && inn[key])
            return inn[key]
        const ch = chrome[language] || chrome.ru
        if (ch && ch[key])
            return ch[key]
        return (packs.ru && packs.ru[key]) || (inner.ru && inner.ru[key]) || (chrome.ru && chrome.ru[key]) || key
    }
}
