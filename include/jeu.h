/*
 * jeu.h
 * Boucle de jeu, vies, pause, enchaînement des niveaux.
 */
#ifndef JEU_H
#define JEU_H

#include "types.h"

/* Nouvelle partie au niveau 1, 3 vies, score 0. */
void lancerNouvellePartie(void);

/* Nouvelle partie directement au niveau numero (accès par mot de passe). */
void lancerPartieAuNiveau(int numero);

/* Continue une partie chargée depuis une sauvegarde. */
void reprendrePartie(Partie *p);

#endif /* JEU_H */
