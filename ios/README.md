# iOS (Qt)

Нужен **Mac** с Xcode и Qt 6.5+ (iOS kit).

1. Откройте проект в Qt Creator на macOS.
2. Kit: **iOS** (iphoneos).
3. Соберите и подпишите через Xcode (Team / Bundle ID).
4. Для TestFlight / Ad Hoc — Archive в Xcode после `cmake --build`.

Без Mac IPA из Windows не собрать. На защите можно показать WebAssembly-сборку в Safari.
