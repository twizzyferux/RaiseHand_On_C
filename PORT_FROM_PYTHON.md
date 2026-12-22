# Порт Python → Qt/C++

Источник: `core/` + `flet_app/` (Flet-прототип). Клиент: `raisehand_qt/`.

## Архитектура Python (важно)

| Слой | Где | Что в Flet UI |
|------|-----|----------------|
| SQLite | `core/chat.py`, `core/auth.py` | Рег / логин / поиск → `add_contact` |
| In-memory demo | `flet_app/chat_data.py` | Список чатов, группы, pin/mute, favorites |

В Python `core/chat.py` (`send_message`, `get_dialog`, `chat_list`) **есть, но не подключён** к экрану чата. Qt уже идёт по пути **B**: UI ↔ `ChatService` ↔ SQLite (продуктовая персистентность). Группы в Qt — SQLite `groups_` / `group_members` / `group_messages` (в Python групп в БД не было).

## Уже перенесено (MVP)

| Python | C++ / QML |
|--------|-----------|
| `core/database.py` users/contacts/messages/chats (+ миграции полей) | `src/db/Database.*` + groups_ |
| `core/auth.py` login / register (имя+пароль) / search / add contact | `src/core/AuthService.*` |
| `core/security.py` PBKDF2-SHA256 | `src/core/Password.hpp` |
| `core/chat.py` DM send/list/pin/unread | `src/core/ChatService.*` |
| `flet_app/chat_data` favorites + groups mock | peer `-1`, SQLite groups_ |
| welcome / login / reg student+teacher full | `qml/Welcome`, `Login`, `RegName`…`RegDone`, `RegWork`, `RegProof` |
| `classes` demo `A12B34`, `registration_codes`, `teacher_proofs` | `Database` + `AuthService` verify/proof |
| home tabs search/chats/groups/settings | `qml/Home` + pages |
| theme light + kit sprites | `qml/Theme` + `assets/` |

## Следующие тиры (по зависимостям)

### Ближайшие (паритет продукта) — статус

1. **Вложения** — ✅ DM фото/PDF
2. **Session** — ✅ `session.json` + inactivity months
3. **Настройки** — ✅ подстраницы (профиль/пароль/оформление/privacy/уведомления/…)
4. **i18n** — ✅ каркас `I18n.qml` + язык в prefs
5. **Аватары** — ✅ 12 градиентов как `gradients.py`
6. **Схема БД** — частично (reports в prefs; schools/roles позже)
7. **Privacy / blacklist** — ✅ prefs maps + фильтр поиска + блок в чате
8. **New chat FAB** — ✅ `NewChatPage` + история поиска
9. **Тема** — ✅ `Theme.bindPrefs` (dark / accent / bubble corners)

Уже в этом тире: reply/edit/delete, группы+вопросы (ранги), PrefsStore,
mute/report, session.json, вложения фото/PDF в DM.

### Отложено

Push snackbar, Discord bot, admin, questions plaque, AI similarity, offline outbox, sounds, net watcher, ORM/SQLAlchemy, WASM / Android / iOS packaging.

## Демо

- `ivan` / `maria` / `anna` / `elena` — пароль `demo1234`
- Учитель `elena` (public_id `100004`)
