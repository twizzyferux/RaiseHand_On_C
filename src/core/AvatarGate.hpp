#pragma once

#include <QString>

struct AvatarGateResult {
    bool ok = false;
    QString reason;
};

// Локальная проверка без очереди модератора: файл читается, размер в рамках,
// фото не повторяет чужой аватар и не выглядит как сплошной телесный кадр.
AvatarGateResult checkAvatarFile(const QString &localPath, const QString &ignorePath = QString());
