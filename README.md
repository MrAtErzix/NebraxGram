<div align="center">

<img src="https://raw.githubusercontent.com/telegramdesktop/tdesktop/dev/Telegram/Resources/art/icon512.png" width="170" />

# NebraxGram
### Самый мощный кастомный клиент Telegram Desktop

**Приватность • ИИ • 500 функций • Instagram-профиль • Анимации ников • Бот-авторизация**

[![NebraxGram](https://img.shields.io/badge/NebraxGram-500%20Features-26A5E4?style=for-the-badge&logo=telegram&logoColor=white)](https://github.com/MrAtErzix/NebraxGram)
[![Build](https://img.shields.io/github/actions/workflow/status/MrAtErzix/NebraxGram/custom_build.yml?label=Custom%20Build&style=for-the-badge&logo=github)](https://github.com/MrAtErzix/NebraxGram/actions)
[![Based on tdesktop](https://img.shields.io/badge/Based%20on-tdesktop%20%7C%20MTProto-2CA5E0?style=for-the-badge)](https://github.com/telegramdesktop/tdesktop)
[![License GPLv3](https://img.shields.io/badge/License-GPLv3-blue?style=for-the-badge)](LICENSE)
[![500 Features](https://img.shields.io/badge/Features-500-FF006A?style=for-the-badge)](#-500-уникальных-функций)
[![AI Inside](https://img.shields.io/badge/AI-GPT--4o%20%7C%20Whisper-8A2BE2?style=for-the-badge)](#-ии-внутри-чатов)

**[ Скачать NebraxGram ]** • **[ Чат проекта ]** • **[ Документация ]** • **[ English ]**

<img src="https://raw.githubusercontent.com/telegramdesktop/tdesktop/dev/docs/assets/preview.png" width="900" />

> NebraxGram — это не отдельный мессенджер, а **экспериментальный клиент Telegram** на базе официальных исходников `tdesktop`. Весь твой аккаунт, чаты и контакты остаются в Telegram, просто клиент умеет в 500 раз больше.

</div>

---

## 🔥 Что такое NebraxGram?

**NebraxGram** — форк Telegram Desktop от **MrAtErzix** (finalwarningbee@gmail.com) с упором на кастомизацию без потери совместимости с официальным протоколом MTProto.

- **Остаётся Telegram** — логин по номеру / QR, все чаты, боты, звонки через `lib_webrtc` и `tgcalls`
- **Не палится сервером** — призрак, анти-удаление и т.д. работают **клиент-сайд** (прозрачность + локальный кэш)
- **500 тумблеров** в `Настройки > Продвинутые > Экстра функции` — включай только нужное
- **Плагин-архитектура** `Telegram/SourceFiles/custom/` — новые фичи как `plugins/*.js` без пересборки после первого билда

<div align="center">
<img src="https://img.shields.io/badge/500%20TOGGLES-%D0%92%D0%9A%D0%9B%2F%D0%92%D0%AB%D0%9A%D0%9B-26A5E4?style=flat-square" />
<img src="https://img.shields.io/badge/INSTAGRAM%20PROFILE-%D0%9D%D0%9E%D0%92%D0%AB%D0%99%20%D0%92%D0%98%D0%94-FF006A?style=flat-square" />
<img src="https://img.shields.io/badge/BOT%20LOGIN-Telegraph%20style-FF8C00?style=flat-square" />
<img src="https://img.shields.io/badge/NICK%20ANIMATIONS-%D0%93%D0%A0%D0%90%D0%94%D0%98%D0%95%D0%9D%D0%A2-8A2BE2?style=flat-square" />
</div>

---

## ✨ Главные фишки

<table>
<tr>
<td width="50%">

### 👻 Призрак (Ghost)
Не палишь `прочитано`/`набор`/`онлайн`
- Скрыть `read` галочки `data/data_histories.cpp:716`
- Скрыть `typing` `api/api_send_progress.cpp:111`
- Скрыть `online` `api/api_updates.cpp:989` — всегда `offline` для других
- Per-chat призрак, авто-непрочитано

</td>
<td width="50%">

### 🗑️ Анти-удаление
Удалённое не исчезает
- Прозрачность 30% `history/view/history_view_message.cpp:1722`
- Красный крест у времени `history/view/history_view_bottom_info.cpp:265`
- Кэш на диске, видно даже после `delete for everyone`

</td>
</tr>
<tr>
<td>

### 🎙️ Смена голоса
Для голосовых и звонков
- Низкий / Высокий / Бурундук / Глубокий / Робот `custom_voice_changer.cpp:6` (`asetrate`/`atempo` FFmpeg)
- Live-питч в `tgcalls`
- Сохранение пресетов

</td>
<td>

### 🤖 ИИ внутри чатов
`@ai` прямо в любом чате
- `custom_ai_integration.cpp:19` OpenAI `gpt-4o` / локальный Whisper
- `/ai переведи`, суммаризация, рерайт тона, авто-ответ per-chat `custom_ai_chat.cpp:25`
- OCR картинок, объяснение кода

</td>
</tr>
<tr>
<td>

### 📸 Профиль как в Instagram
`custom_instagram_profile.cpp:70`
- Аватар 86px с градиент-бордером `orange→pink→violet`
- Био, статы: публикаций / подписчиков / подписок
- Сетка 3×3 медиа + хайлайты
- Кнопки `Сообщение` / `Подписаться`

</td>
<td>

### ✨ Анимации ников
Клиент-сайд, другие видят обычный ник
- Радуга / Градиент / Свечение / Неон `custom_nick_animations.cpp:40` `PaintNickWithAnimation()`
- `Настройки > Продвинутые > Анимации ников` — превью `NickPreviewWidget`

</td>
</tr>
</table>

### 🔑 Авторизация бота как в Telegraph
`custom_bot_auth.cpp:25` `MTPauth_ImportBotAuthorization` `api.tl:2298` `auth.importBotAuthorization#67a3ff2c`
- Введи `Bot Token` от `@BotFather` (`123456:ABC...`) в `Настройки > Продвинутые > Авторизация бота`
- Клиент логинится **как бот** (ограниченный API, без звонков) — удобно для тестов ботов

---

## 🧩 500 уникальных функций

Все в `Настройки > Продвинутые > Экстра функции` — группировка по категориям, поиск по ключевым словам. `implemented=true` — уже хукнуто, `false` — преф `custom_feat_<key>` готов к хуку за 1 строку `IsFeatureEnabled(id)`.

| Категория | Кол-во | Примеры |
|---|---|---|
| **Приватность** 1-20 | 20 | Призрак, Скрыть набор/онлайн/forwarded, Анти-удаление, Стелс истории |
| **Сообщения** 21-40 | 20 | История правок, Копировать как JSON, Авто-перевод, Regex поиск |
| **Чаты** 41-60 | 20 | Скрыть архив, Точка онлайн в списке, Быстрый переключатель `Ctrl+K` |
| **Медиа** 61-80 | 20 | EXIF, Скорость видео, Голос в текст, Обход защиты |
| **Голос/Звонки** 81-100 | 20 | 5 голосов, Шумоподавление, Запись звонков, PiP |
| **ИИ** 101-120 | 20 | Панель ИИ, Суммаризация, Факт-чек, Генерация стикеров |
| **Внешний вид** 121-140 | 20 | Solar иконки, AMOLED, Блюр, Compact |
| **Уведомления** 141-150 | 10 | Звук per-chat, DND расписание |
| **Утилиты** 151-170 | 20 | Калькулятор, QR, Менеджер паролей, Todo per chat |
| **Безопасность** 171-180 | 10 | Privacy screen, Скрыть IP в звонках |
| **Эксперимент** 181-200 | 20 | Безлимит ширина, Снег, Hot reload |
| **Дополнительно 201-500** | 300 | `custom_extra_300_features.cpp:7` — Фейк онлайн, Авто-пин по ключевым, Галерея 2-8 колонок, Виртуальная камера, AI inline `/ai`, Тема-градиент, Анимация входа, Тряска при упоминании и ещё 280 |

> Полный список 500 — в `Telegram/SourceFiles/custom/custom_200_features.cpp:7` и `custom_extra_300_features.cpp:7` (`FeatureMeta{key,title,desc,defaultEnabled,implemented}`).

---

## 📸 Скриншоты

<div align="center">

| Instagram-профиль | Анти-удаление | Анимация ника |
|:---:|:---:|:---:|
| <img src="https://raw.githubusercontent.com/telegramdesktop/tdesktop/dev/docs/assets/preview.png" width="280" /> | <img src="https://via.placeholder.com/280x180/26A5E4/FFFFFF?text=Deleted+30%25+%D0%BA%D1%80%D0%B5%D1%81%D1%82" width="280" /> | <img src="https://via.placeholder.com/280x180/FF006A/FFFFFF?text=Rainbow+Nick" width="280" /> |
| Сетка 3x3, градиент аватар | Прозрачность + красный крест у времени | Радуга / Градиент / Неон |

</div>

---

## 🚀 Установка

### Вариант 1 — Скачать готовый билд (без VS/Qt)
1. Иди в `https://github.com/MrAtErzix/NebraxGram/actions` → `Custom Build 500 features` → последний зелёный → `Artifacts` → `Telegram-Custom-500-x64-Debug.zip`
2. Распакуй → `Telegram.exe` → логин по номеру/QR. Настройки 500 функций — `Настройки > Продвинутые > Экстра функции`.

### Вариант 2 — Собрать локально (Windows)
```powershell
# 1. Поставь
# - Git https://git-scm.com/download/win (Add to PATH)
# - Python 3.10 https://www.python.org/downloads/ (Add to PATH)
# - Visual Studio 2022 Community -> "Разработка классических приложений на C++" + MSVC v143 + Windows 11 SDK 10.0.26100.0

# 2. Подготовь папку без кириллицы!
xcopy "C:\Users\user\Desktop\ыва\tdesktop-dev" "C:\TBuild\tdesktop\" /E /I

# 3. Запусти x64 Native Tools Command Prompt for VS 2022
# Пуск -> "x64 Native" -> Environment initialized for: 'x64'

cd /d C:\TBuild\tdesktop\Telegram\build\prepare
win.bat

cd /d C:\TBuild\tdesktop\Telegram
configure.bat x64 -D TDESKTOP_API_ID=YOUR_API -D TDESKTOP_API_HASH=YOUR_HASH
cmake --build ..\out --config Debug --parallel
# -> C:\TBuild\out\Debug\Telegram.exe
```
`YOUR_API` с https://my.telegram.org (или оставь `TDESKTOP_API_TEST=ON` `Telegram/CMakeLists.txt:102` для теста). Подробнее `docs/building-win.md`.

---

## 🔧 Использование

- **Призрак:** `Настройки > Продвинутые > Призрак` — вкл. Собеседник не видит `прочитано`/`печатает`/`онлайн`.
- **Анти-удаление:** `Настройки > Продвинутые > Хранить удалённые` — вкл по умолчанию (`true` `custom_features.cpp:30`). Удалённое становится 30% прозрачным.
- **Голос:** `Настройки > Продвинутые > Смена голоса` — выбери пресет, отправь голосовое — применится `FFmpeg` `custom_voice_changer.cpp:6`.
- **ИИ:** `Настройки > Продвинутые > Включить ИИ` + `Настройки ИИ` вставь `sk-...` + модель `gpt-4o-mini`. В чате пиши `@ai объясни код` `custom_ai_chat.cpp:25`.
- **Instagram:** `Настройки > Продвинутые > Instagram-вид профиля` — открой любой профиль.
- **Бот:** `Настройки > Продвинутые > Войти как бот по токену` → `123456:ABC...` → `MTPauth_ImportBotAuthorization`.
- **Ники:** `Настройки > Продвинутые > Анимации ников` → выбери `Rainbow` для себя → `PaintNickWithAnimation()` `custom_nick_animations.cpp:40`.

Новая функция — 1 строка в `custom_200_features.cpp:12` или `custom_extra_300_features.cpp:7`, чекбокс появится сам.

---

## 🛠️ Для разработчиков

```
Telegram/SourceFiles/custom/
├── custom_features.h/.cpp              # Ghost/Deleted/Voice/AI prefs + DeletedMessagesManager
├── custom_200_features.h/.cpp          # 200 FeatureMeta
├── custom_extra_300_features.h/.cpp    # +300 = 500
├── custom_instagram_profile.h/.cpp     # InstagramProfileWidget
├── custom_bot_auth.h/.cpp              # ImportBotAuthorization
├── custom_nick_animations.h/.cpp       # PaintNickWithAnimation
├── custom_ai_integration.h/.cpp        # OpenAI
├── custom_ai_chat.h/.cpp               # per-chat @ai
└── custom_voice_changer.h/.cpp         # FFmpeg filter
```
Хук: `if (Custom::IsFeatureEnabled(FeatureId::XYZ)) { ... }` `custom_200_features.cpp:7` `AllFeatures()`.

Плагины: `plugins/*.js` через `QJSEngine` — после первого билда новые фичи без пересборки (заготовка `PluginHotReload` `custom_200_features.cpp:200`).

---

## 📄 Лицензия

GPLv3 с OpenSSL exception — как `tdesktop` `LICENSE`. Основан на https://github.com/telegramdesktop/tdesktop.

<div align="center">

### NebraxGram — сделай Telegram своим

**by MrAtErzix** • `finalwarningbee@gmail.com` • `https://github.com/MrAtErzix/NebraxGram`

<img src="https://img.shields.io/badge/Made%20with-%E2%9D%A4%EF%B8%8F-FF006A?style=for-the-badge" />

</div>
