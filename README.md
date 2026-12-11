# 🐶 La revanche de Snoopy

Jeu d'arcade-réflexion en **C**, en mode console Windows. Guide Snoopy dans une grille de 10×20, récupère les 4 oiseaux, évite la balle qui rebondit et les blocs piégés, le tout avant la fin du temps imparti.

![Langage](https://img.shields.io/badge/langage-C99-blue)
![Plateforme](https://img.shields.io/badge/plateforme-Windows%20(console)-lightgrey)
![Niveaux](https://img.shields.io/badge/niveaux-4-green)
![Projet](https://img.shields.io/badge/projet-acad%C3%A9mique-orange)

## Sommaire
- [Fonctionnalités](#fonctionnalités)
- [Règles du jeu](#règles-du-jeu)
- [Touches](#touches)
- [Les blocs](#les-blocs)
- [Niveaux et mots de passe](#niveaux-et-mots-de-passe)
- [Score](#score)
- [Installation et lancement](#installation-et-lancement)
- [Tests](#tests)
- [Format des fichiers](#format-des-fichiers)
- [Structure du projet](#structure-du-projet)
- [Choix de conception](#choix-de-conception)
- [Équipe](#équipe)

## Fonctionnalités

- 4 niveaux de difficulté croissante, chacun introduisant un nouveau type de bloc
- Balle qui rebondit en diagonale sur les bords et traverse tous les obstacles
- 3 vies, 120 secondes par niveau, compte à rebours avec pause
- Mots de passe pour reprendre à un niveau donné
- Sauvegarde et chargement de partie (fichier texte, un par joueur)
- Tableau des meilleurs scores
- Écran de règles, menu à 6 entrées, affichage coloré en console
- Ajout d'un niveau sans toucher au code : il suffit d'ajouter `niveau5.txt` et son mot de passe

## Règles du jeu

**But :** récupérer les 4 oiseaux du niveau en moins de 120 secondes.

- Vous avez **3 vies**. Une vie est perdue quand le **temps est écoulé**, quand la **balle** touche Snoopy, ou quand Snoopy marche sur un **bloc piégé**. Le niveau recommence alors.
- Plus de vies : **GAME OVER**.
- Snoopy se déplace d'une case à la fois.
- À la fin de chaque niveau, le **mot de passe du suivant** s'affiche.

## Touches

| Touche | Action |
|---|---|
| `W` `A` `S` `D` ou flèches | Déplacer Snoopy |
| `C` | Casser le bloc cassable devant Snoopy |
| `P` | Pause / reprise |
| `Shift` + `S` (S majuscule) | Sauvegarder (le nom est demandé), puis retour au menu |
| `Échap` | Retour au menu sans sauvegarder |

> Le `s` minuscule sert à descendre ; seul le `S` majuscule sauvegarde.

## Les blocs

| ID | Bloc | Comportement |
|---|---|---|
| 0 | Vide | Case libre |
| 1 | Cassable | Se casse avec `C` |
| 2 | Poussable à glissement | Glisse jusqu'au premier obstacle, une seule fois |
| 3 | Piégé | Mort instantanée |
| 4 | Invincible | Ni cassable, ni poussable |
| 5 | Apparition / disparition | Apparaît et disparaît toutes les 2 secondes |
| 6 | Poussable case par case | Se pousse d'une case, une seule fois |
| 7 | Snoopy | Position de départ |
| 8 | Oiseau | À ramasser (4 par niveau) |
| 9 | Balle | Rebondit en diagonale |

## Niveaux et mots de passe

| Niveau | Mot de passe | Nouveauté |
|---|---|---|
| 1 | `BEAGLE` | Blocs cassables (tutoriel) |
| 2 | `WOODSTOCK` | Blocs poussables (case par case et à glissement) |
| 3 | `LINUS` | Balle et blocs piégés |
| 4 | `CHARLIE` | Blocs invincibles et apparition / disparition |

Les mots de passe sont stockés dans `data/motsdepasse.txt` et ne tiennent compte ni de la casse ni des espaces.

## Score

```
score du niveau = temps restant × 100   (arrondi à l'entier le plus proche)
```

Les scores s'additionnent d'un niveau à l'autre. Seule la tentative réussie compte. La formule est écrite à un seul endroit : `calculerScoreNiveau()` dans `src/score.c`.

## Installation et lancement

**Prérequis :** Windows, [MinGW](https://www.mingw-w64.org/) (`gcc`) et `make` (`mingw32-make`). Le jeu utilise la console Windows (page de code 850) ; un terminal moderne (Terminal Windows 11) est recommandé pour les symboles.

```bash
git clone https://github.com/aissamzahid/snoopys-revenge.git
cd snoopys-revenge
mingw32-make        # ou make
snoopy.exe
```

> ⚠️ Lancez le jeu **depuis la racine du projet** : les chemins `data/` et `saves/` sont relatifs.

**Avec un IDE (CLion, Code::Blocks) :** ajouter `main.c` et `src/*.c` au projet, déclarer `include/` comme dossier d'inclusion, et régler le dossier de travail sur la racine du projet.

Autres commandes :

```bash
mingw32-make run     # compile puis lance le jeu
mingw32-make clean   # supprime les fichiers objets et l'exécutable
```

## Tests

Les modules de logique (plateau, niveaux, déplacements, blocs, balle, timer, score, mots de passe, sauvegarde) sont testés automatiquement, sans affichage ni clavier, grâce à une console factice (`tests/console_factice.c`).

```bash
mingw32-make test
```

Résultat attendu : `TOUS LES TESTS PASSENT`.

## Format des fichiers

**Niveau** (`data/niveaux/niveauN.txt`) : 10 lignes de 20 chiffres, sans séparateur, avec les identifiants du tableau des blocs ci-dessus.

**Mots de passe** (`data/motsdepasse.txt`) : une ligne par niveau, `numéro MOTDEPASSE`.

**Scores** (`data/scores.txt`) : une ligne par score, `nom points`.

**Sauvegarde** (`saves/<nom>.txt`) : fichier texte contenant le niveau, les vies, le score, le temps restant (avec décimales), la position et le regard de Snoopy, les oiseaux ramassés, la balle (position et direction) et le plateau restant. Un fichier corrompu ou un nom invalide est refusé proprement.

## Structure du projet

```
snoopys-revenge/
├── main.c              # Point d'entrée
├── include/            # Un .h par module + constantes.h et types.h
├── src/
│   ├── console.c       # Couche Windows : curseur, couleurs, clavier
│   ├── affichage.c     # Plateau, HUD, écrans de fin
│   ├── menu.c          # Menu principal
│   ├── plateau.c       # Accès sécurisé à la grille
│   ├── niveau.c        # Chargement et validation des niveaux
│   ├── snoopy.c        # Déplacements du joueur
│   ├── blocs.c         # Poussée, glissement, apparition
│   ├── balle.c         # Déplacement et rebonds
│   ├── timer.c         # Compte à rebours avec pause
│   ├── jeu.c           # Boucle de jeu et enchaînement des niveaux
│   ├── score.c         # Score et meilleurs scores
│   ├── motdepasse.c    # Mots de passe des niveaux
│   └── sauvegarde.c    # Sauvegarde et chargement
├── data/               # Niveaux, mots de passe, scores, règles
├── saves/              # Parties sauvegardées
├── tests/              # Tests automatiques de la logique
├── Makefile
└── README.md
```

## Choix de conception

- **Aucune variable globale** : tout l'état du jeu passe par un pointeur sur la structure `Partie`.
- **Aucune valeur « magique »** : toutes les constantes (dimensions, cadences, touches, chemins, couleurs) sont dans `constantes.h`.
- **Snoopy et la balle ne sont pas stockés dans la grille** : la balle peut ainsi traverser les blocs sans rien effacer.
- **Couche console isolée** : seul `console.c` dépend de Windows, ce qui permet de tester toute la logique avec une console factice.
- **Codes internes** : `10` (bloc d'apparition caché) et `11` (bloc déjà poussé, immobile) n'apparaissent jamais dans les fichiers de niveau.
- Compilation en `-std=c99 -Wall -Wextra`.

## Équipe

| Membre | Parties principales |
|---|---|
| Reda | Console, affichage, menu, `main.c`, Makefile, niveau 1 |
| Hamza | Plateau, niveaux, Snoopy, blocs, niveau 2 |
| Abdessamad | Balle, timer, boucle de jeu, niveau 3 |
| Aissam | Score, mots de passe, sauvegarde, niveau 4 |

Projet réalisé dans un cadre académique.
