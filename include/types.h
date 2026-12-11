/*
 * types.h
 * Structures et énumérations partagées par tous les modules.
 */
#ifndef TYPES_H
#define TYPES_H

#include "constantes.h"

/* Direction d'un déplacement (Snoopy, poussée de bloc) */
typedef enum {
    DIR_AUCUNE = 0,
    DIR_HAUT,
    DIR_BAS,
    DIR_GAUCHE,
    DIR_DROITE
} Direction;

/* Résultat d'une boucle de niveau */
typedef enum {
    ETAT_EN_COURS = 0,
    ETAT_NIVEAU_REUSSI,
    ETAT_VIE_PERDUE,
    ETAT_SAUVEGARDE,
    ETAT_ABANDON
} EtatJeu;

/* Raison de la perte d'une vie (pour le message affiché) */
typedef enum {
    CAUSE_AUCUNE = 0,
    CAUSE_BALLE,
    CAUSE_PIEGE,
    CAUSE_TEMPS
} CauseMort;

/* Résultat d'un déplacement de Snoopy */
typedef enum {
    DEPLACEMENT_OK = 0,
    DEPLACEMENT_BLOQUE,
    DEPLACEMENT_MORT
} ResultatDeplacement;

typedef struct {
    int ligne;
    int colonne;
} Position;

/* Décor du niveau. Snoopy et la balle ne sont PAS stockés dedans :
   ils ont leur propre position, ce qui permet à la balle de traverser
   les blocs sans rien effacer. */
typedef struct {
    int cases[LIGNES][COLONNES];
} Plateau;

typedef struct {
    Position pos;
    int dLigne;     /* +1 ou -1 */
    int dColonne;   /* +1 ou -1 */
    int active;     /* 0 = pas de balle dans ce niveau */
} Balle;

typedef struct {
    Position pos;
    Direction regard;   /* dernière direction : sert à casser un bloc */
    int oiseaux;        /* oiseaux ramassés dans le niveau */
} Snoopy;

/* Chronomètre : tout est stocké en millisecondes */
typedef struct {
    double debutMs;     /* instant de la dernière reprise */
    double ecouleMs;    /* temps déjà écoulé avant cette reprise */
    double dureeMs;     /* durée totale du niveau */
    int enPause;
} Timer;

/* Niveau tel que lu dans le fichier */
typedef struct {
    int numero;
    Plateau plateau;
    Position departSnoopy;
    Balle balle;
} Niveau;

typedef struct {
    char nom[TAILLE_NOM];
    int score;
} EntreeScore;

/* État complet d'une partie : passé par pointeur, aucune variable globale */
typedef struct {
    int numeroNiveau;
    int vies;
    int score;
    Plateau plateau;
    Snoopy snoopy;
    Balle balle;
    Timer timer;
    int enPause;
    int redessiner;
    CauseMort causeMort;
    double prochaineBalleMs;
    double prochaineApparitionMs;
    double prochainHudMs;
} Partie;

#endif /* TYPES_H */
