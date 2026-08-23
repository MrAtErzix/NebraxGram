#pragma once
#include <QtCore/QString>
#include <QtCore/QVector>

namespace Custom {

// 200 distinct useful features for extraGram Desktop
enum class FeatureId : int {
    // Privacy & Stealth 1-20
    GhostRead = 1, HideTyping, HideOnline, HideLastSeen, HideForwardedLabel,
    HideAuthorAnon, KeepDeleted, KeepDeletedStories, HideScreenshotNotify, HideEditedLabel,
    HideServiceJoin, HideReactionSeen, HidePollVote, StealthStoryView, HideProfileView,
    HideRecording, HideChoosingSticker, GroupReadOnly, PerChatGhost, AutoUnread,
    // Message Handling 21-40
    DeletedTransparency, DeletedRedCross, EditHistory, OriginalBeforeTranslate, CopyAsJson,
    CopyLinkWithTime, CopyPeerId, AutoTranslateIn, AutoTranslateOut, SpellcheckCustom,
    MarkdownPreview, AutoFormatCode, ScheduledTemplates, AutoDeleteTimer, CustomPins,
    RegexSearch, FilterByMedia, ShowSourceApp, DisableLinkPreview, DoubleClickAction,
    // Chat & Dialog List 41-60
    HideArchived, UnreadVsMention, FolderIcons, AutoSortFolders, HideMutedUntilMention,
    CollapseFolders, DeletedPreview, TypingInList, OnlineDotInList, FastSwitcher,
    MarkAllReadPerFolder, AutoArchiveRead, HideSavedFromContacts, ChatCreationDate, MemberCountInList,
    LastSeenInList, PerChatBackground, HideDraftPreview, PinnedPreviewInList, GroupByType,
    // Media & Files 61-80
    ImageExifViewer, VideoSpeed, AudioWaveformSeek, AutoDownloadOverride, FilePathOnHover,
    OpenExternalApp, VoiceToText, DownloadAllMediaZip, HidePhotoEdited, MediaDimensionsHover,
    AutoConvertImage, BulkSaveAlbum, StickerPreviewHover, StickerSizeScaler, DisableAutoPlay,
    PipAllVideos, BypassProtected, SaveStoryMedia, SpoilerRevealer, DownloadManagerQueue,
    // Voice & Calls 81-100
    VoiceLow, VoiceHigh, VoiceChipmunk, VoiceDeepRobot, VoiceLiveForCalls,
    NoiseSuppression, EchoCancellation, AutoGain, CallRecorder, PerUserVolume,
    PushToTalkCustom, VoiceSpeed, AutoTranscribeVoice, TtsForIncoming,
    HideInCallStatus, PerContactRingtone, CallBlur, CallDurationInList, AutoAnswerWhitelist,
    CallCompactOverlay,
    // AI & Automation 101-120
    AiPanel, SummarizeSelected, TranslateViaAi, GrammarFix, ToneRewrite,
    AutoReplyAi, SpamFilterAi, Sentiment, SemanticSearch, AutoTag,
    StickerFromPrompt, VoiceClone, MeetingNotes, SummarizeLong, AntiSpoilerAi,
    SmartNotifications, AutoDraftSuggest, ContactNotesAi, OcrImage, CodeExplain,
    // Appearance & Themes 121-140
    SolarIcons, BubbleRadius, AmoledDark, TransparentBlur, CustomFont,
    ZoomPerChat, BubbleShadow, HideDividers, CenterTitle, HideAvatars,
    ShowIdDc, PerChatAccent, AnimatedBg, CompactMode, RelativeDates,
    EmojiSizeScaler, HideServiceMsgs, SquareFab, TabletMode, SwitchStyle,
    // Notifications & Sounds 141-150
    PerChatSound, PerChatMuteExcept, HidePreviewPerChat, FlashOnMention, TrayMutedCounter,
    DndSchedule, GroupingByChat, SoundOverrideType, NotifyActions, ToastPosition,
    // Utility & Tools 151-170
    Calculator, CurrencyConvert, UnitConvert, QrGenerator, QrScanner,
    PasswordGen, ScreenshotTool, ColorPicker, ClipboardHistory, SnippetManager,
    TodoPerChat, Reminder, ExportHtmlJson, ImportVcard, RawTlDebug,
    NetworkStats, ProxyQuickSwitch, MultiAccountGesture, PortableToggle, NoAutoUpdate,
    // Security & Privacy Adv 171-180
    PasscodeAutoLock, PrivacyScreen, ClearCacheOnExit, NoLinkPrefetch, SecretCheck,
    FingerprintVerify, TwoFaManager, KillSessionsQuick, QrLoginOnly, NoP2P,
    // Experimental & Fun 181-200
    UnlimitedWidth, NoRounding, TimeWithSeconds, NoJumpNextChannel, SnowEffect,
    AltOpenAnimation, HidePhone, IdDcInProfile, ZalgoFilter, SystemEmojiToggle,
    LargeEmojiToggle, ReplaceEmojiToggle, SuggestEmojiToggle, PullNextChannel, SpellcheckerToggle,
    AutoDictDownload, DeviceSpoof, HwAccelVideo, ScreenReaderDisable, PluginHotReload,

    Count = 200
};

enum class FeatureCategory : uchar {
    Privacy, Message, Dialog, Media, Voice, Ai, Appearance, Notify, Utility, Security, Experimental
};

struct FeatureMeta {
    FeatureId id;
    FeatureCategory category;
    QString key; // prefs key suffix
    QString title;
    QString desc;
    bool defaultEnabled;
    bool implemented; // true = logic hooked, false = stub (stores pref only)
};

[[nodiscard]] const QVector<FeatureMeta> &AllFeatures();
[[nodiscard]] const FeatureMeta *FindFeature(FeatureId id);
[[nodiscard]] const FeatureMeta *FindFeatureByKey(const QString &key);

[[nodiscard]] bool IsFeatureEnabled(FeatureId id);
void SetFeatureEnabled(FeatureId id, bool enabled);
[[nodiscard]] QString FeatureCategoryName(FeatureCategory c);

// Helper for prefs key
[[nodiscard]] inline QString FeaturePrefKey(const FeatureMeta &m) {
    return u"custom_feat_%1"_q.arg(m.key);
}

} // namespace Custom
