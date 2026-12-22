#pragma once

#include <QObject>
#include <QPointer>

class QAudioSink;
class QBuffer;

class SoundFx : public QObject
{
public:
    explicit SoundFx(QObject *parent = nullptr);

    void playIncoming(const QString &tone, float volume);
    void playOutgoing(float volume);
    void playRing(bool loud);

private:
    void playPcm(const QByteArray &pcm, int sampleRate, float volume);
    static QByteArray tone(int sampleRate, float hz, int ms, float amp);

    QPointer<QAudioSink> sink_;
    QPointer<QBuffer> buffer_;
};
