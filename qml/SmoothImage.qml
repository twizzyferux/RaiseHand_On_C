import QtQuick
import QtQuick.Window

// Единая обёртка для всех спрайтов/иконок/арт: сглаживание всегда включено
Image {
    id: img
    smooth: true
    mipmap: true
    antialiasing: true
    fillMode: Image.PreserveAspectFit

    // Оба размера сразу. Если задать только ширину, шейдер иконки
    // читает текстуру как горизонтальную полоску.
    readonly property bool frameReady: width > 1 && height > 1 && width <= 1600 && height <= 1600
    readonly property real pixelRatio: Math.min(2, Math.max(1, Screen.devicePixelRatio))
    sourceSize.width: frameReady ? Math.round(width * pixelRatio) : 0
    sourceSize.height: frameReady ? Math.round(height * pixelRatio) : 0
}
