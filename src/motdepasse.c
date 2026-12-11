/*
 * motdepasse.c
 * data/motsdepasse.txt : une ligne "numero MOTDEPASSE" par niveau.
 */
#include "motdepasse.h"
#include "constantes.h"

#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* Copie src dans dst sans espaces et en majuscules. */
static void normaliser(const char *src, char *dst, int taille)
{
    int j = 0;

    while (*src != '\0' && j < taille - 1) {
        if (!isspace((unsigned char)*src)) {
            dst[j++] = (char)toupper((unsigned char)*src);
        }
        src++;
    }
    dst[j] = '\0';
}

/* Lit la ligne suivante valide du fichier. Retour : 1 si lue. */
static int lireEntree(FILE *f, int *numero, char *mdp)
{
    char ligne[TAILLE_LIGNE];

    while (fgets(ligne, sizeof ligne, f) != NULL) {
        if (sscanf(ligne, "%d %31s", numero, mdp) == 2) {
            return 1;
        }
    }
    return 0;
}

int motDePasseDuNiveau(int numero, char *mdp, int taille)
{
    FILE *f = fopen(CHEMIN_MOTS_DE_PASSE, "r");
    char lu[TAILLE_MDP];
    int n;

    snprintf(mdp, (size_t)taille, "?");
    if (f == NULL) {
        return 0;
    }
    while (lireEntree(f, &n, lu)) {
        if (n == numero) {
            normaliser(lu, mdp, taille);
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

int verifierMotDePasse(const char *saisie)
{
    FILE *f;
    char cherche[TAILLE_MDP];
    char lu[TAILLE_MDP];
    char luNormalise[TAILLE_MDP];
    int n;

    if (saisie == NULL) {
        return -1;
    }
    normaliser(saisie, cherche, TAILLE_MDP);
    if (cherche[0] == '\0') {
        return -1;
    }
    f = fopen(CHEMIN_MOTS_DE_PASSE, "r");
    if (f == NULL) {
        return -1;
    }
    while (lireEntree(f, &n, lu)) {
        normaliser(lu, luNormalise, TAILLE_MDP);
        if (strcmp(luNormalise, cherche) == 0) {
            fclose(f);
            return n;
        }
    }
    fclose(f);
    return -1;
}
