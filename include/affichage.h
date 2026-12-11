/*
 * affichage.h
 * Plateau, HUD, règles et écrans de fin.
 */
#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "types.h"

/* Efface l'écran et affiche un titre encadré. */
void afficherTitre(const char *titre);

/* Écran de jeu complet : cadre, plateau, HUD, touches. */
void afficherEcranJeu(const Partie *p);

/* Cadre autour du plateau. */
void afficherCadre(void);

/* Redessine les 10 lignes du plateau (décor + Snoopy + balle). */
void afficherPlateau(const Partie *p);

/* Vies, score, temps, oiseaux, niveau et barre de temps. */
void afficherHUD(const Partie *p);

/* Rappel des touches sous le plateau. */
void afficherTouches(void);

/* Message sous le plateau, puis attend une touche. */
void afficherMessage(const char *message);

/* Question sous le plateau (sans attente) : suivie d'un lireLigne. */
void afficherInvite(const char *question);

/* Écran des règles (lu dans data/regles.txt). */
void afficherRegles(void);

/* Écrans de fin (attendent une touche). */
void afficherGameOver(int score);
void afficherVictoire(int score);
void afficherNiveauTermine(int niveauFini, int scoreNiveau, int scoreTotal,
                           int niveauSuivant, const char *motDePasse);

#endif /* AFFICHAGE_H */
