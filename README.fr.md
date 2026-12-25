# WinTimer

[Українська](README.md) | [English](README.en.md) | **Français**

Un petit programme Qt 6 pour Windows qui éteint l'ordinateur à une heure donnée ou après un délai donné.

## Lancement

Le programme n'est pas signé numériquement et il est compilé avec MinGW ; sous Windows, il peut donc déclencher une fausse alerte de Windows Defender (Microsoft Defender) ou de SmartScreen. Cela ne signifie pas qu'il contient un virus : son code source est ouvert et vous pouvez le compiler vous-même.

## Utilisation

Le programme comporte deux onglets de modes du minuteur et un onglet de choix de la langue :

- **« Éteindre À : »** — extinction à une heure précise. Les boutons `08:00` … `22:00` règlent rapidement l'heure voulue ; le bouton `-- : --` règle `00:00`, c'est-à-dire minuit.
- **« Éteindre DANS : »** — extinction après un délai. Les boutons `30 min`, `45 min`, `1 h`, `1 h 30 min`, `2 h` règlent la durée ; le bouton `-- : --` la remet à zéro.
- **« Language »** — la langue de l'interface : ukrainien, anglais ou français. La langue change dès que l'on appuie sur son bouton et elle est conservée entre les lancements. Par défaut, l'ukrainien. Tant que cet onglet est ouvert, les commandes du minuteur sont indisponibles.

L'heure peut être saisie dans le champ de l'horloge ou ajustée avec les boutons `+5 min`, `+10 min`, `+1 h` et `-5 min`, `-10 min`, `-1 h`.

- **« Régler »** — démarre le minuteur. Le minuteur précédent, s'il y en avait un, est annulé.
- **« Annuler »** — annule l'extinction prévue.
- **« afficher les confirmations »** — active ou désactive les messages affichés après le réglage ou l'annulation du minuteur. Ce réglage est conservé entre les lancements.

Le minuteur n'est pas réglé s'il reste moins de 5 minutes avant l'extinction.

## Fonctionnement

Le programme ne fait pas tourner son propre minuteur en arrière-plan ; il utilise la commande standard de Windows :

- réglage — `shutdown -s -t <secondes>` ;
- annulation — `shutdown -a`.

Une fois le minuteur réglé, on peut donc fermer le programme : Windows éteindra quand même l'ordinateur à l'heure prévue.

### Restauration de l'heure au lancement

Après le réglage du minuteur, le programme mémorise (dans le registre, via `QSettings`) l'heure d'extinction et l'heure de démarrage du système. Au lancement suivant, si l'heure enregistrée n'est pas encore passée et que l'ordinateur n'a pas redémarré depuis, le programme ouvre l'onglet « Éteindre À : », affiche cette heure sur l'horloge et indique dans la barre d'état la date et l'heure complètes de l'extinction.

## ⚠️ Important : une limitation de Windows

Windows **n'offre aucun moyen de savoir** si une extinction a été programmée avec la commande `shutdown`, ni pour quand, sans annuler le minuteur.

L'heure que le programme affiche au lancement n'est donc que **son propre enregistrement** d'un minuteur qu'il a lui-même réglé. Par conséquent :

- si le minuteur a été annulé en dehors du programme (par exemple avec `shutdown -a` dans une console), le programme ne le saura pas et affichera une heure qui n'est plus valable ;
- WinTimer ne verra pas un minuteur réglé manuellement avec la commande `shutdown` ou par un autre programme ;
- si l'ordinateur a été éteint puis rallumé avant l'heure du minuteur alors que le « Démarrage rapide » de Windows est activé, le système peut ne pas considérer cela comme un redémarrage, et le programme affichera une heure qui n'est plus valable.

En cas de doute, appuyez simplement de nouveau sur « Régler » (l'ancien minuteur sera remplacé) ou sur « Annuler ».

## Licence

Ce projet est distribué sous la [licence MIT](LICENSE).

## Mentions de tiers et distribution

- [Qt](https://www.qt.io/) — framework de l'application ([LGPL v3](licenses/lgpl-3.0.txt), qui
  intègre la [GPL v3](licenses/gpl-3.0.txt)) ; liée dynamiquement, l'installateur contient les bibliothèques
  officielles de Qt 6.8.1 sans modification
- Environnement d'exécution MinGW-w64 dans l'installateur — runtime GCC ([GPL v3](licenses/gpl-3.0.txt) avec la
  [GCC Runtime Library Exception](licenses/GCC-exception-3.1.txt)), winpthreads ([MIT](licenses/winpthreads-COPYING.txt))

Les bibliothèques intégrées à Qt (zlib, libpng, libjpeg-turbo, FreeType, HarfBuzz, PCRE2 et d'autres), leurs
copyrights, leurs licences et le lien vers le code source de Qt figurent dans
[licenses/THIRD-PARTY-NOTICES.txt](licenses/THIRD-PARTY-NOTICES.txt) ; l'installateur copie le dossier `licenses` à
côté du programme. La construction de l'installateur est décrite dans [BUILD.fr.md](BUILD.fr.md).
