# Construction de l'installateur de WinTimer

[Українська](BUILD.md) | [English](BUILD.en.md) | **Français**

1. Pour une nouvelle version, changer le numéro de version à trois endroits : `project(... VERSION ...)` dans
   `CMakeLists.txt`, `WT_VERSION` et `WT_VERSION_STR` dans `WinTimer.rc`, `MyAppVersion` dans `wintimer.iss`.
2. Faire une compilation Release avec Qt Creator.
3. Créer le dossier `.\build\dist` (ou en supprimer tout le contenu s'il existe déjà).
4. Copier `WinTimer.exe` depuis le dossier où Qt Creator l'a placé vers `.\build\dist`.
5. Ouvrir un terminal et aller dans `.\build\dist`.
6. Exécuter :
   ```
   windeployqt --release --no-opengl-sw --no-system-d3d-compiler .\WinTimer.exe
   ```
   Le programme n'a besoin ni de l'OpenGL logiciel de Mesa ni du compilateur de shaders D3D, et leurs licences
   ne figurent pas dans `licenses\THIRD-PARTY-NOTICES.txt`.
7. Si Qt, MinGW ou l'ensemble des fichiers de `.\build\dist` ont changé, régénérer
   `licenses\THIRD-PARTY-NOTICES.txt` (depuis le dossier racine du projet ; nécessite Python 3.8+ et une
   connexion Internet) :
   ```
   python tools\gen_third_party_notices.py
   ```
   Il signale aussi les fichiers de `.\build\dist` que les mentions ne couvrent pas.
8. Ouvrir le script `wintimer.iss` du dossier racine du projet dans [Inno Setup](https://jrsoftware.org/isinfo.php)
   et le compiler (le script a été créé et testé avec Inno Setup 7.1.1). L'installateur apparaît sous le nom
   `.\build\wintimer-setup.exe`.

L'installateur propose trois choix : la version complète pour l'utilisateur actuel seulement, la version complète
pour tous les utilisateurs (l'installateur se relance avec des droits d'administrateur) et la version portable.
La version portable ne diffère que par le fait qu'elle peut aller dans n'importe quel dossier et qu'elle n'est pas
enregistrée dans Windows (pas de programme de désinstallation, pas d'entrée dans la liste des applications
installées, pas de raccourcis). `/PORTABLE` sur la ligne de commande choisit directement la version portable.
