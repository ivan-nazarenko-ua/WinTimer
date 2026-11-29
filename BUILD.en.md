# Building the WinTimer installer

[Українська](BUILD.md) | **English** | [Français](BUILD.fr.md)

1. For a new release, change the version in three places: `project(... VERSION ...)` in `CMakeLists.txt`,
   `WT_VERSION` and `WT_VERSION_STR` in `WinTimer.rc`, `MyAppVersion` in `wintimer.iss`.
2. Make a Release build with Qt Creator.
3. Create the folder `.\build\dist` (or delete everything in it if it already exists).
4. Copy `WinTimer.exe` from the folder Qt Creator put it in to `.\build\dist`.
5. Open a terminal and go to `.\build\dist`.
6. Run:
   ```
   windeployqt --release --no-opengl-sw --no-system-d3d-compiler .\WinTimer.exe
   ```
   The program needs neither Mesa's software OpenGL nor the D3D shader compiler, and their licenses are not in
   `licenses\THIRD-PARTY-NOTICES.txt`.
7. If Qt, MinGW or the set of files in `.\build\dist` changed, regenerate `licenses\THIRD-PARTY-NOTICES.txt`
   (from the project's root folder; needs Python 3.8+ and an internet connection):
   ```
   python tools\gen_third_party_notices.py
   ```
   It also warns about files in `.\build\dist` the notices don't cover.
8. Open the script `wintimer.iss` in the project's root folder in [Inno Setup](https://jrsoftware.org/isinfo.php)
   and compile it (the script was made and tested with Inno Setup 7.1.1). The installer appears as
   `.\build\wintimer-setup.exe`.

The installer offers three choices: the full version for the current user only, the full version for all users
(the installer restarts itself with administrator rights) and the portable version. The portable version differs
only in that it can go into any folder and is not registered in Windows (no uninstaller, no entry in the list of
installed apps, no shortcuts). `/PORTABLE` on the command line picks the portable version right away.
