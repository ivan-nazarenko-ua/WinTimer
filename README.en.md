# WinTimer

[Українська](README.md) | **English** | [Français](README.fr.md)

A small Qt 6 program for Windows that shuts the computer down at a given time or after a given period.

## Getting started

The program is not digitally signed and is built with MinGW, so on Windows it may trigger a false positive in Windows Defender (Microsoft Defender) or SmartScreen. This does not mean that it contains a virus: the source code is open, and you can build the program yourself.

## How to use

The program has two tabs with timer modes and a language tab:

- **"Shut down AT:"** — shut down at a specific time. The `08:00` … `22:00` buttons quickly set the time you need; the `-- : --` button sets `00:00`, that is, midnight.
- **"Shut down IN:"** — shut down after a period of time. The `30 min`, `45 min`, `1 h`, `1h 30 min`, `2 h` buttons set the duration; the `-- : --` button resets it to zero.
- **"Language"** — the interface language: Ukrainian, English or French. The language changes as soon as you press its button and is kept between launches. Ukrainian by default. While this tab is open, the timer controls are unavailable.

The time can be typed into the clock field or adjusted with the `+5 min`, `+10 min`, `+1 h` and `-5 min`, `-10 min`, `-1 h` buttons.

- **"Set"** — starts the timer. The previous timer, if there was one, is cancelled.
- **"Stop"** — cancels the scheduled shutdown.
- **"show confirmations"** — turns the messages shown after setting or stopping the timer on or off. The setting is kept between launches.

The timer is not set if less than 5 minutes are left before the shutdown.

## How it works

The program does not keep its own timer running in the background; it uses the standard Windows command:

- setting — `shutdown -s -t <seconds>`;
- cancelling — `shutdown -a`.

So once the timer is set, you can close the program: Windows will still shut the computer down at the scheduled time.

### Restoring the time on launch

After setting the timer, the program remembers (in the registry, via `QSettings`) the shutdown time and the system start time. On the next launch, if the saved time has not passed yet and the computer has not been restarted since, the program opens the "Shut down AT:" tab, shows that time on the clock, and puts the full shutdown date and time in the status bar.

## ⚠️ Important: a Windows limitation

Windows **provides no way to find out** whether a shutdown has been scheduled with the `shutdown` command, and for when, without cancelling the timer.

So the time the program shows on launch is only **its own record** of a timer it set itself. Because of this:

- if the timer was cancelled outside the program (for example, with `shutdown -a` in a console), the program will not know and will show a time that is no longer valid;
- WinTimer will not see a timer set manually with the `shutdown` command or by another program;
- if the computer was turned off and on again before the timer went off while Windows "Fast startup" is on, the system may not count this as a restart, and the program will show a time that is no longer valid.

If in doubt, just press "Set" again (the old timer will be replaced) or "Stop".

## License

This project is licensed under the [MIT License](LICENSE).

## Third-party notices and distribution

- [Qt](https://www.qt.io/) — application framework ([LGPL v3](licenses/lgpl-3.0.txt), which
  incorporates the [GPL v3](licenses/gpl-3.0.txt)); linked dynamically, the installer ships the official Qt 6.8.1
  libraries unmodified
- MinGW-w64 runtime in the installer — GCC runtime ([GPL v3](licenses/gpl-3.0.txt) with the
  [GCC Runtime Library Exception](licenses/GCC-exception-3.1.txt)), winpthreads ([MIT](licenses/winpthreads-COPYING.txt))

The libraries bundled inside Qt (zlib, libpng, libjpeg-turbo, FreeType, HarfBuzz, PCRE2 and others), their
copyrights, licenses and the link to Qt's source code are listed in
[licenses/THIRD-PARTY-NOTICES.txt](licenses/THIRD-PARTY-NOTICES.txt); the installer copies the `licenses` folder
next to the program. How to build the installer is described in [BUILD.en.md](BUILD.en.md).
