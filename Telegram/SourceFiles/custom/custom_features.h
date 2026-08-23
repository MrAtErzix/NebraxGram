/*
Custom features for exteraGram Desktop fork
- Ghost mode
- Keep deleted messages (transparent + red cross)
- Voice changer
- AI integration
*/
#pragma once

#include <QtCore/QString>
#include <QtCore/QSet>
#include <QtCore/QMutex>
#include <base/flags.h>
#include "data/data_types.h"

class HistoryItem;

namespace Custom {

// ===== Ghost Mode =====
[[nodiscard]] bool IsGhostModeEnabled();
void SetGhostModeEnabled(bool enabled);

// ===== Deleted Messages (soft delete) =====
[[nodiscard]] bool IsKeepDeletedEnabled();
void SetKeepDeletedEnabled(bool enabled);
[[nodiscard]] float KeepDeletedOpacity(); // 0.3 = 30% opaque
void SetKeepDeletedOpacity(float opacity); // 0.3..1.0

// Manager for deleted message ids (kept locally)
class DeletedMessagesManager {
public:
    static DeletedMessagesManager &instance();

    void markDeleted(FullMsgId id);
    [[nodiscard]] bool isDeleted(FullMsgId id) const;
    void clear();

private:
    DeletedMessagesManager() = default;
    mutable QMutex _mutex;
    QSet<qint64> _deleted; // packed FullMsgId
    [[nodiscard]] static qint64 Pack(FullMsgId id);
};

// ===== Voice Changer =====
enum class VoiceEffect : uchar {
    None = 0,
    LowPitch,      // -4 semitones
    HighPitch,     // +4 semitones
    Chipmunk,      // +7
    Deep,          // -7
    Robot,
};
[[nodiscard]] VoiceEffect GetVoiceEffect();
void SetVoiceEffect(VoiceEffect effect);
[[nodiscard]] QString VoiceEffectName(VoiceEffect effect);
[[nodiscard]] float VoicePitchFactor(VoiceEffect effect); // 0.5 .. 2.0

// ===== AI Integration =====
[[nodiscard]] QString GetAiApiKey();
void SetAiApiKey(const QString &key);
[[nodiscard]] QString GetAiApiUrl();
void SetAiApiUrl(const QString &url);
[[nodiscard]] QString GetAiModel();
void SetAiModel(const QString &model);
[[nodiscard]] bool IsAiEnabled();
void SetAiEnabled(bool enabled);

// Helper to check any ghost-related block
[[nodiscard]] inline bool ShouldBlockRead() { return IsGhostModeEnabled(); }
[[nodiscard]] inline bool ShouldBlockTyping() { return IsGhostModeEnabled(); }
[[nodiscard]] inline bool ShouldBlockOnline() { return IsGhostModeEnabled(); }

} // namespace Custom
