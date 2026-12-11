/*
 * timer.h
 * Chronomètre du niveau avec pause. Ne dépend d'aucun autre module.
 */
#ifndef TIMER_H
#define TIMER_H

#include "types.h"

/* Retour : temps actuel en millisecondes (horloge du programme). */
double horlogeMs(void);

/* Démarre un chronomètre de dureeSecondes. */
void demarrerTimer(Timer *t, double dureeSecondes);

/* Retour : secondes écoulées depuis le démarrage (pauses exclues). */
double tempsEcoule(const Timer *t);

/* Retour : secondes restantes (jamais négatif), avec décimales. */
double tempsRestant(const Timer *t);

/* Fige le chronomètre (sans effet s'il est déjà en pause). */
void pauseTimer(Timer *t);

/* Relance le chronomètre (sans effet s'il tourne déjà). */
void reprendreTimer(Timer *t);

/* Force le temps restant (reprise d'une sauvegarde). */
void definirTempsRestant(Timer *t, double secondes);

#endif /* TIMER_H */
