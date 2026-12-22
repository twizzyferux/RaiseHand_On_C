# Чеклист портов RaiseHand Qt MVP

## Windows (первый экран на защите)

- [ ] Qt 6.5+ MSVC 2022 64-bit
- [ ] `build-windows.bat C:\Qt\<ver>\msvc2022_64`
- [ ] Логин `ivan` / `demo1234`, диалог с Марией, отправка сообщения

## WebAssembly (iPhone Safari на зачёте)

- [ ] Qt WebAssembly kit + Emscripten
- [ ] Сборка в Qt Creator (kit WASM)
- [ ] Залить `*.html`, `*.js`, `*.wasm`, `qtloader.js` на HTTPS-хостинг
- [ ] Проверить в Safari (iOS): вход и чат

Ограничения WASM: размер бинарника большой; локальный IndexedDB/файлы через Qt; первый load медленный.

## Android

- [ ] Android SDK/NDK через Qt Maintenance Tool
- [ ] Kit Android clang → APK
- [ ] См. [android/README.md](android/README.md)

## iOS

- [ ] Mac + Xcode + Qt iOS
- [ ] Bundle ID + подпись
- [ ] См. [ios/README.md](ios/README.md)

## Flet legacy

Пока Qt не готов на нужной платформе — запускайте корневой Python/Flet проект как запасную демо.
