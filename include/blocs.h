/*
 * blocs.h
 * Comportement des blocs : poussables, piégés, apparition/disparition.
 */
#ifndef BLOCS_H
#define BLOCS_H

#include "types.h"

/* Retour : 1 si Snoopy peut marcher sur ce type de case. */
int estTraversable(int id);

/* Retour : 1 si le bloc peut encore être poussé (types 2 et 6). */
int estBlocPoussable(int id);

/* Retour : 1 si la case tue Snoopy au contact (type 3). */
int estPiege(int id);

/* Pousse le bloc situé en bloc dans la direction dir.
   Type 6 : une case. Type 2 : glisse jusqu'au premier obstacle.
   Après la poussée, le bloc devient ID_BLOC_POUSSE (plus poussable).
   Retour : 1 si le bloc a bougé, 0 sinon. */
int pousserBloc(Plateau *p, Position bloc, Direction dir);

/* Fait glisser un bloc type 2 jusqu'au premier obstacle. Retour : 1 si bougé. */
int glisserBlocAuto(Plateau *p, Position bloc, Direction dir);

/* Fait apparaître/disparaître tous les blocs type 5.
   Un bloc ne réapparaît jamais sur la case de Snoopy. */
void gererBlocsApparition(Plateau *p, Position snoopy);

#endif /* BLOCS_H */
