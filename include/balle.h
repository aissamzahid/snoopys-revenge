/*
 * balle.h
 * Balle : diagonale, rebond sur les bords, traverse les blocs.
 */
#ifndef BALLE_H
#define BALLE_H

#include "types.h"

/* Initialise la balle en pos, direction bas-droite. active = 0 : pas de balle. */
void initBalle(Balle *b, Position pos, int active);

/* Inverse la direction si la prochaine case sort du plateau. */
void rebondir(Balle *b);

/* Avance la balle d'une case en diagonale (avec rebond). */
void deplacerBalle(Balle *b);

/* Retour : 1 si la balle est sur la case de Snoopy. */
int collisionBalleSnoopy(const Balle *b, Position snoopy);

#endif /* BALLE_H */
