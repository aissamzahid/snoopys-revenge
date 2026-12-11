/*
 * sauvegarde.h
 * Sauvegarde et chargement d'une partie (fichier texte dans saves/).
 */
#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H

#include "types.h"

/* Retour : 1 si nom ne contient que lettres, chiffres, '_' ou '-' (1 à 31 caractères). */
int nomSauvegardeValide(const char *nom);

/* Écrit saves/<nom>.txt : niveau, vies, score, temps restant, Snoopy,
   balle et plateau restant. Retour : 1 si réussi. */
int sauvegarderPartie(const Partie *p, const char *nom);

/* Relit saves/<nom>.txt et restaure tout l'état.
   p n'est modifié que si le fichier est entièrement valide. Retour : 1 si réussi. */
int chargerPartie(Partie *p, const char *nom);

#endif /* SAUVEGARDE_H */
