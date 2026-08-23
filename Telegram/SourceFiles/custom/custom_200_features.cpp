#include "custom/custom_200_features.h"
#include "core/application.h"
#include "core/core_settings.h"

namespace Custom {

const QVector<FeatureMeta> &AllFeatures() {
    static const QVector<FeatureMeta> v = {
        // Privacy 1-20
        { FeatureId::GhostRead, FeatureCategory::Privacy, u"ghost_read"_q, u"Призрак: скрыть прочтение"_q, u"Не отправлять read receipts (галочки не синеют у собеседника)"_q, false, true },
        { FeatureId::HideTyping, FeatureCategory::Privacy, u"hide_typing"_q, u"Скрыть набор"_q, u"Не показывать 'печатает...' собеседнику"_q, false, true },
        { FeatureId::HideOnline, FeatureCategory::Privacy, u"hide_online"_q, u"Скрыть онлайн"_q, u"Всегда offline, не отправлять online статус"_q, false, true },
        { FeatureId::HideLastSeen, FeatureCategory::Privacy, u"hide_lastseen"_q, u"Скрыть Last seen"_q, u"Перекрывает lastseen, показывает давно"_q, false, false },
        { FeatureId::HideForwardedLabel, FeatureCategory::Privacy, u"hide_fwd"_q, u"Скрыть 'Переслано от' "_q, u"Убирает метку forwarded в пузырях"_q, false, false },
        { FeatureId::HideAuthorAnon, FeatureCategory::Privacy, u"hide_author"_q, u"Скрыть автора в каналах"_q, u"Не показывать подпись автора"_q, false, false },
        { FeatureId::KeepDeleted, FeatureCategory::Privacy, u"keep_deleted"_q, u"Хранить удалённые"_q, u"Не удалять сообщения, делать прозрачными"_q, true, true },
        { FeatureId::KeepDeletedStories, FeatureCategory::Privacy, u"keep_stories"_q, u"Хранить удалённые истории"_q, u"Не скрывать удалённые stories"_q, false, false },
        { FeatureId::HideScreenshotNotify, FeatureCategory::Privacy, u"hide_screenshot"_q, u"Скрыть скриншот-алерт"_q, u"Не уведомлять о скриншоте исчезающих медиа"_q, false, false },
        { FeatureId::HideEditedLabel, FeatureCategory::Privacy, u"hide_edited"_q, u"Скрыть 'изменено' "_q, u"Убирает метку edited у сообщений"_q, false, false },
        { FeatureId::HideServiceJoin, FeatureCategory::Privacy, u"hide_service"_q, u"Скрыть 'вошёл по ссылке' "_q, u"Скрывает служебные сообщения о входе"_q, false, false },
        { FeatureId::HideReactionSeen, FeatureCategory::Privacy, u"hide_reaction"_q, u"Скрыть просмотр реакций"_q, u"Не отправлять seen для реакций"_q, false, false },
        { FeatureId::HidePollVote, FeatureCategory::Privacy, u"hide_poll"_q, u"Скрыть голос в опросе"_q, u"Анонимный голос без раскрывтия"_q, false, false },
        { FeatureId::StealthStoryView, FeatureCategory::Privacy, u"stealth_story"_q, u"Стелс просмотр историй"_q, u"Смотри истории без отметки просмотра"_q, false, false },
        { FeatureId::HideProfileView, FeatureCategory::Privacy, u"hide_profile_view"_q, u"Скрыть просмотр профиля"_q, u"Не светиться при просмотре чужого профиля"_q, false, false },
        { FeatureId::HideRecording, FeatureCategory::Privacy, u"hide_recording"_q, u"Скрыть 'записывает голосовое' "_q, u"Блокирует record indicator"_q, false, true },
        { FeatureId::HideChoosingSticker, FeatureCategory::Privacy, u"hide_sticker_choosing"_q, u"Скрыть 'выбирает стикер' "_q, u"Блокирует choose sticker"_q, false, true },
        { FeatureId::GroupReadOnly, FeatureCategory::Privacy, u"group_read_only"_q, u"Призрак только в группах"_q, u"Скрывать read только в группах"_q, false, false },
        { FeatureId::PerChatGhost, FeatureCategory::Privacy, u"perchat_ghost"_q, u"Призрак per-chat"_q, u"Выбор чатов где включён призрак"_q, false, false },
        { FeatureId::AutoUnread, FeatureCategory::Privacy, u"auto_unread"_q, u"Авто-непрочитано"_q, u"После прочтения сразу помечать непрочитанным"_q, false, false },

        // Message 21-40
        { FeatureId::DeletedTransparency, FeatureCategory::Message, u"deleted_opacity"_q, u"Прозрачность удалённых"_q, u"Делать удалённые полупрозрачными (0.3)"_q, true, true },
        { FeatureId::DeletedRedCross, FeatureCategory::Message, u"deleted_cross"_q, u"Красный крест у времени"_q, u"Крест у времени удалённого сообщения"_q, true, true },
        { FeatureId::EditHistory, FeatureCategory::Message, u"edit_history"_q, u"История правок"_q, u"Показывать все версии редактирования"_q, false, false },
        { FeatureId::OriginalBeforeTranslate, FeatureCategory::Message, u"orig_before_tr"_q, u"Оригинал до перевода"_q, u"Сохранять оригинал при переводе"_q, false, false },
        { FeatureId::CopyAsJson, FeatureCategory::Message, u"copy_json"_q, u"Копировать как JSON"_q, u"Копировать сообщение в сыром TL/JSON"_q, false, false },
        { FeatureId::CopyLinkWithTime, FeatureCategory::Message, u"copy_link_time"_q, u"Копировать ссылку с временем"_q, u"Добавляет ?t= к ссылке на сообщение"_q, false, false },
        { FeatureId::CopyPeerId, FeatureCategory::Message, u"copy_peer_id"_q, u"Копировать ID чата/юзера"_q, u"Копировать peerId/msgId в буфер"_q, false, false },
        { FeatureId::AutoTranslateIn, FeatureCategory::Message, u"auto_tr_in"_q, u"Авто-перевод входящих"_q, u"Переводить входящие на язык интерфейса"_q, false, false },
        { FeatureId::AutoTranslateOut, FeatureCategory::Message, u"auto_tr_out"_q, u"Авто-перевод исходящих"_q, u"Отправлять копию перевода"_q, false, false },
        { FeatureId::SpellcheckCustom, FeatureCategory::Message, u"spell_custom"_q, u"Кастом словарь"_q, u"Свой словарь для проверки орфографии"_q, false, false },
        { FeatureId::MarkdownPreview, FeatureCategory::Message, u"md_preview"_q, u"Live Markdown превью"_q, u"Показывать форматирование при наборе"_q, false, false },
        { FeatureId::AutoFormatCode, FeatureCategory::Message, u"auto_code"_q, u"Авто-формат кода"_q, u"Оборачивать код в ``` автоматически"_q, false, false },
        { FeatureId::ScheduledTemplates, FeatureCategory::Message, u"sched_templates"_q, u"Шаблоны отложенных"_q, u"Сохранять шаблоны для отложки"_q, false, false },
        { FeatureId::AutoDeleteTimer, FeatureCategory::Message, u"auto_delete_timer"_q, u"Авто-удаление отправленных"_q, u"Ставить таймер самоуничтожения по умолчанию"_q, false, false },
        { FeatureId::CustomPins, FeatureCategory::Message, u"custom_pins"_q, u"Кастом пины"_q, u"Пинить K сообщений сверху чата локально"_q, false, false },
        { FeatureId::RegexSearch, FeatureCategory::Message, u"regex_search"_q, u"Regex поиск"_q, u"Поиск внутри чата регулярками"_q, false, false },
        { FeatureId::FilterByMedia, FeatureCategory::Message, u"filter_media"_q, u"Фильтр по медиа"_q, u"Быстрый фильтр по типу медиа в чате"_q, false, false },
        { FeatureId::ShowSourceApp, FeatureCategory::Message, u"show_source"_q, u"Показать источник (бот/клиент)"_q, u"Откуда отправлено сообщение"_q, false, false },
        { FeatureId::DisableLinkPreview, FeatureCategory::Message, u"no_preview"_q, u"Откл. превью ссылок"_q, u"Не генерировать превью по ссылке"_q, false, false },
        { FeatureId::DoubleClickAction, FeatureCategory::Message, u"dbl_click"_q, u"Двойной клик действие"_q, u"Цитата/ответ/сохранение по двойному клику"_q, false, false },

        // Dialog 41-60
        { FeatureId::HideArchived, FeatureCategory::Dialog, u"hide_archived"_q, u"Скрыть архив"_q, u"Скрыть секцию архива из списка"_q, false, false },
        { FeatureId::UnreadVsMention, FeatureCategory::Dialog, u"unread_mention"_q, u"Непрочитано vs упоминания"_q, u"Раздельно показывать счётчики"_q, false, false },
        { FeatureId::FolderIcons, FeatureCategory::Dialog, u"folder_icons"_q, u"Иконки папок кастом"_q, u"Свои иконки для папок"_q, false, false },
        { FeatureId::AutoSortFolders, FeatureCategory::Dialog, u"autosort_folders"_q, u"Авто-сортировка папок"_q, u"Сортировать папки по непрочитанным"_q, false, false },
        { FeatureId::HideMutedUntilMention, FeatureCategory::Dialog, u"hide_muted"_q, u"Скрыть muted до упоминания"_q, u"Прятать muted чаты"_q, false, false },
        { FeatureId::CollapseFolders, FeatureCategory::Dialog, u"collapse_folders"_q, u"Свернуть папки"_q, u"Компактные папки"_q, false, false },
        { FeatureId::DeletedPreview, FeatureCategory::Dialog, u"deleted_preview"_q, u"Превью удалённого в списке"_q, u"Показывать текст удалённого в диалогах"_q, true, false },
        { FeatureId::TypingInList, FeatureCategory::Dialog, u"typing_in_list"_q, u"Печатает в списке"_q, u"Индикатор набора в dialog list"_q, false, false },
        { FeatureId::OnlineDotInList, FeatureCategory::Dialog, u"online_dot"_q, u"Точка онлайн в списке"_q, u"Зелёная точка у онлайн юзеров"_q, false, false },
        { FeatureId::FastSwitcher, FeatureCategory::Dialog, u"fast_switcher"_q, u"Быстрый переключатель (Ctrl+K)"_q, u"Фаззи поиск чатов"_q, false, false },
        { FeatureId::MarkAllReadPerFolder, FeatureCategory::Dialog, u"mark_all_folder"_q, u"Прочитать папку одним кликом"_q, u"Кнопка 'прочитать всё' per folder"_q, false, false },
        { FeatureId::AutoArchiveRead, FeatureCategory::Dialog, u"auto_archive"_q, u"Авто-архив прочитанных"_q, u"Архивировать прочитаные через X дней"_q, false, false },
        { FeatureId::HideSavedFromContacts, FeatureCategory::Dialog, u"hide_saved"_q, u"Скрыть Избранное из контактов"_q, u"Убрать Saved Messages"_q, false, false },
        { FeatureId::ChatCreationDate, FeatureCategory::Dialog, u"chat_date"_q, u"Дата создания чата"_q, u"Показывать когда создан чат"_q, false, false },
        { FeatureId::MemberCountInList, FeatureCategory::Dialog, u"member_count"_q, u"Участников в списке"_q, u"Число участников рядом с названием"_q, false, false },
        { FeatureId::LastSeenInList, FeatureCategory::Dialog, u"lastseen_list"_q, u"Last seen в списке"_q, u"Время последней активности в списке"_q, false, false },
        { FeatureId::PerChatBackground, FeatureCategory::Dialog, u"perchat_bg"_q, u"Фон per-chat"_q, u"Свой фон для каждого диалога"_q, false, false },
        { FeatureId::HideDraftPreview, FeatureCategory::Dialog, u"hide_draft"_q, u"Скрыть черновик превью"_q, u"Не показывать draft в списке"_q, false, false },
        { FeatureId::PinnedPreviewInList, FeatureCategory::Dialog, u"pinned_preview"_q, u"Превью закрепа в списке"_q, u"Показывать закреплённое в списке"_q, false, false },
        { FeatureId::GroupByType, FeatureCategory::Dialog, u"group_by_type"_q, u"Группировать по типу"_q, u"Секции: люди/боты/каналы"_q, false, false },

        // Media 61-80
        { FeatureId::ImageExifViewer, FeatureCategory::Media, u"exif"_q, u"EXIF просмотр"_q, u"Показывать EXIF фото"_q, false, false },
        { FeatureId::VideoSpeed, FeatureCategory::Media, u"video_speed"_q, u"Скорость видео 0.25-3x"_q, u"Контрол скорости для всех видео"_q, false, false },
        { FeatureId::AudioWaveformSeek, FeatureCategory::Media, u"waveform_seek"_q, u"Волна для аудио"_q, u"Seekbar по waveform"_q, false, false },
        { FeatureId::AutoDownloadOverride, FeatureCategory::Media, u"autodl_override"_q, u"Автоскачка без лимита"_q, u"Игнор лимита размера"_q, false, false },
        { FeatureId::FilePathOnHover, FeatureCategory::Media, u"filepath_hover"_q, u"Путь файла on hover"_q, u"Показывать путь при наведении"_q, false, false },
        { FeatureId::OpenExternalApp, FeatureCategory::Media, u"open_external"_q, u"Открыть внешним приложением"_q, u"Кнопка открыть в системе"_q, false, false },
        { FeatureId::VoiceToText, FeatureCategory::Media, u"voice_to_text"_q, u"Голос в текст (локально)"_q, u"Whisper локально"_q, false, false },
        { FeatureId::DownloadAllMediaZip, FeatureCategory::Media, u"dl_all_zip"_q, u"Скачать всё как zip"_q, u"Собрать медиа чата в архив"_q, false, false },
        { FeatureId::HidePhotoEdited, FeatureCategory::Media, u"hide_photo_edited"_q, u"Скрыть 'фото отредактировано' "_q, u"Убирает метку"_q, false, false },
        { FeatureId::MediaDimensionsHover, FeatureCategory::Media, u"media_dim"_q, u"Размеры медиа on hover"_q, u"WxH и размер файла"_q, false, false },
        { FeatureId::AutoConvertImage, FeatureCategory::Media, u"auto_convert_img"_q, u"Авто-конверт фото"_q, u"Выбор JPEG/PNG при отправке"_q, false, false },
        { FeatureId::BulkSaveAlbum, FeatureCategory::Media, u"bulk_save"_q, u"Сохранить альбом пачкой"_q, u"Save-as для grouped media"_q, false, false },
        { FeatureId::StickerPreviewHover, FeatureCategory::Media, u"sticker_hover"_q, u"Превью стикера on hover"_q, u"Увеличение стикера"_q, false, false },
        { FeatureId::StickerSizeScaler, FeatureCategory::Media, u"sticker_scaler"_q, u"Размер стикеров"_q, u"Слайдер размера стикеров"_q, false, false },
        { FeatureId::DisableAutoPlay, FeatureCategory::Media, u"no_autoplay"_q, u"Откл. автоплей GIF"_q, u"Не играть GIF автоматически"_q, false, false },
        { FeatureId::PipAllVideos, FeatureCategory::Media, u"pip_all"_q, u"PiP для всех видео"_q, u"Картинка-в-картинке"_q, false, false },
        { FeatureId::BypassProtected, FeatureCategory::Media, u"bypass_protect"_q, u"Обход защиты от копирования"_q, u"Показать защищённый контент (локально)"_q, false, false },
        { FeatureId::SaveStoryMedia, FeatureCategory::Media, u"save_story"_q, u"Сохранить сторис медиа"_q, u"Кнопка сохранить для stories"_q, false, false },
        { FeatureId::SpoilerRevealer, FeatureCategory::Media, u"spoiler_reveal"_q, u"Раскрыть спойлеры без клика"_q, u"Авто-показ спойлеров"_q, false, false },
        { FeatureId::DownloadManagerQueue, FeatureCategory::Media, u"dl_queue"_q, u"Очередь загрузок"_q, u"Менеджер загрузок с паузой"_q, false, false },

        // Voice 81-100+1
        { FeatureId::VoiceLow, FeatureCategory::Voice, u"voice_low"_q, u"Голос низкий (-4)"_q, u"Питч -4 полутона"_q, false, true },
        { FeatureId::VoiceHigh, FeatureCategory::Voice, u"voice_high"_q, u"Голос высокий (+4)"_q, u"Питч +4"_q, false, true },
        { FeatureId::VoiceChipmunk, FeatureCategory::Voice, u"voice_chipmunk"_q, u"Бурундук (+7)"_q, u"Питч +7"_q, false, true },
        { FeatureId::VoiceDeepRobot, FeatureCategory::Voice, u"voice_deep"_q, u"Глубокий (-7)"_q, u"Питч -7"_q, false, true },
        { FeatureId::VoiceLiveForCalls, FeatureCategory::Voice, u"voice_live"_q, u"Смена голоса в звонках (live)"_q, u"Питч в tgcalls实时"_q, false, false },
        { FeatureId::NoiseSuppression, FeatureCategory::Voice, u"noise_suppress"_q, u"Шумоподавление"_q, u"Тумбль noise suppression"_q, false, false },
        { FeatureId::EchoCancellation, FeatureCategory::Voice, u"echo_cancel"_q, u"Эхоподавление"_q, u"Тумбль echo cancellation"_q, false, false },
        { FeatureId::AutoGain, FeatureCategory::Voice, u"auto_gain"_q, u"Авто-усиление"_q, u"AGC для микрофона"_q, false, false },
        { FeatureId::CallRecorder, FeatureCategory::Voice, u"call_record"_q, u"Запись звонков"_q, u"Локальная запись звонков"_q, false, false },
        { FeatureId::PerUserVolume, FeatureCategory::Voice, u"per_user_vol"_q, u"Громкость per user"_q, u"Буст громкости per participant"_q, false, false },
        { FeatureId::PushToTalkCustom, FeatureCategory::Voice, u"ptt_custom"_q, u"Push-to-talk кастом"_q, u"Настройка хоткея/задержки"_q, false, false },
        { FeatureId::VoiceSpeed, FeatureCategory::Voice, u"voice_speed"_q, u"Скорость голосовых 0.5-2x"_q, u"Плеер для голосовых"_q, false, false },
        { FeatureId::AutoTranscribeVoice, FeatureCategory::Voice, u"auto_transcribe"_q, u"Авто-транскрибация"_q, u"Текст для голосовых локально"_q, false, false },
        { FeatureId::TtsForIncoming, FeatureCategory::Voice, u"tts_in"_q, u"TTS входящих"_q, u"Озвучка входящих сообщений"_q, false, false },
        { FeatureId::HideInCallStatus, FeatureCategory::Voice, u"hide_incall"_q, u"Скрыть 'в звонке' "_q, u"Не показывать статус звонка"_q, false, false },
        { FeatureId::PerContactRingtone, FeatureCategory::Voice, u"per_contact_ring"_q, u"Рингтон per contact"_q, u"Свой рингтон на контакт"_q, false, false },
        { FeatureId::CallBlur, FeatureCategory::Voice, u"call_blur"_q, u"Блюр фона звонка"_q, u"Blur для видео звонков"_q, false, false },
        { FeatureId::CallDurationInList, FeatureCategory::Voice, u"call_dur_list"_q, u"Длительность звонка в списке"_q, u"Показывать длительность"_q, false, false },
        { FeatureId::AutoAnswerWhitelist, FeatureCategory::Voice, u"auto_answer"_q, u"Авто-ответ whitelisted"_q, u"Авто-приём от избранных"_q, false, false },
        { FeatureId::CallCompactOverlay, FeatureCategory::Voice, u"call_compact"_q, u"Компакт оверлей звонка"_q, u"Мини окно звонка"_q, false, false },

        // AI 101-120
        { FeatureId::AiPanel, FeatureCategory::Ai, u"ai_panel"_q, u"Панель ИИ"_q, u"Чат с ИИ внутри клиента"_q, false, true },
        { FeatureId::SummarizeSelected, FeatureCategory::Ai, u"ai_summarize"_q, u"Суммаризация выделенных"_q, u"Суммаризовать K сообщений"_q, false, true },
        { FeatureId::TranslateViaAi, FeatureCategory::Ai, u"ai_translate"_q, u"Перевод через ИИ"_q, u"Более качественный перевод"_q, false, true },
        { FeatureId::GrammarFix, FeatureCategory::Ai, u"ai_grammar"_q, u"Исправить грамматику"_q, u"Фикс грамматики исходящих"_q, false, false },
        { FeatureId::ToneRewrite, FeatureCategory::Ai, u"ai_tone"_q, u"Тон письма (формальный/дружелюбно)"_q, u"Переписать с тоном"_q, false, false },
        { FeatureId::AutoReplyAi, FeatureCategory::Ai, u"ai_autoreply"_q, u"Авто-ответ ИИ"_q, u"Бот-автоответчик"_q, false, false },
        { FeatureId::SpamFilterAi, FeatureCategory::Ai, u"ai_spam"_q, u"Фильтр спама ИИ"_q, u"Скрывать спам/скам"_q, false, false },
        { FeatureId::Sentiment, FeatureCategory::Ai, u"ai_sentiment"_q, u"Сентимент анализ"_q, u"Эмоция сообщения"_q, false, false },
        { FeatureId::SemanticSearch, FeatureCategory::Ai, u"ai_semantic"_q, u"Семантический поиск"_q, u"Поиск по смыслу, не по буквам"_q, false, false },
        { FeatureId::AutoTag, FeatureCategory::Ai, u"ai_autotag"_q, u"Авто-теги"_q, u"Метки от ИИ для чатов"_q, false, false },
        { FeatureId::StickerFromPrompt, FeatureCategory::Ai, u"ai_sticker_gen"_q, u"Генерация стикера"_q, u"Картинка из промпта"_q, false, false },
        { FeatureId::VoiceClone, FeatureCategory::Ai, u"ai_voice_clone"_q, u"Клон голоса ИИ"_q, u"AI voice clone для смены голоса"_q, false, false },
        { FeatureId::MeetingNotes, FeatureCategory::Ai, u"ai_meeting"_q, u"Заметки созвона"_q, u"Транскрипт группового звонка"_q, false, false },
        { FeatureId::SummarizeLong, FeatureCategory::Ai, u"ai_summ_long"_q, u"Авто-суммаризация длинных"_q, u">500 чаров -> кратко"_q, false, false },
        { FeatureId::AntiSpoilerAi, FeatureCategory::Ai, u"ai_antispoiler"_q, u"Анти-спойлер"_q, u"Скрывать спойлеры авто"_q, false, false },
        { FeatureId::SmartNotifications, FeatureCategory::Ai, u"ai_smart_notify"_q, u"Умные уведомления"_q, u"Только важное через ИИ"_q, false, false },
        { FeatureId::AutoDraftSuggest, FeatureCategory::Ai, u"ai_draft"_q, u"Подсказки черновика"_q, u"AI подсказывает продолжение"_q, false, false },
        { FeatureId::ContactNotesAi, FeatureCategory::Ai, u"ai_contact_notes"_q, u"Заметки о контактах ИИ"_q, u"Запоминать факты"_q, false, false },
        { FeatureId::OcrImage, FeatureCategory::Ai, u"ai_ocr"_q, u"OCR картинок"_q, u"Вытащить текст с картинки"_q, false, false },
        { FeatureId::CodeExplain, FeatureCategory::Ai, u"ai_code_explain"_q, u"Объяснить код"_q, u"Объяснение блока кода ИИ"_q, false, false },

        // Appearance 121-140
        { FeatureId::SolarIcons, FeatureCategory::Appearance, u"solar_icons"_q, u"Solar иконки"_q, u"Тумбль solar icons"_q, false, false },
        { FeatureId::BubbleRadius, FeatureCategory::Appearance, u"bubble_radius"_q, u"Радиус пузырей"_q, u"Слайдер скругления"_q, false, false },
        { FeatureId::AmoledDark, FeatureCategory::Appearance, u"amoled"_q, u"AMOLED тёмная"_q, u"Чистый чёрный фон"_q, false, false },
        { FeatureId::TransparentBlur, FeatureCategory::Appearance, u"transparent_blur"_q, u"Прозрачность/блюр окна"_q, u"Force blur"_q, false, false },
        { FeatureId::CustomFont, FeatureCategory::Appearance, u"custom_font"_q, u"Кастом шрифт"_q, u"Системные шрифты vs свои"_q, false, false },
        { FeatureId::ZoomPerChat, FeatureCategory::Appearance, u"zoom_perchat"_q, u"Зум per chat"_q, u"Свой масштаб на диалог"_q, false, false },
        { FeatureId::BubbleShadow, FeatureCategory::Appearance, u"bubble_shadow"_q, u"Тень пузырей"_q, u"Тумбль тени"_q, false, false },
        { FeatureId::HideDividers, FeatureCategory::Appearance, u"hide_dividers"_q, u"Скрыть разделители"_q, u"Тумбль disableDividers"_q, false, false },
        { FeatureId::CenterTitle, FeatureCategory::Appearance, u"center_title"_q, u"Центр заголовка"_q, u"Тумбль centerTitle"_q, false, false },
        { FeatureId::HideAvatars, FeatureCategory::Appearance, u"hide_avatars"_q, u"Скрыть аватарки"_q, u"Компакт без аватарок"_q, false, false },
        { FeatureId::ShowIdDc, FeatureCategory::Appearance, u"show_id_dc"_q, u"Показать ID/DC"_q, u"ID и DC в профиле"_q, false, false },
        { FeatureId::PerChatAccent, FeatureCategory::Appearance, u"perchat_accent"_q, u"Акцент per chat"_q, u"Свой акцент на диалог"_q, false, false },
        { FeatureId::AnimatedBg, FeatureCategory::Appearance, u"anim_bg"_q, u"Анимированный фон"_q, u"Тумбль анимир. фона"_q, false, false },
        { FeatureId::CompactMode, FeatureCategory::Appearance, u"compact_mode"_q, u"Компакт режим"_q, u"Меньше отступы"_q, false, false },
        { FeatureId::RelativeDates, FeatureCategory::Appearance, u"relative_dates"_q, u"Относительные даты"_q, u"'2м назад' вместо времени"_q, false, false },
        { FeatureId::EmojiSizeScaler, FeatureCategory::Appearance, u"emoji_scaler"_q, u"Размер эмодзи"_q, u"Слайдер размера"_q, false, false },
        { FeatureId::HideServiceMsgs, FeatureCategory::Appearance, u"hide_service_msgs"_q, u"Скрыть служебные"_q, u"joined/left скрыть"_q, false, false },
        { FeatureId::SquareFab, FeatureCategory::Appearance, u"square_fab"_q, u"Квадратный FAB"_q, u"Тумбль squareFab"_q, false, false },
        { FeatureId::TabletMode, FeatureCategory::Appearance, u"tablet_mode"_q, u"Планшет режим"_q, u"Тумбль tabletMode"_q, false, false },
        { FeatureId::SwitchStyle, FeatureCategory::Appearance, u"switch_style"_q, u"Новый стиль свитчей"_q, u"Тумбль newSwitchStyle"_q, false, false },

        // Notify 141-150
        { FeatureId::PerChatSound, FeatureCategory::Notify, u"perchat_sound"_q, u"Звук per chat"_q, u"Свой звук на диалог"_q, false, false },
        { FeatureId::PerChatMuteExcept, FeatureCategory::Notify, u"mute_except"_q, u"Mute с исключениями"_q, u"Mute кроме упоминаний"_q, false, false },
        { FeatureId::HidePreviewPerChat, FeatureCategory::Notify, u"hide_preview_perchat"_q, u"Скрыть превью per chat"_q, u"Скрывать текст превью"_q, false, false },
        { FeatureId::FlashOnMention, FeatureCategory::Notify, u"flash_mention"_q, u"Мигать только при упоминании"_q, u"Flash window on mention"_q, false, false },
        { FeatureId::TrayMutedCounter, FeatureCategory::Notify, u"tray_muted"_q, u"Считать muted в трее"_q, u"Тумбль includeMutedCounter"_q, false, false },
        { FeatureId::DndSchedule, FeatureCategory::Notify, u"dnd_schedule"_q, u"DND расписание"_q, u"Не беспокоить по часам"_q, false, false },
        { FeatureId::GroupingByChat, FeatureCategory::Notify, u"grouping_chat"_q, u"Группировка по чату"_q, u"Группировать уведомления"_q, false, false },
        { FeatureId::SoundOverrideType, FeatureCategory::Notify, u"sound_override"_q, u"Переопределить звук по типу"_q, u"Свой звук per media type"_q, false, false },
        { FeatureId::NotifyActions, FeatureCategory::Notify, u"notify_actions"_q, u"Действия в уведомлении"_q, u"Кнопки Ответить/Mute"_q, false, false },
        { FeatureId::ToastPosition, FeatureCategory::Notify, u"toast_pos"_q, u"Позиция тостов"_q, u"Кастом позиция уведомлений"_q, false, false },

        // Utility 151-170
        { FeatureId::Calculator, FeatureCategory::Utility, u"calc"_q, u"Калькулятор в чате"_q, u"calc: 2+2 -> результат"_q, false, false },
        { FeatureId::CurrencyConvert, FeatureCategory::Utility, u"currency"_q, u"Конвертер валют"_q, u"100 USD -> RUB"_q, false, false },
        { FeatureId::UnitConvert, FeatureCategory::Utility, u"unit"_q, u"Конвертер единиц"_q, u"10 km -> miles"_q, false, false },
        { FeatureId::QrGenerator, FeatureCategory::Utility, u"qr_gen"_q, u"Генератор QR"_q, u"QR для любого текста/ссылки"_q, false, false },
        { FeatureId::QrScanner, FeatureCategory::Utility, u"qr_scan"_q, u"Сканер QR"_q, u"QR из буфера/экрана"_q, false, false },
        { FeatureId::PasswordGen, FeatureCategory::Utility, u"pass_gen"_q, u"Генератор паролей"_q, u"Кнопка сгенерировать пароль"_q, false, false },
        { FeatureId::ScreenshotTool, FeatureCategory::Utility, u"screenshot"_q, u"Скриншот тул"_q, u"Быстрый захват экрана"_q, false, false },
        { FeatureId::ColorPicker, FeatureCategory::Utility, u"color_pick"_q, u"Пипетка"_q, u"Выбор цвета с экрана"_q, false, false },
        { FeatureId::ClipboardHistory, FeatureCategory::Utility, u"clip_history"_q, u"История буфера"_q, u"Менеджер буфера обмена"_q, false, false },
        { FeatureId::SnippetManager, FeatureCategory::Utility, u"snippets"_q, u"Сниппеты"_q, u"Сохранённые шаблоны текста"_q, false, false },
        { FeatureId::TodoPerChat, FeatureCategory::Utility, u"todo_perchat"_q, u"Todo per chat"_q, u"Список задач per диалог"_q, false, false },
        { FeatureId::Reminder, FeatureCategory::Utility, u"reminder"_q, u"Напоминание на сообщение"_q, u"Напомнить через X времени"_q, false, false },
        { FeatureId::ExportHtmlJson, FeatureCategory::Utility, u"export_html"_q, u"Экспорт HTML/JSON"_q, u"Экспорт чата один клик"_q, false, false },
        { FeatureId::ImportVcard, FeatureCategory::Utility, u"import_vcard"_q, u"Импорт vCard"_q, u"Импорт контактов"_q, false, false },
        { FeatureId::RawTlDebug, FeatureCategory::Utility, u"raw_tl"_q, u"Сырой TL дебаг"_q, u"Показать сырой TL апдейта"_q, false, false },
        { FeatureId::NetworkStats, FeatureCategory::Utility, u"net_stats"_q, u"Статистика сети"_q, u"Оверлей скорость/пинг"_q, false, false },
        { FeatureId::ProxyQuickSwitch, FeatureCategory::Utility, u"proxy_switch"_q, u"Быстрый свитч прокси"_q, u"Быстро менять прокси"_q, false, false },
        { FeatureId::MultiAccountGesture, FeatureCategory::Utility, u"multi_gesture"_q, u"Жест переключения акков"_q, u"Свайп для смены аккаунта"_q, false, false },
        { FeatureId::PortableToggle, FeatureCategory::Utility, u"portable"_q, u"Портативный режим"_q, u"Тумбль portable"_q, false, false },
        { FeatureId::NoAutoUpdate, FeatureCategory::Utility, u"no_autoupdate"_q, u"Откл. автообновление"_q, u"Тумбль disable autoupdate"_q, false, false },

        // Security 171-180
        { FeatureId::PasscodeAutoLock, FeatureCategory::Security, u"passcode_lock"_q, u"Автоблок по паролю"_q, u"Таймер автоблока"_q, false, false },
        { FeatureId::PrivacyScreen, FeatureCategory::Security, u"privacy_screen"_q, u"Скрыть в переключателе задач"_q, u"Privacy screen в task switcher"_q, false, false },
        { FeatureId::ClearCacheOnExit, FeatureCategory::Security, u"clear_cache_exit"_q, u"Очищать кэш при выходе"_q, u"Авто-очистка"_q, false, false },
        { FeatureId::NoLinkPrefetch, FeatureCategory::Security, u"no_prefetch"_q, u"Откл. предзагрузку ссылок"_q, u"Не префетчить ссылки"_q, false, false },
        { FeatureId::SecretCheck, FeatureCategory::Security, u"secret_check"_q, u"Проверка секрет чатов"_q, u"Показать проверку безопасности"_q, false, false },
        { FeatureId::FingerprintVerify, FeatureCategory::Security, u"fingerprint"_q, u"Верификация по эмодзи"_q, u"Быстрая проверка контакта"_q, false, false },
        { FeatureId::TwoFaManager, FeatureCategory::Security, u"2fa_mgr"_q, u"Менеджер 2FA"_q, u"Управление 2FA"_q, false, false },
        { FeatureId::KillSessionsQuick, FeatureCategory::Security, u"kill_sessions"_q, u"Быстро кикнуть сессии"_q, u"One click terminate"_q, false, false },
        { FeatureId::QrLoginOnly, FeatureCategory::Security, u"qr_only"_q, u"Вход только по QR"_q, u"QR only mode"_q, false, false },
        { FeatureId::NoP2P, FeatureCategory::Security, u"no_p2p"_q, u"Скрыть IP в звонках"_q, u"Откл. P2P"_q, false, false },

        // Experimental 181-200
        { FeatureId::UnlimitedWidth, FeatureCategory::Experimental, u"unlimited_width"_q, u"Безлимит ширина"_q, u"Тумбль unlimitedMessageWidth"_q, false, false },
        { FeatureId::NoRounding, FeatureCategory::Experimental, u"no_rounding"_q, u"Без округления чисел"_q, u"Тумбль disableNumberRounding"_q, false, false },
        { FeatureId::TimeWithSeconds, FeatureCategory::Experimental, u"time_seconds"_q, u"Время с секундами"_q, u"Тумбль formatTimeWithSeconds"_q, false, false },
        { FeatureId::NoJumpNextChannel, FeatureCategory::Experimental, u"no_jump_channel"_q, u"Не прыгать к след. каналу"_q, u"Тумбль disableJumpToNextChannel"_q, false, false },
        { FeatureId::SnowEffect, FeatureCategory::Experimental, u"snow"_q, u"Снег"_q, u"Тумбль forceSnow"_q, false, false },
        { FeatureId::AltOpenAnimation, FeatureCategory::Experimental, u"alt_anim"_q, u"Альт анимация открытия"_q, u"Тумбль alternativeOpenAnimation"_q, false, false },
        { FeatureId::HidePhone, FeatureCategory::Experimental, u"hide_phone"_q, u"Скрыть телефон"_q, u"Тумбль hidePhoneNumber"_q, false, false },
        { FeatureId::IdDcInProfile, FeatureCategory::Experimental, u"id_dc_profile"_q, u"ID/DC в профиле"_q, u"Тумбль showIdAndDc"_q, false, false },
        { FeatureId::ZalgoFilter, FeatureCategory::Experimental, u"zalgo"_q, u"Зальго фильтр"_q, u"Фильтр Zalgo текста"_q, false, false },
        { FeatureId::SystemEmojiToggle, FeatureCategory::Experimental, u"system_emoji"_q, u"Системные эмодзи"_q, u"Тумбль useSystemEmoji"_q, false, false },
        { FeatureId::LargeEmojiToggle, FeatureCategory::Experimental, u"large_emoji"_q, u"Большие эмодзи"_q, u"Тумбль largeEmoji"_q, false, false },
        { FeatureId::ReplaceEmojiToggle, FeatureCategory::Experimental, u"replace_emoji"_q, u"Заменять эмодзи"_q, u"Тумбль replaceEmoji"_q, false, false },
        { FeatureId::SuggestEmojiToggle, FeatureCategory::Experimental, u"suggest_emoji"_q, u"Подсказывать эмодзи"_q, u"Тумбль suggestEmoji"_q, false, false },
        { FeatureId::PullNextChannel, FeatureCategory::Experimental, u"pull_next"_q, u"Потянуть к след. каналу"_q, u"Тумбль pullToNextChannel"_q, false, false },
        { FeatureId::SpellcheckerToggle, FeatureCategory::Experimental, u"spellcheck"_q, u"Проверка орфографии"_q, u"Тумбль spellchecker"_q, false, false },
        { FeatureId::AutoDictDownload, FeatureCategory::Experimental, u"auto_dict"_q, u"Авто словари"_q, u"Тумбль autoDownloadDictionaries"_q, false, false },
        { FeatureId::DeviceSpoof, FeatureCategory::Experimental, u"device_spoof"_q, u"Спуф модели устройства"_q, u"Кастом device model"_q, false, false },
        { FeatureId::HwAccelVideo, FeatureCategory::Experimental, u"hw_accel"_q, u"Аппаратное видео"_q, u"Тумбль hardwareAcceleratedVideo"_q, false, false },
        { FeatureId::ScreenReaderDisable, FeatureCategory::Experimental, u"screen_reader_off"_q, u"Откл. screen reader"_q, u"Тумбль screen reader"_q, false, false },
        { FeatureId::PluginHotReload, FeatureCategory::Experimental, u"hot_reload"_q, u"Hot reload плагинов"_q, u"Перезагрузка плагинов без рестарта"_q, true, false },
    };
    return v;
}

const FeatureMeta *FindFeature(FeatureId id) {
    for (const auto &f : AllFeatures()) if (f.id == id) return &f;
    return nullptr;
}
const FeatureMeta *FindFeatureByKey(const QString &key) {
    for (const auto &f : AllFeatures()) if (f.key == key) return &f;
    return nullptr;
}

bool IsFeatureEnabled(FeatureId id) {
    if (const auto *m = FindFeature(id)) {
        return Core::App().settings().readPref<bool>(
            ("custom_feat_" + m->key).toStdString(), m->defaultEnabled);
    }
    return false;
}
void SetFeatureEnabled(FeatureId id, bool enabled) {
    if (const auto *m = FindFeature(id)) {
        Core::App().settings().writePref<bool>(
            ("custom_feat_" + m->key).toStdString(), enabled);
    }
}
QString FeatureCategoryName(FeatureCategory c) {
    switch (c) {
    case FeatureCategory::Privacy: return u"Приватность"_q;
    case FeatureCategory::Message: return u"Сообщения"_q;
    case FeatureCategory::Dialog: return u"Чаты"_q;
    case FeatureCategory::Media: return u"Медиа"_q;
    case FeatureCategory::Voice: return u"Голос/Звонки"_q;
    case FeatureCategory::Ai: return u"ИИ"_q;
    case FeatureCategory::Appearance: return u"Внешний вид"_q;
    case FeatureCategory::Notify: return u"Уведомления"_q;
    case FeatureCategory::Utility: return u"Утилиты"_q;
    case FeatureCategory::Security: return u"Безопасность"_q;
    case FeatureCategory::Experimental: return u"Эксперимент"_q;
    }
    return u"Другое"_q;
}

} // namespace Custom
