/*
 * constantes.h
 * Toutes les constantes du jeu : aucune valeur "magique" ailleurs dans le code.
 */
#ifndef CONSTANTES_H
#define CONSTANTES_H

/* ---------- Plateau ---------- */
#define LIGNES                  10
#define COLONNES                20

/* ---------- Règles ---------- */
#define VIES_INITIALES          3
#define TEMPS_NIVEAU            120.0   /* secondes */
#define POINTS_PAR_SECONDE      100
#define NB_OISEAUX              4
#define NIVEAU_DEPART           1
#define NB_NIVEAUX_MAX          20
#define MAX_BALLES_PAR_NIVEAU   1

/* ---------- Identifiants des cases (fichiers de niveau) ---------- */
#define ID_VIDE                 0
#define ID_CASSABLE             1
#define ID_POUSSABLE_AUTO       2
#define ID_PIEGE                3
#define ID_INVINCIBLE           4
#define ID_APPARITION           5
#define ID_POUSSABLE            6
#define ID_SNOOPY               7
#define ID_OISEAU               8
#define ID_BALLE                9
#define ID_MAX_FICHIER          9

/* ---------- Identifiants internes (jamais dans les fichiers de niveau) ---------- */
#define ID_APPARITION_CACHE     10  /* bloc 5 actuellement disparu   */
#define ID_BLOC_POUSSE          11  /* bloc déjà poussé : immobile   */
#define ID_MAX                  11
#define ID_HORS_PLATEAU         (-1)

/* ---------- Balle ---------- */
#define DIRECTION_BALLE_INITIALE 1   /* +1 ligne, +1 colonne */

/* ---------- Cadences (millisecondes) ---------- */
#define CADENCE_BALLE_MS        200.0
#define CADENCE_APPARITION_MS   2000.0
#define CADENCE_HUD_MS          100.0
#define ATTENTE_BOUCLE_MS       10
#define MS_PAR_SECONDE          1000.0

/* ---------- Touches ---------- */
#define TOUCHE_AUCUNE           0
#define TOUCHE_HAUT             1001
#define TOUCHE_BAS              1002
#define TOUCHE_GAUCHE           1003
#define TOUCHE_DROITE           1004
#define TOUCHE_CASSER           'c'
#define TOUCHE_PAUSE            'p'
#define TOUCHE_SAUVER           'S'   /* Shift+S : s minuscule sert à descendre */
#define TOUCHE_W                'w'
#define TOUCHE_A                'a'
#define TOUCHE_S                's'
#define TOUCHE_D                'd'
#define TOUCHE_ECHAP            27

/* Codes renvoyés par _getch() pour les flèches */
#define PREFIXE_TOUCHE_ETENDUE_1 0
#define PREFIXE_TOUCHE_ETENDUE_2 224
#define CODE_FLECHE_HAUT        72
#define CODE_FLECHE_BAS         80
#define CODE_FLECHE_GAUCHE      75
#define CODE_FLECHE_DROITE      77

/* ---------- Console ---------- */
/* Symboles écrits en Unicode (testés dans le Terminal Windows 11) */
#define UNICODE_SNOOPY          0x263B  /* ☻ */
#define UNICODE_OISEAU          0x266A  /* ♪ */
#define UNICODE_HAUT            0x2191  /* ↑ */
#define UNICODE_BAS             0x2193  /* ↓ */
#define UNICODE_GAUCHE          0x2190  /* ← */
#define UNICODE_DROITE          0x2192  /* → */
#define CODE_PAGE_CONSOLE       850
#define NB_COULEURS             16

#define COULEUR_NOIR            0
#define COULEUR_BLEU            1
#define COULEUR_VERT            2
#define COULEUR_CYAN            3
#define COULEUR_ROUGE           4
#define COULEUR_MAGENTA         5
#define COULEUR_MARRON          6
#define COULEUR_GRIS_CLAIR      7
#define COULEUR_GRIS            8
#define COULEUR_BLEU_CLAIR      9
#define COULEUR_VERT_CLAIR      10
#define COULEUR_CYAN_CLAIR      11
#define COULEUR_ROUGE_CLAIR     12
#define COULEUR_MAGENTA_CLAIR   13
#define COULEUR_JAUNE           14
#define COULEUR_BLANC           15

/* ---------- Mise en page de l'écran ---------- */
#define LARGEUR_CASE            2
#define PLATEAU_X               2
#define PLATEAU_Y               2
#define BARRE_Y                 (PLATEAU_Y + LIGNES + 1)
#define HUD_X                   (PLATEAU_X + COLONNES * LARGEUR_CASE + 4)
#define TOUCHES_Y               (BARRE_Y + 2)
#define MESSAGE_Y               (TOUCHES_Y + 5)
#define LARGEUR_ECRAN           79
#define SEUIL_TEMPS_ORANGE      60.0
#define SEUIL_TEMPS_ROUGE       30.0

/* ---------- Fichiers ---------- */
#define FORMAT_CHEMIN_NIVEAU    "data/niveaux/niveau%d.txt"
#define CHEMIN_MOTS_DE_PASSE    "data/motsdepasse.txt"
#define CHEMIN_SCORES           "data/scores.txt"
#define CHEMIN_REGLES           "data/regles.txt"
#define FORMAT_CHEMIN_SAUVEGARDE "saves/%s.txt"
#define ENTETE_SAUVEGARDE       "SNOOPY_SAUVEGARDE"
#define VERSION_SAUVEGARDE      1

/* ---------- Tailles de chaînes ---------- */
#define TAILLE_CHEMIN           256
#define TAILLE_LIGNE            128
#define TAILLE_NOM              32
#define TAILLE_MDP              32
#define MAX_SCORES              200
#define NB_SCORES_AFFICHES      10

#endif /* CONSTANTES_H */
