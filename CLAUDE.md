# CLAUDE.md

WinTimer is a small Qt 6 Widgets app for Windows that shuts the PC down at a given time
or after a given period. UI in Ukrainian (source language), English and French.

## Stack and layout

- Qt 6.8.1, MinGW 64-bit, CMake (Qt Creator project). C++17.
- `main.cpp` — app entry: window icon, UI language (none saved yet: Ukrainian, saved). Always starts on tab 0.
- `mainwindow.{h,cpp,ui}` — UI and slots (`on_<widget>_<signal>` auto-connections). Tabs of
  `timerMode`: 0 = at a time (`MODE_TIME`), 1 = after a period (`MODE_PERIOD`), 2 = Language
  (while it is open, all timer controls below the tabs are disabled, see `on_timerMode_currentChanged`).
- `winsleeptimer.{h,cpp}` — timer logic. Schedules via `shutdown -s -t <sec>`, cancels via
  `shutdown -a`. Remembers the scheduled time and the system boot time to restore it on the next launch.
- `settingsmanager.{h,cpp}` — all `QSettings` access (`"Nova30", "WinTimer"`, registry): warnings,
  language, scheduled shutdown. Don't use `QSettings` elsewhere.
- `i18n.{h,cpp}`, `translations/*.ts`, `flags/` — UI language (see below).
- `resources.qrc` — Qt resources (`:/icons/...`, `:/flags/...`). `WinTimer.rc` — Windows exe icon.
- `README.md` (Ukrainian), `README.en.md`, `README.fr.md` — user docs with a language switcher at the
  top; change all three together. `BUILD.md` — release/installer steps.
- `CMakeLists.txt` ends with `WinTimerOtherFiles`: non-built files listed so Qt Creator shows them.
  Add new docs/assets there (only files that are committed, or a fresh clone fails to configure).

## Building

Qt tools are not on `PATH` by default. From the project root:

```
$env:PATH = "C:\Qt\Tools\CMake_64\bin;C:\Qt\Tools\Ninja;C:\Qt\Tools\mingw1310_64\bin;C:\Qt\6.8.1\mingw_64\bin;$env:PATH"
cmake --build build\Desktop_Qt_6_8_1_MinGW_64_bit_Debug
```

Build dirs (`build/Desktop_Qt_6_8_1_MinGW_64_bit_{Debug,Release}`) are created by Qt Creator.
Run `WinTimer.exe` from there with `C:\Qt\6.8.1\mingw_64\bin` on `PATH`.
There are no tests. Do not press "Встановити" when checking the UI: it really schedules a shutdown.

## Styling gotchas

- At runtime on Windows 11 Qt uses the `windows11` style (follows the system dark/light
  theme). Designer previews the form with a different style, so the form can look different there.
- Do not put widget stylesheets in `mainwindow.ui` if they affect colors or text: Qt Creator's
  Designer renders widgets that have a stylesheet with Creator's own dark palette, so text
  becomes invisible on the light form. Set such stylesheets in code after `ui->setupUi(this)`
  (see `cbWarnings` and the language buttons in `mainwindow.cpp`).
- Custom indicator images are SVG (`icons/check.svg`); they rely on the `imageformats/qsvg.dll`
  plugin, which `windeployqt` deploys.

## Translations

- Source strings are Ukrainian; English and French come from `translations/wintimer_{en,fr}.ts`,
  compiled and embedded under `:/i18n` by `qt_add_translations`. Use `tr()` in `MainWindow`,
  `QCoreApplication::translate("WinSleepTimer", ...)` in the non-QObject timer.
- After adding or changing UI strings, from the project root (Qt `bin` on `PATH`):
  `lupdate -no-obsolete -locations none -source-language uk -target-language en main.cpp mainwindow.cpp mainwindow.h mainwindow.ui winsleeptimer.cpp i18n.cpp settingsmanager.cpp -ts translations/wintimer_en.ts`
  (same with `fr`), then fill in the new translations. Keep 0 unfinished.
- Times (`08:00`, `-- : --`, `hh:mm`), the "Language" tab title and the language names are `notr="true"`.
- Switching language: `I18n::apply` reinstalls translators; `MainWindow::changeEvent` calls
  `retranslateUi` and re-sets texts built in code (status bar, checked language button).

## Conventions

- Source UI strings and code comments are in Ukrainian; keep that.
- The user edits the form in Qt Creator; they close Designer before asking for changes to `.ui` files.
