#include "core/AvatarGate.hpp"

#include <QDir>
#include <QFileInfo>
#include <QImage>
#include <QStandardPaths>

namespace {

quint64 dHash(const QImage &image)
{
    const QImage small = image.scaled(9, 8, Qt::IgnoreAspectRatio, Qt::SmoothTransformation)
                             .convertToFormat(QImage::Format_RGB32);
    quint64 bits = 0;
    int bit = 0;
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            const int left = qGray(small.pixel(x, y));
            const int right = qGray(small.pixel(x + 1, y));
            if (left > right)
                bits |= (quint64(1) << bit);
            ++bit;
        }
    }
    return bits;
}

int hamming(quint64 a, quint64 b)
{
    return qPopulationCount(a ^ b);
}

bool skinTone(int r, int g, int b)
{
    const double y = 0.299 * r + 0.587 * g + 0.114 * b;
    const double cb = 128.0 - 0.168736 * r - 0.331264 * g + 0.5 * b;
    const double cr = 128.0 + 0.5 * r - 0.418688 * g - 0.081312 * b;
    return y > 60.0 && cb > 77.0 && cb < 135.0 && cr > 130.0 && cr < 180.0;
}

bool tooMuchBareSkin(const QImage &image)
{
    constexpr int side = 64;
    const QImage sample = image.scaled(side, side, Qt::IgnoreAspectRatio, Qt::SmoothTransformation)
                              .convertToFormat(QImage::Format_RGB32);
    int skin = 0;
    int centerSkin = 0;
    int strips[4] = {0, 0, 0, 0};
    for (int y = 0; y < side; ++y) {
        for (int x = 0; x < side; ++x) {
            const QRgb p = sample.pixel(x, y);
            if (!skinTone(qRed(p), qGreen(p), qBlue(p)))
                continue;
            ++skin;
            ++strips[y / 16];
            if (x >= 16 && x < 48 && y >= 16 && y < 48)
                ++centerSkin;
        }
    }
    const double ratio = double(skin) / (side * side);
    const double center = double(centerSkin) / (32.0 * 32.0);
    const double top = double(strips[0]) / (side * 16.0);
    int bareBands = 0;
    for (int strip : strips) {
        if (double(strip) / (side * 16.0) > 0.68)
            ++bareBands;
    }
    // Лицо с волосами оставляет верхнюю полосу не телесной. Кадр, где кожа
    // заполняет несколько полос или центр и верх сразу, на аватар не ставим.
    if (ratio > 0.82)
        return true;
    if (bareBands >= 3)
        return true;
    return center > 0.75 && top > 0.52 && ratio > 0.42;
}

} // namespace

AvatarGateResult checkAvatarFile(const QString &localPath, const QString &ignorePath)
{
    AvatarGateResult out;
    const QFileInfo src(localPath);
    if (!src.exists() || !src.isFile()) {
        out.reason = QStringLiteral("Файл не найден");
        return out;
    }
    if (src.size() > 8 * 1024 * 1024) {
        out.reason = QStringLiteral("Фото слишком тяжёлое");
        return out;
    }
    const QImage image(localPath);
    if (image.isNull()) {
        out.reason = QStringLiteral("Это не изображение");
        return out;
    }
    if (image.width() < 64 || image.height() < 64) {
        out.reason = QStringLiteral("Фото слишком маленькое");
        return out;
    }
    if (image.width() > 4096 || image.height() > 4096) {
        out.reason = QStringLiteral("Фото слишком большое");
        return out;
    }
    if (tooMuchBareSkin(image)) {
        out.reason = QStringLiteral("Это фото нельзя поставить на аватар");
        return out;
    }

    const quint64 mine = dHash(image);
    const QString ignore = QFileInfo(ignorePath).absoluteFilePath();
    const QDir dir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
                   + QStringLiteral("/avatars"));
    const QStringList files = dir.entryList(QStringList() << QStringLiteral("*.png")
                                                           << QStringLiteral("*.jpg")
                                                           << QStringLiteral("*.jpeg")
                                                           << QStringLiteral("*.webp"),
                                             QDir::Files);
    for (const QString &name : files) {
        const QString path = dir.filePath(name);
        if (!ignore.isEmpty() && QFileInfo(path).absoluteFilePath() == ignore)
            continue;
        const QImage other(path);
        if (other.isNull())
            continue;
        if (hamming(mine, dHash(other)) <= 8) {
            out.reason = QStringLiteral("Такое фото уже стоит у другого профиля");
            return out;
        }
    }

    out.ok = true;
    return out;
}
