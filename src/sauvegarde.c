/*
 * sauvegarde.c
 * Format texte (lisible et vérifiable) :
 *   SNOOPY_SAUVEGARDE 1
 *   niveau N
 *   vies V
 *   score S
 *   temps T          (secondes restantes, avec décimales)
 *   snoopy L C REGARD OISEAUX
 *   balle ACTIVE L C DL DC
 *   plateau
 *   10 lignes de 20 entiers séparés par des espaces
 */
#include "sauvegarde.h"
#include "plateau.h"
#include "timer.h"

#include <stdio.h>
#include <string.h>
#include <ctype.h>

int nomSauvegardeValide(const char *nom)
{
    size_t i, lg;

    if (nom == NULL) {
        return 0;
    }
    lg = strlen(nom);
    if (lg == 0 || lg >= TAILLE_NOM) {
        return 0;
    }
    for (i = 0; i < lg; i++) {
        if (!isalnum((unsigned char)nom[i]) && nom[i] != '_' && nom[i] != '-') {
            return 0;
        }
    }
    return 1;
}

/* Construit saves/<nom>.txt. Retour : 1 si le nom est valide. */
static int cheminSauvegarde(const char *nom, char *chemin)
{
    if (!nomSauvegardeValide(nom)) {
        return 0;
    }
    snprintf(chemin, TAILLE_CHEMIN, FORMAT_CHEMIN_SAUVEGARDE, nom);
    return 1;
}

int sauvegarderPartie(const Partie *p, const char *nom)
{
    char chemin[TAILLE_CHEMIN];
    FILE *f;
    int l, c;

    if (!cheminSauvegarde(nom, chemin)) {
        return 0;
    }
    f = fopen(chemin, "w");
    if (f == NULL) {
        return 0;
    }
    fprintf(f, "%s %d\n", ENTETE_SAUVEGARDE, VERSION_SAUVEGARDE);
    fprintf(f, "niveau %d\n", p->numeroNiveau);
    fprintf(f, "vies %d\n", p->vies);
    fprintf(f, "score %d\n", p->score);
    fprintf(f, "temps %.3f\n", tempsRestant(&p->timer));
    fprintf(f, "snoopy %d %d %d %d\n", p->snoopy.pos.ligne, p->snoopy.pos.colonne,
            (int)p->snoopy.regard, p->snoopy.oiseaux);
    fprintf(f, "balle %d %d %d %d %d\n", p->balle.active, p->balle.pos.ligne,
            p->balle.pos.colonne, p->balle.dLigne, p->balle.dColonne);
    fprintf(f, "plateau\n");
    for (l = 0; l < LIGNES; l++) {
        for (c = 0; c < COLONNES; c++) {
            fprintf(f, c == 0 ? "%d" : " %d", p->plateau.cases[l][c]);
        }
        fprintf(f, "\n");
    }
    fclose(f);
    return 1;
}

/* Lit l'en-tête et les valeurs simples. Retour : 1 si tout est lu. */
static int lireEnTete(FILE *f, Partie *t, double *temps, int *regard)
{
    char entete[TAILLE_LIGNE];
    int version;

    return fscanf(f, "%127s %d", entete, &version) == 2
        && strcmp(entete, ENTETE_SAUVEGARDE) == 0
        && version == VERSION_SAUVEGARDE
        && fscanf(f, " niveau %d", &t->numeroNiveau) == 1
        && fscanf(f, " vies %d", &t->vies) == 1
        && fscanf(f, " score %d", &t->score) == 1
        && fscanf(f, " temps %lf", temps) == 1
        && fscanf(f, " snoopy %d %d %d %d", &t->snoopy.pos.ligne,
                  &t->snoopy.pos.colonne, regard, &t->snoopy.oiseaux) == 4
        && fscanf(f, " balle %d %d %d %d %d", &t->balle.active, &t->balle.pos.ligne,
                  &t->balle.pos.colonne, &t->balle.dLigne, &t->balle.dColonne) == 5
        && fscanf(f, " plateau") == 0;
}

/* Lit les cases du plateau. Retour : 1 si toutes valides. */
static int lireCases(FILE *f, Plateau *p)
{
    int l, c;

    for (l = 0; l < LIGNES; l++) {
        for (c = 0; c < COLONNES; c++) {
            if (fscanf(f, "%d", &p->cases[l][c]) != 1
                || p->cases[l][c] < ID_VIDE || p->cases[l][c] > ID_MAX
                || p->cases[l][c] == ID_SNOOPY || p->cases[l][c] == ID_BALLE) {
                return 0;
            }
        }
    }
    return 1;
}

/* Retour : 1 si les valeurs lues sont cohérentes. */
static int valeursCoherentes(const Partie *t, double temps, int regard)
{
    int directionBalleOk = (t->balle.dLigne == 1 || t->balle.dLigne == -1)
                        && (t->balle.dColonne == 1 || t->balle.dColonne == -1);

    return t->numeroNiveau >= 1 && t->numeroNiveau <= NB_NIVEAUX_MAX
        && t->vies >= 1 && t->score >= 0
        && temps > 0.0 && temps <= TEMPS_NIVEAU
        && regard >= DIR_HAUT && regard <= DIR_DROITE
        && t->snoopy.oiseaux >= 0 && t->snoopy.oiseaux < NB_OISEAUX
        && t->snoopy.oiseaux + compterElements(&t->plateau, ID_OISEAU) == NB_OISEAUX
        && estDansPlateau(t->snoopy.pos)
        && (t->balle.active == 0 || t->balle.active == 1)
        && (!t->balle.active || (estDansPlateau(t->balle.pos) && directionBalleOk));
}

int chargerPartie(Partie *p, const char *nom)
{
    char chemin[TAILLE_CHEMIN];
    FILE *f;
    Partie temp = *p;
    double temps = 0.0;
    int regard = 0;
    int ok;

    if (!cheminSauvegarde(nom, chemin)) {
        return 0;
    }
    f = fopen(chemin, "r");
    if (f == NULL) {
        return 0;
    }
    ok = lireEnTete(f, &temp, &temps, &regard) && lireCases(f, &temp.plateau);
    fclose(f);
    if (!ok || !valeursCoherentes(&temp, temps, regard)) {
        return 0;
    }

    temp.snoopy.regard = (Direction)regard;
    temp.enPause = 0;
    temp.redessiner = 1;
    demarrerTimer(&temp.timer, TEMPS_NIVEAU);
    definirTempsRestant(&temp.timer, temps);
    *p = temp;
    return 1;
}
