/*
 * score.h
 * Calcul, cumul, fichier et affichage des scores.
 * Formule unique : Sniveau = temps restant x POINTS_PAR_SECONDE.
 */
#ifndef SCORE_H
#define SCORE_H

#include "types.h"

/* Retour : score du niveau, arrondi à l'entier le plus proche. */
int calculerScoreNiveau(double tempsRestant);

/* Ajoute scoreNiveau au total. */
void ajouterScore(int *total, int scoreNiveau);

/* Lit data/scores.txt. Retour : nombre d'entrées lues (0 si fichier absent). */
int chargerScores(EntreeScore tableau[], int max);

/* Ajoute une entrée à data/scores.txt. Retour : 1 si écrit. */
int sauverScore(const char *nom, int score);

/* Trie par score décroissant. */
void trierScores(EntreeScore tableau[], int n);

/* Écran des meilleurs scores (attend une touche). */
void afficherScores(void);

#endif /* SCORE_H */
