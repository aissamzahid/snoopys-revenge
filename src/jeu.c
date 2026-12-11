/*
 * jeu.c
 * Boucle de jeu et enchaînement des niveaux.
 */
#include "jeu.h"
#include "console.h"
#include "affichage.h"
#include "plateau.h"
#include "niveau.h"
#include "snoopy.h"
#include "blocs.h"
#include "balle.h"
#include "timer.h"
#include "score.h"
#include "motdepasse.h"
#include "sauvegarde.h"

#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* Remet une partie à zéro au niveau numero. */
static void initialiserPartie(Partie *p, int numero)
{
    memset(p, 0, sizeof *p);
    p->numeroNiveau = numero;
    p->vies = VIES_INITIALES;
    p->score = 0;
}

/* Charge le niveau courant dans la partie (plateau, Snoopy, balle, timer).
   Retour : 1 si le niveau est chargé. */
static int preparerNiveau(Partie *p)
{
    Niveau niveau;

    if (!chargerNiveau(p->numeroNiveau, &niveau)) {
        return 0;
    }
    copierPlateau(&p->plateau, &niveau.plateau);
    initSnoopy(&p->snoopy, niveau.departSnoopy);
    initBalle(&p->balle, niveau.balle.pos, niveau.balle.active);
    demarrerTimer(&p->timer, TEMPS_NIVEAU);
    p->enPause = 0;
    p->redessiner = 1;
    return 1;
}

/* Retour : direction associée à une touche, DIR_AUCUNE sinon. */
static Direction directionDepuisTouche(int touche)
{
    switch (touche) {
        case TOUCHE_HAUT:   case TOUCHE_W: return DIR_HAUT;
        case TOUCHE_BAS:    case TOUCHE_S: return DIR_BAS;
        case TOUCHE_GAUCHE: case TOUCHE_A: return DIR_GAUCHE;
        case TOUCHE_DROITE: case TOUCHE_D: return DIR_DROITE;
        default:            return DIR_AUCUNE;
    }
}

/* Retour : ETAT_VIE_PERDUE si la balle touche Snoopy,
   ETAT_NIVEAU_REUSSI si les 4 oiseaux sont ramassés, sinon ETAT_EN_COURS. */
static EtatJeu verifierVictoire(Partie *p)
{
    if (collisionBalleSnoopy(&p->balle, p->snoopy.pos)) {
        p->causeMort = CAUSE_BALLE;
        return ETAT_VIE_PERDUE;
    }
    if (tousOiseauxRamasses(&p->snoopy)) {
        return ETAT_NIVEAU_REUSSI;
    }
    return ETAT_EN_COURS;
}

/* Active ou désactive la pause : fige balle, Snoopy et timer. */
static void gererPause(Partie *p)
{
    p->enPause = !p->enPause;
    if (p->enPause) {
        pauseTimer(&p->timer);
    } else {
        reprendreTimer(&p->timer);
        p->prochaineBalleMs = horlogeMs() + CADENCE_BALLE_MS;
        p->prochaineApparitionMs = horlogeMs() + CADENCE_APPARITION_MS;
    }
    afficherHUD(p);
}

/* Applique une touche. Retour : nouvel état du niveau. */
static EtatJeu traiterTouche(Partie *p, int touche)
{
    Direction dir;

    if (touche == TOUCHE_SAUVER) {
        return ETAT_SAUVEGARDE;     /* S majuscule uniquement */
    }
    if (touche < TOUCHE_HAUT) {
        touche = tolower(touche);   /* p, c, w, a, s, d : majuscule ou minuscule */
    }
    if (touche == TOUCHE_PAUSE) {
        gererPause(p);
        return ETAT_EN_COURS;
    }
    if (touche == TOUCHE_ECHAP) {
        return ETAT_ABANDON;
    }
    if (p->enPause) {
        return ETAT_EN_COURS;   /* Snoopy ne bouge pas pendant la pause */
    }
    if (touche == TOUCHE_CASSER) {
        p->redessiner = casserBloc(&p->plateau, &p->snoopy) || p->redessiner;
        return ETAT_EN_COURS;
    }
    dir = directionDepuisTouche(touche);
    if (dir == DIR_AUCUNE) {
        return ETAT_EN_COURS;
    }
    p->redessiner = 1;
    if (deplacerSnoopy(&p->plateau, &p->snoopy, dir) == DEPLACEMENT_MORT) {
        p->causeMort = CAUSE_PIEGE;
        return ETAT_VIE_PERDUE;
    }
    return verifierVictoire(p);
}

/* Fait avancer ce qui dépend du temps : balle, blocs 5, chronomètre.
   Retour : nouvel état du niveau. */
static EtatJeu mettreAJour(Partie *p)
{
    double maintenant = horlogeMs();

    if (p->balle.active && maintenant >= p->prochaineBalleMs) {
        deplacerBalle(&p->balle);
        p->prochaineBalleMs = maintenant + CADENCE_BALLE_MS;
        p->redessiner = 1;
    }
    if (maintenant >= p->prochaineApparitionMs) {
        gererBlocsApparition(&p->plateau, p->snoopy.pos);
        p->prochaineApparitionMs = maintenant + CADENCE_APPARITION_MS;
        p->redessiner = 1;
    }
    if (tempsRestant(&p->timer) <= 0.0) {
        p->causeMort = CAUSE_TEMPS;
        return ETAT_VIE_PERDUE;
    }
    return verifierVictoire(p);
}

/* Joue le niveau déjà préparé jusqu'à sa fin. Retour : comment il s'est terminé. */
static EtatJeu jouerNiveau(Partie *p)
{
    EtatJeu etat;
    double maintenant = horlogeMs();

    p->enPause = 0;
    p->causeMort = CAUSE_AUCUNE;
    reprendreTimer(&p->timer);
    p->prochaineBalleMs = maintenant + CADENCE_BALLE_MS;
    p->prochaineApparitionMs = maintenant + CADENCE_APPARITION_MS;
    p->prochainHudMs = maintenant;
    viderClavier();
    afficherEcranJeu(p);

    etat = verifierVictoire(p);
    while (etat == ETAT_EN_COURS) {
        int touche = lireTouche();

        if (touche != TOUCHE_AUCUNE) {
            etat = traiterTouche(p, touche);
        }
        if (etat == ETAT_EN_COURS && !p->enPause) {
            etat = mettreAJour(p);
        }
        if (p->redessiner) {
            afficherPlateau(p);
            p->redessiner = 0;
        }
        maintenant = horlogeMs();
        if (maintenant >= p->prochainHudMs) {
            afficherHUD(p);
            p->prochainHudMs = maintenant + CADENCE_HUD_MS;
        }
        if (etat == ETAT_EN_COURS) {
            attendreMs(ATTENTE_BOUCLE_MS);
        }
    }
    pauseTimer(&p->timer);   /* le temps restant est figé pour le score / la sauvegarde */
    p->enPause = 0;
    afficherPlateau(p);
    afficherHUD(p);
    return etat;
}

/* Demande un nom et enregistre le score final dans data/scores.txt. */
static void enregistrerScoreFinal(int score)
{
    char nom[TAILLE_NOM];

    afficherTitre("ENREGISTREMENT DU SCORE");
    printf("   Score : %d\n\n   Votre nom (ENTER = Anonyme) : ", score);
    lireLigne(nom, TAILLE_NOM);
    if (!sauverScore(nom, score)) {
        printf("\n   Impossible d'ecrire %s. Appuyez sur une touche...", CHEMIN_SCORES);
        attendreTouche();
    }
}

/* Fin réussie d'un niveau : score, mot de passe, niveau suivant.
   Retour : 1 s'il reste un niveau à jouer, 0 si la partie est gagnée. */
static int niveauTermine(Partie *p, int nbNiveaux)
{
    char mdp[TAILLE_MDP];
    int scoreNiveau = calculerScoreNiveau(tempsRestant(&p->timer));

    ajouterScore(&p->score, scoreNiveau);
    if (p->numeroNiveau >= nbNiveaux) {
        afficherVictoire(p->score);
        enregistrerScoreFinal(p->score);
        return 0;
    }
    p->numeroNiveau++;
    motDePasseDuNiveau(p->numeroNiveau, mdp, TAILLE_MDP);
    afficherNiveauTermine(p->numeroNiveau - 1, scoreNiveau, p->score, p->numeroNiveau, mdp);
    return 1;
}

/* Retour : texte expliquant la perte de la vie. */
static const char *texteCauseMort(CauseMort cause)
{
    switch (cause) {
        case CAUSE_BALLE: return "La balle a touche Snoopy !";
        case CAUSE_PIEGE: return "Snoopy a touche un bloc piege !";
        case CAUSE_TEMPS: return "Temps ecoule !";
        default:          return "Aie !";
    }
}

/* Retire une vie. Retour : 1 si le joueur peut recommencer, 0 si GameOver. */
static int perdreVie(Partie *p)
{
    char message[TAILLE_LIGNE];

    p->vies--;
    if (p->vies <= 0) {
        snprintf(message, sizeof message, "%s Plus aucune vie...",
                 texteCauseMort(p->causeMort));
        afficherMessage(message);
        afficherGameOver(p->score);
        enregistrerScoreFinal(p->score);
        return 0;
    }
    snprintf(message, sizeof message,
             "%s Il reste %d vie(s), le niveau recommence.",
             texteCauseMort(p->causeMort), p->vies);
    afficherMessage(message);
    return 1;
}

/* Demande un nom de fichier et sauvegarde.
   Retour : 1 si la partie est sauvegardée (retour au menu),
            0 si le joueur annule avec ENTER vide (la partie reprend). */
static int gererSauvegarde(Partie *p)
{
    char nom[TAILLE_NOM];

    for (;;) {
        afficherInvite("Nom de la sauvegarde (ENTER seul = reprendre la partie) :");
        lireLigne(nom, TAILLE_NOM);
        if (nom[0] == '\0') {
            afficherMessage("Sauvegarde annulee, la partie reprend.");
            return 0;
        }
        if (nomSauvegardeValide(nom)) {
            break;
        }
        afficherMessage("Nom invalide, recommencez.");
    }
    if (sauvegarderPartie(p, nom)) {
        afficherMessage("Partie sauvegardee. Retour au menu.");
        return 1;
    }
    afficherMessage("Erreur : impossible d'ecrire dans le dossier saves/. La partie reprend.");
    return 0;
}

/* Enchaîne les niveaux jusqu'à la victoire, le GameOver, une sauvegarde ou Échap.
   niveauDejaPret : 1 si le niveau courant est déjà chargé (partie sauvegardée). */
static void deroulerPartie(Partie *p, int niveauDejaPret)
{
    int nbNiveaux = nombreNiveaux();
    int continuer = 1;

    if (nbNiveaux == 0) {
        afficherTitre("ERREUR");
        printf("   Aucun niveau trouve dans data/niveaux/.\n");
        attendreTouche();
        return;
    }
    while (continuer) {
        EtatJeu etat;

        if (!niveauDejaPret && !preparerNiveau(p)) {
            afficherTitre("ERREUR");
            printf("   Le niveau %d est introuvable ou invalide.\n", p->numeroNiveau);
            attendreTouche();
            return;
        }
        niveauDejaPret = 0;
        etat = jouerNiveau(p);
        switch (etat) {
            case ETAT_NIVEAU_REUSSI: continuer = niveauTermine(p, nbNiveaux); break;
            case ETAT_VIE_PERDUE:    continuer = perdreVie(p);                break;
            case ETAT_SAUVEGARDE:
                continuer = !gererSauvegarde(p);
                niveauDejaPret = continuer;   /* annulée : on reprend le même niveau */
                break;
            default:                 continuer = 0;                           break;
        }
    }
}

void lancerNouvellePartie(void)
{
    lancerPartieAuNiveau(NIVEAU_DEPART);
}

void lancerPartieAuNiveau(int numero)
{
    Partie partie;

    initialiserPartie(&partie, numero);
    deroulerPartie(&partie, 0);
}

void reprendrePartie(Partie *p)
{
    deroulerPartie(p, 1);
}
