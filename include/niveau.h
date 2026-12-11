/*
 * niveau.h
 * Chargement et vérification des fichiers de niveau.
 */
#ifndef NIVEAU_H
#define NIVEAU_H

#include "types.h"

/* Charge data/niveaux/niveau<numero>.txt.
   Snoopy et la balle sont retirés du plateau et placés dans la structure.
   Retour : 1 si le niveau est chargé et valide, 0 sinon. */
int chargerNiveau(int numero, Niveau *niveau);

/* Retour : 1 si le fichier du niveau existe. */
int niveauExiste(int numero);

/* Retour : nombre de niveaux consécutifs disponibles à partir du niveau 1. */
int nombreNiveaux(void);

/* Vérifie un plateau brut (avant extraction) : 1 Snoopy, 4 oiseaux,
   au plus une balle, identifiants valides. Retour : 1 si valide. */
int verifierNiveau(const Plateau *p);

#endif /* NIVEAU_H */
