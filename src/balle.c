/*
 * balle.c
 * La balle n'est pas dans la matrice : elle traverse donc tout
 * sans jamais effacer une case.
 */
#include "balle.h"
#include "plateau.h"

void initBalle(Balle *b, Position pos, int active)
{
    b->pos = pos;
    b->dLigne = DIRECTION_BALLE_INITIALE;
    b->dColonne = DIRECTION_BALLE_INITIALE;
    b->active = active;
}

void rebondir(Balle *b)
{
    int ligneSuivante = b->pos.ligne + b->dLigne;
    int colonneSuivante = b->pos.colonne + b->dColonne;

    if (ligneSuivante < 0 || ligneSuivante >= LIGNES) {
        b->dLigne = -b->dLigne;
    }
    if (colonneSuivante < 0 || colonneSuivante >= COLONNES) {
        b->dColonne = -b->dColonne;
    }
}

void deplacerBalle(Balle *b)
{
    if (!b->active) {
        return;
    }
    rebondir(b);
    b->pos.ligne += b->dLigne;
    b->pos.colonne += b->dColonne;
}

int collisionBalleSnoopy(const Balle *b, Position snoopy)
{
    return b->active && positionsEgales(b->pos, snoopy);
}
