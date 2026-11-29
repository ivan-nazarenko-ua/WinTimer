# CLAUDE.md

WinTimer is a small Qt 6 Widgets app for Windows that shuts the PC down at a given time
or after a given period. The UI and user-facing texts are in Ukrainian.

## Stack and layout

- Qt 6.8.1, MinGW 64-bit, CMake (Qt Creator project). C++17.
- `main.cpp` — app entry, sets the window icon.
- `mainwindow.{h,cpp,ui}` — UI and slots (`on_<widget>_<signal>` auto-connections).
- `winsleeptimer.{h,cpp}` — timer logic. Schedules via `shutdown -s -t <sec>`, cancels via
  `shutdown -a`. Remembers the scheduled time and the system boot time in `QSettings`
  (`"Nova30", "WinTimer"`) to restore it on the next launch.
- `resources.qrc` — Qt resources (`:/icons/...`). `WinTimer.rc` — Windows exe icon.
- `README.md` — user docs (Ukrainian). `BUILD.md` — release/installer steps.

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
  (see `cbWarnings` in `mainwindow.cpp`).
- Custom indicator images are SVG (`icons/check.svg`); they rely on the `imageformats/qsvg.dll`
  plugin, which `windeployqt` deploys.

## Conventions

- User-facing strings and code comments are in Ukrainian; keep that.
- The user edits the form in Qt Creator; they close Designer before asking for changes to `.ui` files.
