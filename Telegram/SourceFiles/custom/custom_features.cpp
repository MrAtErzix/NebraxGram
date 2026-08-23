#include "custom/custom_features.h"

#include "core/application.h"
#include "core/core_settings.h"
#include "history/history_item.h"
#include <QtCore/QMutexLocker>

namespace Custom {
namespace {

// Prefs keys (stored via Core::Settings::_prefs)
constexpr auto kGhostEnabledKey = std::string_view("custom_ghost_enabled");
constexpr auto kKeepDeletedKey = std::string_view("custom_keep_deleted");
constexpr auto kKeepDeletedOpacityKey = std::string_view("custom_keep_deleted_opacity");
constexpr auto kVoiceEffectKey = std::string_view("custom_voice_effect");
constexpr auto kAiEnabledKey = std::string_view("custom_ai_enabled");
constexpr auto kAiApiKey = std::string_view("custom_ai_api_key");
constexpr auto kAiApiUrl = std::string_view("custom_ai_api_url");
constexpr auto kAiModel = std::string_view("custom_ai_model");

} // namespace

bool IsGhostModeEnabled() {
    return Core::App().settings().readPref<bool>(kGhostEnabledKey, false);
}
void SetGhostModeEnabled(bool enabled) {
    Core::App().settings().writePref<bool>(kGhostEnabledKey, enabled);
}

bool IsKeepDeletedEnabled() {
    return Core::App().settings().readPref<bool>(kKeepDeletedKey, true);
}
void SetKeepDeletedEnabled(bool enabled) {
    Core::App().settings().writePref<bool>(kKeepDeletedKey, enabled);
}

float KeepDeletedOpacity() {
    auto v = Core::App().settings().readPref<int>(kKeepDeletedOpacityKey, 30);
    if (v < 10) v = 10;
    if (v > 100) v = 100;
    return float(v) / 100.f;
}
void SetKeepDeletedOpacity(float opacity) {
    int v = int(opacity * 100);
    if (v < 10) v = 10;
    if (v > 100) v = 100;
    Core::App().settings().writePref<int>(kKeepDeletedOpacityKey, v);
}

// ===== DeletedMessagesManager =====
DeletedMessagesManager &DeletedMessagesManager::instance() {
    static DeletedMessagesManager inst;
    return inst;
}

qint64 DeletedMessagesManager::Pack(FullMsgId id) {
    return (qint64(uint64(id.peer.value) << 32) | uint64(uint32(id.msg.bare)));
}

void DeletedMessagesManager::markDeleted(FullMsgId id) {
    QMutexLocker lock(&_mutex);
    _deleted.insert(Pack(id));
}

bool DeletedMessagesManager::isDeleted(FullMsgId id) const {
    QMutexLocker lock(&_mutex);
    return _deleted.contains(Pack(id));
}

void DeletedMessagesManager::clear() {
    QMutexLocker lock(&_mutex);
    _deleted.clear();
}

// ===== Voice Changer =====
VoiceEffect GetVoiceEffect() {
    auto v = Core::App().settings().readPref<int>(kVoiceEffectKey, 0);
    if (v < 0 || v > 5) v = 0;
    return static_cast<VoiceEffect>(v);
}
void SetVoiceEffect(VoiceEffect effect) {
    Core::App().settings().writePref<int>(kVoiceEffectKey, int(effect));
}
QString VoiceEffectName(VoiceEffect effect) {
    switch (effect) {
    case VoiceEffect::None: return u"Original"_q;
    case VoiceEffect::LowPitch: return u"Low (-4)"_q;
    case VoiceEffect::HighPitch: return u"High (+4)"_q;
    case VoiceEffect::Chipmunk: return u"Chipmunk"_q;
    case VoiceEffect::Deep: return u"Deep"_q;
    case VoiceEffect::Robot: return u"Robot"_q;
    }
    return u"Original"_q;
}
float VoicePitchFactor(VoiceEffect effect) {
    switch (effect) {
    case VoiceEffect::None: return 1.f;
    case VoiceEffect::LowPitch: return 0.78f;
    case VoiceEffect::HighPitch: return 1.28f;
    case VoiceEffect::Chipmunk: return 1.5f;
    case VoiceEffect::Deep: return 0.6f;
    case VoiceEffect::Robot: return 1.f; // robot uses different processing
    }
    return 1.f;
}

// ===== AI Integration =====
QString GetAiApiKey() {
    return Core::App().settings().readPref<QString>(kAiApiKey, QString());
}
void SetAiApiKey(const QString &key) {
    Core::App().settings().writePref<QString>(kAiApiKey, key);
}
QString GetAiApiUrl() {
    return Core::App().settings().readPref<QString>(kAiApiUrl, u"https://api.openai.com/v1/chat/completions"_q);
}
void SetAiApiUrl(const QString &url) {
    Core::App().settings().writePref<QString>(kAiApiUrl, url);
}
QString GetAiModel() {
    return Core::App().settings().readPref<QString>(kAiModel, u"gpt-4o-mini"_q);
}
void SetAiModel(const QString &model) {
    Core::App().settings().writePref<QString>(kAiModel, model);
}
bool IsAiEnabled() {
    return Core::App().settings().readPref<bool>(kAiEnabledKey, false);
}
void SetAiEnabled(bool enabled) {
    Core::App().settings().writePref<bool>(kAiEnabledKey, enabled);
}

} // namespace Custom
