/*
 * plateau.c
 * Matrice 2D du décor. Tout accès passe par getCase / setCase.
 */
#include "plateau.h"

void initPlateau(Plateau *p)
{
    int l, c;

    for (l = 0; l < LIGNES; l++) {
        for (c = 0; c < COLONNES; c++) {
            p->cases[l][c] = ID_VIDE;
        }
    }
}

int estDansPlateau(Position pos)
{
    return pos.ligne >= 0 && pos.ligne < LIGNES
        && pos.colonne >= 0 && pos.colonne < COLONNES;
}

int getCase(const Plateau *p, Position pos)
{
    if (!estDansPlateau(pos)) {
        return ID_HORS_PLATEAU;
    }
    return p->cases[pos.ligne][pos.colonne];
}

int setCase(Plateau *p, Position pos, int id)
{
    if (!estDansPlateau(pos)) {
        return 0;
    }
    p->cases[pos.ligne][pos.colonne] = id;
    return 1;
}

int trouverPosition(const Plateau *p, int id, Position *resultat)
{
    Position pos;

    for (pos.ligne = 0; pos.ligne < LIGNES; pos.ligne++) {
        for (pos.colonne = 0; pos.colonne < COLONNES; pos.colonne++) {
            if (getCase(p, pos) == id) {
                *resultat = pos;
                return 1;
            }
        }
    }
    return 0;
}

int compterElements(const Plateau *p, int id)
{
    int l, c, total = 0;

    for (l = 0; l < LIGNES; l++) {
        for (c = 0; c < COLONNES; c++) {
            if (p->cases[l][c] == id) {
                total++;
            }
        }
    }
    return total;
}

void copierPlateau(Plateau *dest, const Plateau *src)
{
    *dest = *src;
}

Position positionVoisine(Position pos, Direction dir)
{
    switch (dir) {
        case DIR_HAUT:   pos.ligne--;   break;
        case DIR_BAS:    pos.ligne++;   break;
        case DIR_GAUCHE: pos.colonne--; break;
        case DIR_DROITE: pos.colonne++; break;
        default:                        break;
    }
    return pos;
}

int positionsEgales(Position a, Position b)
{
    return a.ligne == b.ligne && a.colonne == b.colonne;
}
