/*
 * blocs.c
 * Règles propres à chaque type de bloc.
 */
#include "blocs.h"
#include "plateau.h"

int estTraversable(int id)
{
    return id == ID_VIDE || id == ID_OISEAU || id == ID_APPARITION_CACHE;
}

int estBlocPoussable(int id)
{
    return id == ID_POUSSABLE || id == ID_POUSSABLE_AUTO;
}

int estPiege(int id)
{
    return id == ID_PIEGE;
}

/* Pousse un bloc type 6 d'une seule case. Retour : 1 si bougé. */
static int pousserCaseParCase(Plateau *p, Position bloc, Direction dir)
{
    Position destination = positionVoisine(bloc, dir);

    if (getCase(p, destination) != ID_VIDE) {
        return 0;   /* obstacle ou bord : le bloc ne sort jamais du niveau */
    }
    setCase(p, destination, ID_BLOC_POUSSE);
    setCase(p, bloc, ID_VIDE);
    return 1;
}

int glisserBlocAuto(Plateau *p, Position bloc, Direction dir)
{
    Position actuelle = bloc;
    Position suivante = positionVoisine(bloc, dir);

    if (getCase(p, suivante) != ID_VIDE) {
        return 0;
    }
    while (getCase(p, suivante) == ID_VIDE) {
        actuelle = suivante;
        suivante = positionVoisine(actuelle, dir);
    }
    setCase(p, bloc, ID_VIDE);
    setCase(p, actuelle, ID_BLOC_POUSSE);
    return 1;
}

int pousserBloc(Plateau *p, Position bloc, Direction dir)
{
    switch (getCase(p, bloc)) {
        case ID_POUSSABLE:      return pousserCaseParCase(p, bloc, dir);
        case ID_POUSSABLE_AUTO: return glisserBlocAuto(p, bloc, dir);
        default:                return 0;
    }
}

void gererBlocsApparition(Plateau *p, Position snoopy)
{
    Position pos;

    for (pos.ligne = 0; pos.ligne < LIGNES; pos.ligne++) {
        for (pos.colonne = 0; pos.colonne < COLONNES; pos.colonne++) {
            int id = getCase(p, pos);

            if (id == ID_APPARITION) {
                setCase(p, pos, ID_APPARITION_CACHE);
            } else if (id == ID_APPARITION_CACHE && !positionsEgales(pos, snoopy)) {
                setCase(p, pos, ID_APPARITION);
            }
        }
    }
}
