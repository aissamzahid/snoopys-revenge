/*
 * score.c
 * La formule du score n'est écrite qu'ici : calculerScoreNiveau().
 * Fichier data/scores.txt : une ligne "nom score" par partie.
 */
#include "score.h"
#include "console.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int calculerScoreNiveau(double tempsRestant)
{
    if (tempsRestant < 0.0) {
        tempsRestant = 0.0;
    }
    return (int)(tempsRestant * POINTS_PAR_SECONDE + 0.5);
}

void ajouterScore(int *total, int scoreNiveau)
{
    *total += scoreNiveau;
}

/* Copie nom dans dest en remplaçant les espaces par '_' ("Anonyme" si vide). */
static void nettoyerNom(const char *nom, char *dest, int taille)
{
    int i = 0;

    while (nom != NULL && nom[i] != '\0' && i < taille - 1) {
        dest[i] = isspace((unsigned char)nom[i]) ? '_' : nom[i];
        i++;
    }
    dest[i] = '\0';
    if (i == 0) {
        snprintf(dest, (size_t)taille, "Anonyme");
    }
}

int chargerScores(EntreeScore tableau[], int max)
{
    FILE *f = fopen(CHEMIN_SCORES, "r");
    char ligne[TAILLE_LIGNE];
    int n = 0;

    if (f == NULL) {
        return 0;
    }
    while (n < max && fgets(ligne, sizeof ligne, f) != NULL) {
        char nom[TAILLE_NOM];
        int score;

        if (sscanf(ligne, "%31s %d", nom, &score) == 2 && score >= 0) {
            snprintf(tableau[n].nom, TAILLE_NOM, "%s", nom);
            tableau[n].score = score;
            n++;
        }
    }
    fclose(f);
    return n;
}

int sauverScore(const char *nom, int score)
{
    char propre[TAILLE_NOM];
    FILE *f = fopen(CHEMIN_SCORES, "a");

    if (f == NULL) {
        return 0;
    }
    nettoyerNom(nom, propre, TAILLE_NOM);
    fprintf(f, "%s %d\n", propre, score);
    fclose(f);
    return 1;
}

/* Comparaison pour qsort : ordre décroissant des scores. */
static int comparerScores(const void *a, const void *b)
{
    const EntreeScore *ea = (const EntreeScore *)a;
    const EntreeScore *eb = (const EntreeScore *)b;

    return (eb->score > ea->score) - (eb->score < ea->score);
}

void trierScores(EntreeScore tableau[], int n)
{
    qsort(tableau, (size_t)n, sizeof(EntreeScore), comparerScores);
}

void afficherScores(void)
{
    EntreeScore tableau[MAX_SCORES];
    int n = chargerScores(tableau, MAX_SCORES);
    int i;

    effacerEcran();
    setCouleur(COULEUR_JAUNE, COULEUR_NOIR);
    printf("\n   ===== MEILLEURS SCORES =====\n\n");
    resetCouleur();
    if (n == 0) {
        printf("   Aucun score enregistre pour le moment.\n");
    } else {
        trierScores(tableau, n);
        for (i = 0; i < n && i < NB_SCORES_AFFICHES; i++) {
            printf("   %2d. %-20s %8d\n", i + 1, tableau[i].nom, tableau[i].score);
        }
    }
    printf("\n   Appuyez sur une touche pour revenir au menu...");
    attendreTouche();
}
