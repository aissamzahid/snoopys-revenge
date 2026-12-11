/*
 * snoopy.h
 * Déplacement du joueur, ramassage des oiseaux, casse des blocs.
 */
#ifndef SNOOPY_H
#define SNOOPY_H

#include "types.h"

/* Place Snoopy sur sa case de départ, 0 oiseau, regard vers la droite. */
void initSnoopy(Snoopy *s, Position depart);

/* Déplace Snoopy d'une case dans dir (pousse un bloc si possible).
   Retour : DEPLACEMENT_OK, DEPLACEMENT_BLOQUE ou DEPLACEMENT_MORT (piège). */
ResultatDeplacement deplacerSnoopy(Plateau *p, Snoopy *s, Direction dir);

/* Ramasse l'oiseau sous Snoopy s'il y en a un. Retour : 1 si ramassé. */
int ramasserOiseau(Plateau *p, Snoopy *s);

/* Casse le bloc cassable situé devant Snoopy (direction du regard).
   Retour : 1 si un bloc a été cassé. */
int casserBloc(Plateau *p, const Snoopy *s);

/* Retour : 1 si les 4 oiseaux sont ramassés. */
int tousOiseauxRamasses(const Snoopy *s);

#endif /* SNOOPY_H */
