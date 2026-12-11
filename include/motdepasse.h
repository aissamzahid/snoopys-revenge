/*
 * motdepasse.h
 * Mots de passe des niveaux (lus dans data/motsdepasse.txt).
 */
#ifndef MOTDEPASSE_H
#define MOTDEPASSE_H

/* Copie dans mdp le mot de passe du niveau numero.
   Retour : 1 si trouvé, 0 sinon (mdp vaut alors "?"). */
int motDePasseDuNiveau(int numero, char *mdp, int taille);

/* Retour : numéro du niveau correspondant à la saisie, ou -1.
   Insensible à la casse et aux espaces. */
int verifierMotDePasse(const char *saisie);

#endif /* MOTDEPASSE_H */
