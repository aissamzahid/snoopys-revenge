/*
 * menu.c
 * Menu principal.
 */
#include "menu.h"
#include "console.h"
#include "affichage.h"
#include "jeu.h"
#include "niveau.h"
#include "score.h"
#include "motdepasse.h"
#include "sauvegarde.h"

#include <stdio.h>

/* Message d'erreur sur un écran simple, puis attente d'une touche. */
static void erreurMenu(const char *message)
{
    setCouleur(COULEUR_ROUGE_CLAIR, COULEUR_NOIR);
    printf("\n   %s\n", message);
    resetCouleur();
    printf("   Appuyez sur une touche...");
    attendreTouche();
}

/* Choix 3 : charger une partie sauvegardée. */
static void menuChargerPartie(void)
{
    char nom[TAILLE_NOM];
    Partie partie;

    afficherTitre("CHARGER UNE PARTIE");
    printf("   Nom du fichier de sauvegarde (sans .txt) : ");
    lireLigne(nom, TAILLE_NOM);
    if (!nomSauvegardeValide(nom)) {
        erreurMenu("Nom invalide.");
        return;
    }
    if (!chargerPartie(&partie, nom)) {
        erreurMenu("Sauvegarde introuvable ou corrompue.");
        return;
    }
    if (!niveauExiste(partie.numeroNiveau)) {
        erreurMenu("Le niveau de cette sauvegarde n'existe plus.");
        return;
    }
    reprendrePartie(&partie);
}

/* Choix 4 : accès direct à un niveau par son mot de passe. */
static void menuMotDePasse(void)
{
    char saisie[TAILLE_MDP];
    int numero;

    afficherTitre("ACCES PAR MOT DE PASSE");
    printf("   Mot de passe : ");
    lireLigne(saisie, TAILLE_MDP);
    numero = verifierMotDePasse(saisie);
    if (numero < 1 || !niveauExiste(numero)) {
        erreurMenu("Mot de passe incorrect.");
        return;
    }
    lancerPartieAuNiveau(numero);
}

void afficherMenu(void)
{
    afficherTitre("LA REVANCHE DE SNOOPY");
    printf("   1. Regles du jeu\n");
    printf("   2. Nouvelle partie (niveau 1)\n");
    printf("   3. Charger une partie\n");
    printf("   4. Niveau par mot de passe\n");
    printf("   5. Scores\n");
    printf("   6. Quitter\n\n");
    printf("   Votre choix (1-6) : ");
    fflush(stdout);
}

void boucleMenu(void)
{
    int quitter = 0;

    while (!quitter) {
        afficherMenu();
        switch (attendreTouche()) {
            case '1': afficherRegles();       break;
            case '2': lancerNouvellePartie(); break;
            case '3': menuChargerPartie();    break;
            case '4': menuMotDePasse();       break;
            case '5': afficherScores();       break;
            case '6': quitter = 1;            break;
            default:                          break;  /* touche invalide : on réaffiche */
        }
    }
}
