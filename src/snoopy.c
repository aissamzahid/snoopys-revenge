/*
 * snoopy.c
 * Déplacements du joueur.
 */
#include "snoopy.h"
#include "plateau.h"
#include "blocs.h"

void initSnoopy(Snoopy *s, Position depart)
{
    s->pos = depart;
    s->regard = DIR_DROITE;
    s->oiseaux = 0;
}

ResultatDeplacement deplacerSnoopy(Plateau *p, Snoopy *s, Direction dir)
{
    Position cible;
    int id;

    if (dir == DIR_AUCUNE) {
        return DEPLACEMENT_BLOQUE;
    }
    s->regard = dir;
    cible = positionVoisine(s->pos, dir);
    if (!estDansPlateau(cible)) {
        return DEPLACEMENT_BLOQUE;
    }

    id = getCase(p, cible);
    if (estBlocPoussable(id)) {
        if (!pousserBloc(p, cible, dir)) {
            return DEPLACEMENT_BLOQUE;
        }
        id = getCase(p, cible);
    }
    if (estPiege(id)) {
        s->pos = cible;
        return DEPLACEMENT_MORT;
    }
    if (!estTraversable(id)) {
        return DEPLACEMENT_BLOQUE;
    }
    s->pos = cible;
    ramasserOiseau(p, s);
    return DEPLACEMENT_OK;
}

int ramasserOiseau(Plateau *p, Snoopy *s)
{
    if (getCase(p, s->pos) != ID_OISEAU) {
        return 0;
    }
    setCase(p, s->pos, ID_VIDE);
    s->oiseaux++;
    return 1;
}

int casserBloc(Plateau *p, const Snoopy *s)
{
    Position cible = positionVoisine(s->pos, s->regard);

    if (getCase(p, cible) != ID_CASSABLE) {
        return 0;
    }
    setCase(p, cible, ID_VIDE);
    return 1;
}

int tousOiseauxRamasses(const Snoopy *s)
{
    return s->oiseaux >= NB_OISEAUX;
}
