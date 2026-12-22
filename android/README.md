# Android (Qt)

1. Установите Qt 6.5+ с компонентами **Android** (NDK, SDK через Qt Maintenance Tool).
2. В Qt Creator: откройте `../CMakeLists.txt`, выберите kit **Android Qt 6.x clang**.
3. Сборка: Build → Build Project `RaiseHand`.
4. APK: Deploy на устройство или эмулятор.

Минимальный SDK: API 28+. Разрешения для MVP не требуются (локальная SQLite).
