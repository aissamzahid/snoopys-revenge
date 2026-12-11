/*
 * console.h
 * Couche basse Windows : curseur, couleurs, clavier non bloquant.
 * Ne dépend d'aucun autre module.
 */
#ifndef CONSOLE_H
#define CONSOLE_H

/* Prépare la console : page de code 850, titre, curseur masqué. */
void initConsole(void);

/* Remet la console dans un état normal avant de quitter. */
void terminerConsole(void);

/* Place le curseur en colonne x, ligne y (origine 0,0 en haut à gauche). */
void gotoxy(int x, int y);

/* Efface tout l'écran et replace le curseur en 0,0. */
void effacerEcran(void);

/* cacher = 1 masque le curseur, 0 l'affiche. */
void cacherCurseur(int cacher);

/* Écrit un caractère Unicode à la position du curseur (ex. 0x263B pour ☻).
   Sert pour les symboles que la page de code 850 n'affiche pas partout. */
void afficherUnicode(unsigned int codePoint);

/* Change la couleur du texte et du fond (constantes COULEUR_*). */
void setCouleur(int texte, int fond);

/* Revient au gris clair sur noir. */
void resetCouleur(void);

/* Lecture NON bloquante. Retour : TOUCHE_AUCUNE si rien,
   TOUCHE_HAUT/BAS/GAUCHE/DROITE pour les flèches, sinon le caractère tel quel (majuscule ou minuscule). */
int lireTouche(void);

/* Comme lireTouche mais attend qu'une touche soit pressée. */
int attendreTouche(void);

/* Vide les touches en attente. */
void viderClavier(void);

/* Met le programme en pause pendant ms millisecondes. */
void attendreMs(int ms);

/* Lit une ligne au clavier (avec ENTER), sans le '\n' ni espaces de fin.
   buffer : destination, taille : taille du buffer. Jamais de débordement. */
void lireLigne(char *buffer, int taille);

#endif /* CONSOLE_H */
