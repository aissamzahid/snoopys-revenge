# La revanche de Snoopy

Jeu en C, mode console Windows (page de code 850), sans graphique.

## Compiler et lancer

Avec MinGW (gcc) :

```
mingw32-make        # ou make
mingw32-make test   # tests automatiques des modules
snoopy.exe
```

Le jeu doit être lancé **depuis le dossier du projet** (chemins `data/` et `saves/` relatifs).
Avec CLion / Code::Blocks : ajouter `main.c` et `src/*.c`, le dossier `include/` dans les chemins d'inclusion, et régler le dossier de travail sur la racine du projet.

## Touches

| Touche | Action |
|---|---|
| W A S D ou flèches | déplacer Snoopy |
| C | casser le bloc cassable devant Snoopy |
| P | pause / reprise |
| Shift+S (S majuscule) | sauvegarder (nom demandé) puis retour au menu ; `s` minuscule sert à descendre |
| Échap | retour au menu sans sauvegarder |

## Niveaux et mots de passe

| Niveau | Mot de passe | Nouveauté |
|---|---|---|
| 1 | BEAGLE | blocs cassables (tutoriel) |
| 2 | WOODSTOCK | blocs poussables (case par case et à glissement) |
| 3 | LINUS | balle et blocs piégés |
| 4 | CHARLIE | blocs invincibles et apparition/disparition |

Les mots de passe sont dans `data/motsdepasse.txt` (insensibles à la casse et aux espaces).

## Score

`Sniveau = temps restant × 100`, arrondi à l'entier le plus proche, additionné de niveau en niveau.
Seule la tentative réussie compte. Formule écrite une seule fois dans `calculerScoreNiveau()` (`src/score.c`).

## Fichiers de niveau

`data/niveaux/niveauN.txt` : 10 lignes de 20 chiffres.
`0` vide, `1` cassable, `2` poussable auto, `3` piégé, `4` invincible, `5` apparition/disparition,
`6` poussable case par case, `7` Snoopy, `8` oiseau, `9` balle.
Ajouter `niveau5.txt` (et son mot de passe) suffit à ajouter un niveau.

## Sauvegarde

Fichier texte `saves/<nom>.txt` : niveau, vies, score, temps restant (avec décimales),
position et regard de Snoopy, oiseaux ramassés, balle (position et direction) et plateau restant.

## Structure

```
main.c          point d'entrée
include/        un .h par module + constantes.h et types.h
src/            console, affichage, menu, plateau, niveau, snoopy, blocs,
                balle, timer, jeu, score, motdepasse, sauvegarde
data/           niveaux, mots de passe, scores, règles
saves/          parties sauvegardées
```

Aucune variable globale : tout l'état passe par un pointeur sur `Partie`.
Snoopy et la balle ne sont pas stockés dans la matrice, ce qui permet à la balle
de traverser les blocs sans rien effacer.
Codes internes : `10` bloc d'apparition caché, `11` bloc déjà poussé (immobile).
