/*
 * niveau.c
 * Lecture des fichiers data/niveaux/niveauN.txt (10 lignes de 20 chiffres).
 */
#include "niveau.h"
#include "plateau.h"

#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* Construit le chemin du fichier du niveau numero dans chemin. */
static void cheminNiveau(int numero, char *chemin, int taille)
{
    snprintf(chemin, (size_t)taille, FORMAT_CHEMIN_NIVEAU, numero);
}

/* Retire '\n' et '\r' en fin de chaîne. */
static void retirerFinDeLigne(char *ligne)
{
    size_t lg = strlen(ligne);

    while (lg > 0 && (ligne[lg - 1] == '\n' || ligne[lg - 1] == '\r')) {
        ligne[--lg] = '\0';
    }
}

/* Lit les LIGNES lignes du fichier dans le plateau.
   Retour : 1 si toutes les lignes font COLONNES chiffres, 0 sinon. */
static int lirePlateau(FILE *f, Plateau *p)
{
    char ligne[TAILLE_LIGNE];
    int l, c;

    for (l = 0; l < LIGNES; l++) {
        if (fgets(ligne, sizeof ligne, f) == NULL) {
            return 0;
        }
        retirerFinDeLigne(ligne);
        if ((int)strlen(ligne) != COLONNES) {
            return 0;
        }
        for (c = 0; c < COLONNES; c++) {
            if (!isdigit((unsigned char)ligne[c])) {
                return 0;
            }
            p->cases[l][c] = ligne[c] - '0';
        }
    }
    return 1;
}

int verifierNiveau(const Plateau *p)
{
    int l, c;

    for (l = 0; l < LIGNES; l++) {
        for (c = 0; c < COLONNES; c++) {
            if (p->cases[l][c] < ID_VIDE || p->cases[l][c] > ID_MAX_FICHIER) {
                return 0;
            }
        }
    }
    return compterElements(p, ID_SNOOPY) == 1
        && compterElements(p, ID_OISEAU) == NB_OISEAUX
        && compterElements(p, ID_BALLE) <= MAX_BALLES_PAR_NIVEAU;
}

int chargerNiveau(int numero, Niveau *niveau)
{
    char chemin[TAILLE_CHEMIN];
    FILE *f;
    int ok;
    Position posBalle;

    cheminNiveau(numero, chemin, TAILLE_CHEMIN);
    f = fopen(chemin, "r");
    if (f == NULL) {
        return 0;
    }
    initPlateau(&niveau->plateau);
    ok = lirePlateau(f, &niveau->plateau);
    fclose(f);
    if (!ok || !verifierNiveau(&niveau->plateau)) {
        return 0;
    }

    niveau->numero = numero;
    trouverPosition(&niveau->plateau, ID_SNOOPY, &niveau->departSnoopy);
    setCase(&niveau->plateau, niveau->departSnoopy, ID_VIDE);

    niveau->balle.active = trouverPosition(&niveau->plateau, ID_BALLE, &posBalle);
    niveau->balle.pos = posBalle;
    niveau->balle.dLigne = DIRECTION_BALLE_INITIALE;
    niveau->balle.dColonne = DIRECTION_BALLE_INITIALE;
    if (niveau->balle.active) {
        setCase(&niveau->plateau, posBalle, ID_VIDE);
    }
    return 1;
}

int niveauExiste(int numero)
{
    char chemin[TAILLE_CHEMIN];
    FILE *f;

    cheminNiveau(numero, chemin, TAILLE_CHEMIN);
    f = fopen(chemin, "r");
    if (f == NULL) {
        return 0;
    }
    fclose(f);
    return 1;
}

int nombreNiveaux(void)
{
    int n = 0;

    while (n < NB_NIVEAUX_MAX && niveauExiste(n + 1)) {
        n++;
    }
    return n;
}
