#pragma once

#include <QtCore/QString>

namespace Custom {

// Simple voice changer stub that can be extended with FFmpeg/SoundTouch
// For now provides pitch-shift via FFmpeg atempo filter when encoding voice messages

class VoiceChanger {
public:
    // Apply effect to a wav/ogg file in place. Returns true on success
    // If effect is None, returns true without changes
    static bool ApplyToFile(const QString &filePath);

    // FFmpeg filter string for current effect
    static QString FilterForCurrentEffect();

    // For calls: get pitch factor (used by tgcalls)
    static float PitchForCalls();
};

} // namespace Custom
