# RaiseHand (Qt / C++ + QML) — MVP

Новый клиент RaiseHand на **Qt 6**. Python/Flet-прототип лежит в корне репозитория и **не удалён** (запасная демо).

## Что умеет MVP

- Welcome → Login → список чатов → переписка (текст)
- Локальная SQLite (`AppData/RaiseHand/messenger.db`)
- Демо-аккаунты при первом запуске

| Логин | Пароль |
|-------|--------|
| `ivan` или `100001` | `demo1234` |
| `maria` или `100002` | `demo1234` |

## Требования

- Qt **6.5+** (модули: Quick, QuickControls2, Sql, Network)
- CMake 3.21+
- Visual Studio 2022 (MSVC) **или** Qt Creator
- C++20

Установка Qt: [https://www.qt.io/download-qt-installer](https://www.qt.io/download-qt-installer)  
В Maintenance Tool отметьте **Qt 6.x → MSVC 2022 64-bit**, **Qt Quick**, **Qt SQL**.

## Сборка Windows

```bat
cd raisehand_qt
cmake -B build -G "Visual Studio 17 2022" -A x64 -DCMAKE_PREFIX_PATH=C:\Qt\6.7.3\msvc2022_64
cmake --build build --config Release
build\Release\RaiseHand.exe
```

Или откройте `CMakeLists.txt` в Qt Creator и нажмите Run.

## Веб (WebAssembly) — для iPhone на зачёте

1. Поставьте Qt **WebAssembly** kit + Emscripten (через Qt installer).
2. В Qt Creator выберите kit **WebAssembly**.
3. Build → получите `RaiseHand.html` + `.wasm` + `.js`.
4. Выложите папку на статический хостинг (GitHub Pages, nginx).
5. На защите откройте ссылку в **Safari на iPhone**.

Подробнее: [Qt for WebAssembly](https://doc.qt.io/qt-6/wasm.html)

## Android / iOS

См. [android/README.md](android/README.md) и [ios/README.md](ios/README.md).

## Архитектура

```
src/db          SQLite
src/core        AuthService, ChatService, Session
src/models      ChatListModel, MessageListModel
src/app         Application (контекст для QML)
qml/            Welcome, Login, ChatList, ChatView
```

Пароли: PBKDF2-HMAC-SHA256, 200000 итераций (как старый формат в Python-прототипе).

## Flet legacy

Корневой проект (`flet_app/`, `core/`, `main.py`) — предыдущий прототип. Его можно показывать, пока Qt-сборка не готова на всех платформах.
