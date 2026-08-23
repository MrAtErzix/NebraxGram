#pragma once
#include <QtCore/QString>
#include <QtCore/QVector>

namespace Custom {

enum class ExtraFeatureId : int {
    // 201-500 (300 extra)
    PerMessageGhost = 201, HideReadBotsOnly, HideReadChannelsOnly, FakeOnline, FakeTyping,
    HideDoubleCheckUser, HideMutualContact, HidePremiumBadge, HideNearby, HideInGroupSuggest,
    HideInviteAge, HideForwardRestrict, HideDeleteRestrict, RevealHiddenPhone, RevealForwardOrigin,
    DeletedAccountHistory, AntiViewOnce, DisableDisappearingTimer, SelfDestructAllMedia, ExactOnlineSeconds,
    GhostStoriesOnly, HideStoryViewers, HideStoryReacted, HideStoryForwarded, HideLiveLocation,
    HideContactJoined, HidePhotoUpdated, HideUsernameChanged, PrivateReadingMode,
    SchedulerRepeat, AutoPinKeywords, ReplyTemplatesVars, QuickEditLast, CopyFormatted,
    MultiQuote, DraftSyncAcrossAccounts, LengthCounter, TypingProgress, AutoSplitLong,
    LocalBookmarks, ReactionHistory, HideReactionsOut, CustomReactionSets, AiPollCreator,
    ChecklistDue, CalcPreview, CustomLinkPattern, HideTooLongLabel, WordCountHover,
    HoverTranslate, GrammarHighlight, AutoCorrectCustom, PreviewEditor, HideReplyHeaderCompact,
    CollapseLong, RawMarkdownToggle, QuoteWithImage, AutoForwardSavedTag, PriorityFlag,
    FolderAutoColor, FolderBadgeCustom, HideFolderNames, FolderMsgCount, FolderDragPreview,
    HideMentionsOnly, LastReactionInList, LastMediaThumbInList, DraftAge, ScheduledCountInList,
    QuickFilterButtons, BioInTooltip, VerificationInList, CustomSort, HideSpamFolder,
    ContactsOnTelegramInList, BatchDialogActions, ExportDialogCsv, MutualGroups, HideRepliesChats,
    BotCommandsInList, CallHistoryInList, PerFolderSound, PerFolderAutoMute, FolderBackupRestore,
    HideRecommended, CommonChatsCount, AutoLeaveInactive, CountryFlag, HideJoinedGroupsSuggest,
    GalleryGridSlider, GalleryFilterDate, MediaMap, VideoThumbScrub, GifSpeedControl,
    StickerFavoritesSort, StickerRecents500, StickerShortcode, HidePremiumSticker, MediaCropRotate,
    MediaAddTextDraw, BlurFacesAuto, ImageQualitySlider, VideoQualitySlider, AudioNormalizer,
    MediaHash, DuplicateFinder, AutoRenameOnSave, SaveWithOriginalDate, DownloadSpeedGraph,
    LimitConcurrentDownloads, CacheSizePerChat, ClearCachePerChat, ForwardedCountMedia, ViewsForYourMedia,
    CoubLoopToggle, DurationOnThumb, BitrateOnHover, AutoPlayNextGallery, KeyboardNavigationMedia,
    VoiceWaveColorPerChat, VoiceAutoLoudness, VoiceTrimSilence, VideoMsgProgressCustom, VideoBeautyFilter,
    ScreenShareSystemAudio, ScreenShareRegion, VirtualCamera, BgReplaceAi, CallStatsOverlay,
    SpeakerBorder, CallTextChat, RaiseHandQueue, CallRecordSegmented, LiveCaptions,
    NoiseGateSlider, MicTestEcho, SpeakerTestTone, AutoMuteOnJoin, CallParticipantsMap,
    CallLinkExpiry, CallWaitingToneCustom, VideoGrid149, PipDraggable, CallEncryptionVisual,
    CallInviteQr, CallHistoryDetailed, QuickLeaveCall, ChapterMarkers, VoicePresetSaveLoad,
    AiInlineSlash, AiRewriteTone, AiSummarizeUnread, AiTranslateKeepTone, AiFactCheckForward,
    AiScamDetect, AiAutoModerate, AiSentimentChart, AiKeywordCloud, AiFolderNames,
    AiContactMemory, AiScheduleSuggest, AiGhostText, AiVoiceCloneTts, AiImageUpscaler,
    AiBgRemover, AiMemeGen, AiStoryCaption, AiPollGen, AiMeetingAction,
    AiCodeReview, AiLanguageTutor, AiEmojiSuggest, AiStickerSearch, AiPersonaPerChat,
    AiAutoLabel, AiLocalModel, AiCostTracker, AiShortcutMenu, AiHistoryPerDialog,
    ThemeGradientDesigner, ThemeImportJson, ThemeAutoSwitchTime, AccentHueSlider, FontSizePerChat,
    LineSpacingSlider, DensityCompact, AvatarShape, AvatarSizeSlider, ShowOwnAvatar,
    RoleBadgeColorCustom, PremiumStarAnimCustom, HidePremiumStar, HideSponsoredBadge, ParallaxBg,
    BlurIntensitySlider, WindowOpacitySlider, TitleBarHeightSlider, ScrollbarTheme, AnimSpeedMultiplier,
    HideScrollToBottom, ScrollProgressBar, EnterAnimation, IconPack, EmojiStyle,
    CustomEmojiInNamesToggle, HideCustomEmoji2, HideAnimatedEmoji, ProfileCoverBanner, ChannelCoverBanner,
    NotifyPriorityPerChat, KeywordTriggerNotify, MuteUntilRead, SmartSummaryNotify, QuickReplyTemplatesNotify,
    NotifyHistoryLog, PreviewFontSize, BadgeStyle, SoundVolumePerChat, VibrationPattern,
    DndForFolders, WorkHoursOnly, ReactionsFromContactsOnly, RepliesOnlyNotify, MentionsOnlyNotify,
    NewMembersNotify, StoriesPerUserNotify, CallsPerUserNotify, TestNotifyButton, MirrorToPhone,
    DockBadgeCount, HideContentOnLock, CollapsePerFolderNotify, InlineMediaLarge, ClickActionCustom,
    AutoMarkReadOnClick, AutoCloseTimerNotify, PositionMemoryPerMonitor, TrayBlinkUnread, StoryViewsSound,
    NotesPerContact, BirthdaysCalendar, ContactGroups, ContactNotesSearch, ExportIncremental,
    ExportMediaQuality, ImportTelegramExport, BulkDeleteByFilter, BulkForwardDelay, BulkLeaveFolders,
    SchedulerCalendar, ReminderSnooze, GlobalTodoManager, TimeTracker, PomodoroTimer,
    FloatingNotes, FloatingCalculator, FloatingTranslator, HotkeysEditor, MouseGestures,
    TouchpadGestures, CommandPalette, QuickOpen, PluginManagerUi, LogsViewer,
    ThemeLabCss, NetworkInspector, PerformanceMonitor, PortableDataFolder, AutoBackupTdata,
    MatrixRainBg, SnowPerChat, ConfettiOnSend, ShakeOnMention, TypingCatPaw,
    SoundboardVoiceChat, CustomNotifSoundFile, CustomAppIconFile, SpoofPlatform, SpoofClientVersion,
    ShowPeerClientApp, ShowPeerDcIp, ShowMessageDc, HideViaBot, ShowBotApiVersion,
    MultiWindowPerChat, TabsForChats, SplitView, ThreadViewSlack, InlineTranslateNoPopup,
    VoiceAsTextDefault, HideAllPremiumPrompts, NoAdsSponsored, UnlimitedPinsLocal, ShowHiddenNsfw,
    BypassSlowMode, FastFileSend, ShowEditHistoryAll, ShowDeletedAllGlobal, PluginHotReload2
};

enum class ExtraFeatureCategory : uchar {
    Privacy2, Message2, Dialog2, Media2, Voice2, Ai2, Appearance2, Notify2, Utility2, Experimental2
};

struct ExtraFeatureMeta {
    ExtraFeatureId id;
    ExtraFeatureCategory category;
    QString key;
    QString title;
    QString desc;
    bool defaultEnabled;
    bool implemented;
};

[[nodiscard]] const QVector<ExtraFeatureMeta> &AllExtraFeatures();
[[nodiscard]] const ExtraFeatureMeta *FindExtraFeature(ExtraFeatureId id);
[[nodiscard]] bool IsExtraFeatureEnabled(ExtraFeatureId id);
void SetExtraFeatureEnabled(ExtraFeatureId id, bool enabled);
[[nodiscard]] QString ExtraFeatureCategoryName(ExtraFeatureCategory c);

} // namespace Custom
