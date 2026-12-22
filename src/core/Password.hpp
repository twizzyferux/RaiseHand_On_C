#pragma once

#include <QByteArray>
#include <QCryptographicHash>
#include <QPasswordDigestor>
#include <QRandomGenerator>
#include <QString>

namespace Password {

inline constexpr int kRounds = 310000;
inline constexpr int kLegacyRounds = 200000;

inline QByteArray randomSalt(int bytes = 16)
{
    QByteArray salt(bytes, '\0');
    QRandomGenerator::system()->generate(salt.data(), salt.data() + salt.size());
    return salt;
}

inline QString saltField(const QByteArray &salt)
{
    return QString::number(kRounds) + QLatin1Char('$') + QString::fromLatin1(salt.toHex());
}

inline QString hash(const QString &password, const QByteArray &salt, int rounds = kRounds)
{
    const QByteArray key = QPasswordDigestor::deriveKeyPbkdf2(
        QCryptographicHash::Sha256,
        password.toUtf8(),
        salt,
        rounds,
        32);
    return QString::fromLatin1(key.toHex());
}

inline bool verify(const QString &password, const QString &hashHex, const QString &saltField)
{
    int rounds = kLegacyRounds;
    QString saltHex = saltField;
    const int cut = saltField.indexOf(QLatin1Char('$'));
    if (cut > 0) {
        bool ok = false;
        const int parsed = saltField.left(cut).toInt(&ok);
        if (ok && parsed >= 100000 && parsed <= 2000000) {
            rounds = parsed;
            saltHex = saltField.mid(cut + 1);
        }
    }
    const QByteArray salt = QByteArray::fromHex(saltHex.toLatin1());
    const QByteArray got = QPasswordDigestor::deriveKeyPbkdf2(
        QCryptographicHash::Sha256,
        password.toUtf8(),
        salt,
        rounds,
        32);
    const QByteArray expect = QByteArray::fromHex(hashHex.toLatin1());
    const int n = qMax(got.size(), expect.size());
    unsigned char diff = static_cast<unsigned char>(got.size() == expect.size() ? 0 : 1);
    for (int i = 0; i < n; ++i) {
        const unsigned char a = static_cast<unsigned char>(i < got.size() ? got.at(i) : 0);
        const unsigned char b = static_cast<unsigned char>(i < expect.size() ? expect.at(i) : 0);
        diff = static_cast<unsigned char>(diff | (a ^ b));
    }
    return diff == 0;
}

inline QString withoutSpaces(const QString &password)
{
    QString compact;
    compact.reserve(password.size());
    for (const QChar ch : password) {
        if (!ch.isSpace())
            compact.append(ch);
    }
    return compact;
}

inline bool acceptable(const QString &password, QString *reason = nullptr)
{
    const QString compact = withoutSpaces(password);
    bool lower = false;
    bool upper = false;
    bool special = false;
    for (const QChar ch : compact) {
        if (ch.isLower())
            lower = true;
        else if (ch.isUpper())
            upper = true;
        else if (!ch.isDigit())
            special = true;
    }
    QString why;
    if (compact.size() < 6)
        why = QStringLiteral("Пароль не короче 6 символов");
    else if (!lower)
        why = QStringLiteral("Нужна хотя бы одна строчная буква");
    else if (!upper)
        why = QStringLiteral("Нужна хотя бы одна прописная буква");
    else if (!special)
        why = QStringLiteral("Нужен специальный символ");
    if (!why.isEmpty()) {
        if (reason)
            *reason = why;
        return false;
    }
    return true;
}

} // namespace Password
