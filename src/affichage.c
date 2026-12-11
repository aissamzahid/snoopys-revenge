/*
 * affichage.c
 * Tout ce qui s'écrit à l'écran pendant le jeu.
 * Les textes sont sans accents pour s'afficher correctement en page de code 850.
 */
#include "affichage.h"
#include "console.h"
#include "timer.h"

#include <stdio.h>
#include <string.h>

/* Caractère CP850 de chaque identifiant */
static const unsigned char SYMBOLES[ID_MAX + 1] = {
    [ID_VIDE]             = ' ',
    [ID_CASSABLE]         = 0xB1,  /* ▒ */
    [ID_POUSSABLE_AUTO]   = 0xAF,  /* » (bloc fleche) */
    [ID_PIEGE]            = 0x9E,  /* × */
    [ID_INVINCIBLE]       = 0xDB,  /* █ */
    [ID_APPARITION]       = 0xB2,  /* ▓ */
    [ID_POUSSABLE]        = 0xFE,  /* ■ */
    [ID_SNOOPY]           = 'S',   /* affiché en Unicode : ☻ */
    [ID_OISEAU]           = '*',   /* affiché en Unicode : ♪ */
    [ID_BALLE]            = 'O',
    [ID_APPARITION_CACHE] = 0xFA,  /* · */
    [ID_BLOC_POUSSE]      = 0xFE   /* ■ */
};

/* Couleur du texte de chaque identifiant */
static const int COULEURS[ID_MAX + 1] = {
    [ID_VIDE]             = COULEUR_NOIR,
    [ID_CASSABLE]         = COULEUR_MARRON,
    [ID_POUSSABLE_AUTO]   = COULEUR_CYAN_CLAIR,
    [ID_PIEGE]            = COULEUR_ROUGE_CLAIR,
    [ID_INVINCIBLE]       = COULEUR_GRIS,
    [ID_APPARITION]       = COULEUR_MAGENTA_CLAIR,
    [ID_POUSSABLE]        = COULEUR_VERT_CLAIR,
    [ID_SNOOPY]           = COULEUR_BLANC,
    [ID_OISEAU]           = COULEUR_JAUNE,
    [ID_BALLE]            = COULEUR_ROUGE_CLAIR,
    [ID_APPARITION_CACHE] = COULEUR_MAGENTA,
    [ID_BLOC_POUSSE]      = COULEUR_VERT
};

/* Caractères du cadre (CP850) */
static const unsigned char CADRE_HG = 0xC9, CADRE_HD = 0xBB;
static const unsigned char CADRE_BG = 0xC8, CADRE_BD = 0xBC;
static const unsigned char CADRE_H = 0xCD, CADRE_V = 0xBA;
static const unsigned char BARRE_PLEINE = 0xDB, BARRE_VIDE = 0xB0;

/* Écrit le symbole d'un identifiant (Unicode pour Snoopy et l'oiseau). */
static void afficherSymbole(int id)
{
    if (id == ID_SNOOPY) {
        afficherUnicode(UNICODE_SNOOPY);
    } else if (id == ID_OISEAU) {
        afficherUnicode(UNICODE_OISEAU);
    } else {
        putchar(SYMBOLES[id]);
    }
}

/* Écrit une case (symbole + espace) avec sa couleur. */
static void afficherCase(int id)
{
    if (id < 0 || id > ID_MAX) {
        id = ID_VIDE;
    }
    setCouleur(COULEURS[id], COULEUR_NOIR);
    afficherSymbole(id);
    setCouleur(COULEUR_NOIR, COULEUR_NOIR);
    putchar(' ');
}

/* Efface une ligne de l'écran. */
static void effacerLigne(int y)
{
    gotoxy(0, y);
    printf("%*s", LARGEUR_ECRAN, "");
    gotoxy(0, y);
}

void afficherTitre(const char *titre)
{
    effacerEcran();
    setCouleur(COULEUR_JAUNE, COULEUR_NOIR);
    printf("\n   ===== %s =====\n\n", titre);
    resetCouleur();
}

void afficherCadre(void)
{
    int i, l;
    int largeur = COLONNES * LARGEUR_CASE;

    setCouleur(COULEUR_BLEU_CLAIR, COULEUR_NOIR);
    gotoxy(PLATEAU_X - 1, PLATEAU_Y - 1);
    putchar(CADRE_HG);
    for (i = 0; i < largeur; i++) {
        putchar(CADRE_H);
    }
    putchar(CADRE_HD);
    for (l = 0; l < LIGNES; l++) {
        gotoxy(PLATEAU_X - 1, PLATEAU_Y + l);
        putchar(CADRE_V);
        gotoxy(PLATEAU_X + largeur, PLATEAU_Y + l);
        putchar(CADRE_V);
    }
    gotoxy(PLATEAU_X - 1, PLATEAU_Y + LIGNES);
    putchar(CADRE_BG);
    for (i = 0; i < largeur; i++) {
        putchar(CADRE_H);
    }
    putchar(CADRE_BD);
    resetCouleur();
}

void afficherPlateau(const Partie *p)
{
    Position pos;

    for (pos.ligne = 0; pos.ligne < LIGNES; pos.ligne++) {
        gotoxy(PLATEAU_X, PLATEAU_Y + pos.ligne);
        for (pos.colonne = 0; pos.colonne < COLONNES; pos.colonne++) {
            int id = p->plateau.cases[pos.ligne][pos.colonne];

            if (p->balle.active && pos.ligne == p->balle.pos.ligne
                && pos.colonne == p->balle.pos.colonne) {
                id = ID_BALLE;
            } else if (pos.ligne == p->snoopy.pos.ligne
                       && pos.colonne == p->snoopy.pos.colonne) {
                id = ID_SNOOPY;
            }
            afficherCase(id);
        }
    }
    resetCouleur();
    fflush(stdout);
}

/* Barre de temps sous le plateau : verte, puis jaune, puis rouge. */
static void afficherBarreTemps(double restant)
{
    int largeur = COLONNES * LARGEUR_CASE;
    int pleines = (int)(restant / TEMPS_NIVEAU * largeur + 0.5);
    int couleur = COULEUR_VERT_CLAIR;
    int i;

    if (restant <= SEUIL_TEMPS_ROUGE) {
        couleur = COULEUR_ROUGE_CLAIR;
    } else if (restant <= SEUIL_TEMPS_ORANGE) {
        couleur = COULEUR_JAUNE;
    }
    gotoxy(PLATEAU_X, BARRE_Y);
    setCouleur(couleur, COULEUR_NOIR);
    for (i = 0; i < largeur; i++) {
        putchar(i < pleines ? BARRE_PLEINE : BARRE_VIDE);
    }
    resetCouleur();
}

/* Retour : flèche Unicode indiquant où Snoopy regarde (bloc cassé par C). */
static unsigned int symboleRegard(Direction regard)
{
    switch (regard) {
        case DIR_HAUT:   return UNICODE_HAUT;
        case DIR_BAS:    return UNICODE_BAS;
        case DIR_GAUCHE: return UNICODE_GAUCHE;
        default:         return UNICODE_DROITE;
    }
}

void afficherHUD(const Partie *p)
{
    double restant = tempsRestant(&p->timer);
    int y = PLATEAU_Y;

    setCouleur(COULEUR_BLANC, COULEUR_NOIR);
    gotoxy(HUD_X, y++); printf("Niveau  : %-6d", p->numeroNiveau);
    gotoxy(HUD_X, y++); printf("Vies    : %-6d", p->vies);
    gotoxy(HUD_X, y++); printf("Score   : %-8d", p->score);
    gotoxy(HUD_X, y++); printf("Temps   : %5.1f s ", restant);
    gotoxy(HUD_X, y++); printf("Oiseaux : %d / %d ", p->snoopy.oiseaux, NB_OISEAUX);
    gotoxy(HUD_X, y++); printf("Regard  : ");
    afficherUnicode(symboleRegard(p->snoopy.regard));
    y++;
    gotoxy(HUD_X, y);
    if (p->enPause) {
        setCouleur(COULEUR_JAUNE, COULEUR_ROUGE);
        printf(" ** PAUSE ** ");
    } else {
        printf("%13s", "");
    }
    afficherBarreTemps(restant);
    resetCouleur();
    fflush(stdout);
}

void afficherTouches(void)
{
    setCouleur(COULEUR_GRIS_CLAIR, COULEUR_NOIR);
    gotoxy(PLATEAU_X, TOUCHES_Y);
    printf("W A S D / fleches : deplacer   C : casser le bloc devant");
    gotoxy(PLATEAU_X, TOUCHES_Y + 1);
    printf("P : pause   Shift+S : sauvegarder   Echap : menu");
    gotoxy(PLATEAU_X, TOUCHES_Y + 2);
    setCouleur(COULEURS[ID_OISEAU], COULEUR_NOIR);  afficherSymbole(ID_OISEAU);
    resetCouleur(); printf(" oiseau  ");
    setCouleur(COULEURS[ID_PIEGE], COULEUR_NOIR);   putchar(SYMBOLES[ID_PIEGE]);
    resetCouleur(); printf(" piege  ");
    setCouleur(COULEURS[ID_CASSABLE], COULEUR_NOIR); putchar(SYMBOLES[ID_CASSABLE]);
    resetCouleur(); printf(" cassable  ");
    setCouleur(COULEURS[ID_POUSSABLE], COULEUR_NOIR); putchar(SYMBOLES[ID_POUSSABLE]);
    resetCouleur(); printf(" poussable  ");
    setCouleur(COULEURS[ID_POUSSABLE_AUTO], COULEUR_NOIR); putchar(SYMBOLES[ID_POUSSABLE_AUTO]);
    resetCouleur(); printf(" glisse");
    fflush(stdout);
}

void afficherEcranJeu(const Partie *p)
{
    effacerEcran();
    setCouleur(COULEUR_JAUNE, COULEUR_NOIR);
    gotoxy(PLATEAU_X, 0);
    printf("LA REVANCHE DE SNOOPY");
    resetCouleur();
    afficherCadre();
    afficherPlateau(p);
    afficherHUD(p);
    afficherTouches();
}

void afficherMessage(const char *message)
{
    effacerLigne(MESSAGE_Y);
    setCouleur(COULEUR_JAUNE, COULEUR_NOIR);
    printf("%s", message);
    effacerLigne(MESSAGE_Y + 1);
    resetCouleur();
    printf("(appuyez sur une touche)");
    fflush(stdout);
    viderClavier();
    attendreTouche();
    effacerLigne(MESSAGE_Y);
    effacerLigne(MESSAGE_Y + 1);
}

void afficherInvite(const char *question)
{
    effacerLigne(MESSAGE_Y);
    effacerLigne(MESSAGE_Y + 1);
    gotoxy(0, MESSAGE_Y);
    setCouleur(COULEUR_JAUNE, COULEUR_NOIR);
    printf("%s ", question);
    resetCouleur();
    fflush(stdout);
}

void afficherRegles(void)
{
    char ligne[TAILLE_LIGNE];
    FILE *f = fopen(CHEMIN_REGLES, "r");

    afficherTitre("REGLES DU JEU");
    if (f == NULL) {
        printf("   Fichier des regles introuvable (%s).\n", CHEMIN_REGLES);
    } else {
        while (fgets(ligne, sizeof ligne, f) != NULL) {
            printf("   %s", ligne);
        }
        fclose(f);
    }
    printf("\n   Appuyez sur une touche pour revenir au menu...");
    attendreTouche();
}

/* Écran de fin commun : titre, couleur, score final. */
static void afficherEcranFin(const char *titre, int couleur, int score)
{
    effacerEcran();
    setCouleur(couleur, COULEUR_NOIR);
    printf("\n\n\n          ##############################\n");
    printf("          #%28s#\n", "");
    printf("          #   %-25s#\n", titre);
    printf("          #%28s#\n", "");
    printf("          ##############################\n\n");
    resetCouleur();
    printf("          Score final : %d\n\n", score);
    printf("          Appuyez sur une touche...");
    viderClavier();
    attendreTouche();
}

void afficherGameOver(int score)
{
    afficherEcranFin("     GAME OVER", COULEUR_ROUGE_CLAIR, score);
}

void afficherVictoire(int score)
{
    afficherEcranFin("  VICTOIRE ! BRAVO !", COULEUR_VERT_CLAIR, score);
}

void afficherNiveauTermine(int niveauFini, int scoreNiveau, int scoreTotal,
                           int niveauSuivant, const char *motDePasse)
{
    afficherTitre("NIVEAU TERMINE");
    printf("   Niveau %d reussi !\n\n", niveauFini);
    printf("   Score du niveau : %d\n", scoreNiveau);
    printf("   Score total     : %d\n\n", scoreTotal);
    setCouleur(COULEUR_CYAN_CLAIR, COULEUR_NOIR);
    printf("   Niveau suivant : %d   -   Mot de passe : %s\n\n", niveauSuivant, motDePasse);
    resetCouleur();
    printf("   Appuyez sur une touche pour continuer...");
    viderClavier();
    attendreTouche();
}
