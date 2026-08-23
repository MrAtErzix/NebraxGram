#include "custom/custom_voice_changer.h"
#include "custom/custom_features.h"
#include <QtCore/QProcess>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>

namespace Custom {

QString VoiceChanger::FilterForCurrentEffect() {
    const auto effect = GetVoiceEffect();
    if (effect == VoiceEffect::None) return QString();
    if (effect == VoiceEffect::Robot) {
        // robot: tremolo + pitch
        return u"asetrate=44100*1.0,atempo=1.0,aecho=0.8:0.88:60:0.4"_q;
    }
    const auto pitch = VoicePitchFactor(effect);
    // Use asetrate + atempo to change pitch without changing duration too much
    // For simplicity use atempo chain
    // pitch >1 : higher, <1 : lower
    // atempo supports 0.5..2.0, for extreme we chain
    QString filter;
    float p = pitch;
    // Decompose into atempo steps
    while (p < 0.5f) {
        filter += u"atempo=0.5,"_q;
        p /= 0.5f;
    }
    while (p > 2.0f) {
        filter += u"atempo=2.0,"_q;
        p /= 2.0f;
    }
    filter += u"atempo=%1"_q.arg(p, 0, 'f', 3);
    // Combine with asetrate for true pitch shift
    // asetrate changes sample rate: 44100 * pitch
    const auto rate = int(44100 * pitch);
    return u"asetrate=%1,aresample=44100,"_q.arg(rate) + filter;
}

bool VoiceChanger::ApplyToFile(const QString &filePath) {
    if (GetVoiceEffect() == VoiceEffect::None) return true;
    const auto filter = FilterForCurrentEffect();
    if (filter.isEmpty()) return true;

    const auto tmp = filePath + u".vc_tmp.ogg"_q;
    // Use ffmpeg to apply filter
    // ffmpeg -i input -filter:a "filter" -c:a libopus tmp
    QStringList args;
    args << u"-y"_q << u"-i"_q << filePath << u"-filter:a"_q << filter << u"-c:a"_q << u"libopus"_q << tmp;
    // Try to find ffmpeg binary via FFmpeg:: binary or system
    // For now use QProcess with "ffmpeg"
    QProcess proc;
    proc.start(u"ffmpeg"_q, args);
    if (!proc.waitForFinished(10000)) {
        return false;
    }
    if (proc.exitCode() != 0) {
        return false;
    }
    QFile::remove(filePath);
    return QFile::rename(tmp, filePath);
}

float VoiceChanger::PitchForCalls() {
    return VoicePitchFactor(GetVoiceEffect());
}

} // namespace Custom
