/*
 * plateau.h
 * Matrice 2D du décor et accès sécurisé aux cases.
 */
#ifndef PLATEAU_H
#define PLATEAU_H

#include "types.h"

/* Remplit le plateau de cases vides. */
void initPlateau(Plateau *p);

/* Retour : 1 si pos est dans le plateau, 0 sinon. */
int estDansPlateau(Position pos);

/* Retour : l'identifiant de la case, ou ID_HORS_PLATEAU. */
int getCase(const Plateau *p, Position pos);

/* Écrit id dans la case. Retour : 1 si fait, 0 si hors plateau. */
int setCase(Plateau *p, Position pos, int id);

/* Cherche la première case contenant id. Retour : 1 si trouvée (résultat rempli), 0 sinon. */
int trouverPosition(const Plateau *p, int id, Position *resultat);

/* Retour : nombre de cases contenant id. */
int compterElements(const Plateau *p, int id);

/* Copie src dans dest. */
void copierPlateau(Plateau *dest, const Plateau *src);

/* Retour : la case voisine de pos dans la direction dir (peut être hors plateau). */
Position positionVoisine(Position pos, Direction dir);

/* Retour : 1 si les deux positions sont identiques. */
int positionsEgales(Position a, Position b);

#endif /* PLATEAU_H */
