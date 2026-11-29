# Збірка інсталятора WinTimer

**Українська** | [English](BUILD.en.md) | [Français](BUILD.fr.md)

1. Якщо це новий реліз — змінити версію в трьох місцях: `project(... VERSION ...)` у `CMakeLists.txt`,
   `WT_VERSION` і `WT_VERSION_STR` у `WinTimer.rc`, `MyAppVersion` у `wintimer.iss`.
2. Зробити релізний білд засобами Qt Creator.
3. Створити папку `.\build\dist` (або видалити весь її вміст, якщо така папка вже існує).
4. Скопіювати `WinTimer.exe` з тієї папки, куди його поклав Qt Creator, у папку `.\build\dist`.
5. Запустити термінал і зайти в папку `.\build\dist`.
6. Виконати команду:
   ```
   windeployqt --release --no-opengl-sw --no-system-d3d-compiler .\WinTimer.exe
   ```
   Програмний OpenGL з Mesa і компілятор шейдерів D3D програмі не потрібні, а їхніх ліцензій немає в
   `licenses\THIRD-PARTY-NOTICES.txt`.
7. Якщо оновилися Qt, MinGW або набір файлів у `.\build\dist` — перегенерувати `licenses\THIRD-PARTY-NOTICES.txt`
   командою (з кореневої папки проєкту; потрібні Python 3.8+ та інтернет):
   ```
   python tools\gen_third_party_notices.py
   ```
   Вона також попередить про файли в `.\build\dist`, яких немає в notices.
8. Відкрити скрипт `wintimer.iss` у кореневій папці проєкту в [Inno Setup](https://jrsoftware.org/isinfo.php)
   і скомпілювати його (скрипт створено й перевірено в Inno Setup 7.1.1). Інсталятор з'явиться як
   `.\build\wintimer-setup.exe`.

Інсталятор пропонує три варіанти: повна версія лише для себе, повна версія для всіх користувачів
(інсталятор перезапускається з правами адміністратора) і портабл-версія. Портабл-версія відрізняється
лише тим, що її можна поставити в будь-яку папку і вона не реєструється у Windows (немає деінсталятора,
запису в списку програм і ярликів). Ключ `/PORTABLE` у командному рядку одразу вибирає портабл-версію.
