#include "core/SoundFx.hpp"

#include <QAudioFormat>
#include <QAudioSink>
#include <QBuffer>
#include <QMediaDevices>
#include <QtMath>

SoundFx::SoundFx(QObject *parent)
    : QObject(parent)
{
}

QByteArray SoundFx::tone(int sampleRate, float hz, int ms, float amp)
{
    const int n = qMax(1, sampleRate * ms / 1000);
    QByteArray pcm;
    pcm.resize(n * int(sizeof(qint16)));
    auto *out = reinterpret_cast<qint16 *>(pcm.data());
    const float gain = qBound(0.f, amp, 1.f);
    for (int i = 0; i < n; ++i) {
        const float t = float(i) / float(sampleRate);
        const float env = 1.f - float(i) / float(n);
        const float s = qSin(2.f * 3.14159265f * hz * t) * env * gain;
        out[i] = qint16(qBound(-1.f, s, 1.f) * 32000.f);
    }
    return pcm;
}

void SoundFx::playPcm(const QByteArray &pcm, int sampleRate, float volume)
{
    if (pcm.isEmpty() || volume <= 0.01f)
        return;

    if (sink_) {
        sink_->stop();
        sink_->deleteLater();
        sink_.clear();
    }
    if (buffer_) {
        buffer_->deleteLater();
        buffer_.clear();
    }

    QAudioFormat fmt;
    fmt.setSampleRate(sampleRate);
    fmt.setChannelCount(1);
    fmt.setSampleFormat(QAudioFormat::Int16);

    const QAudioDevice dev = QMediaDevices::defaultAudioOutput();
    if (dev.isNull())
        return;

    auto *buf = new QBuffer(this);
    buf->setData(pcm);
    if (!buf->open(QIODevice::ReadOnly)) {
        delete buf;
        return;
    }

    auto *sink = new QAudioSink(dev, fmt, this);
    sink->setVolume(qBound(0.f, volume, 1.f));
    sink->start(buf);
    sink_ = sink;
    buffer_ = buf;
    connect(sink, &QAudioSink::stateChanged, this, [this, sink](QAudio::State state) {
        if (state == QAudio::StoppedState || state == QAudio::IdleState) {
            if (sink_ == sink) {
                sink_->deleteLater();
                sink_.clear();
                if (buffer_) {
                    buffer_->deleteLater();
                    buffer_.clear();
                }
            }
        }
    });
}

void SoundFx::playIncoming(const QString &kind, float volume)
{
    const int rate = 44100;
    float vol = qBound(0.f, volume, 1.f);
    QByteArray pcm;
    if (kind == QLatin1String("soft")) {
        vol *= 0.45f;
        pcm = tone(rate, 660.f, 180, 0.55f);
    } else {
        pcm = tone(rate, 880.f, 70, 0.7f);
        pcm.append(tone(rate, 1320.f, 140, 0.55f));
    }
    playPcm(pcm, rate, vol);
}

void SoundFx::playOutgoing(float volume)
{
    playPcm(tone(44100, 988.f, 70, 0.4f), 44100, qBound(0.f, volume * 0.85f, 1.f));
}

void SoundFx::playRing(bool loud)
{
    const int rate = 44100;
    QByteArray pcm = tone(rate, 440.f, 380, 0.45f);
    pcm.append(tone(rate, 480.f, 380, 0.35f));
    playPcm(pcm, rate, loud ? 0.75f : 0.22f);
}
