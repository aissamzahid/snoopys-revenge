/*
 * console_factice.c
 * Remplace console.c pour les tests : aucune sortie écran, aucun clavier.
 */
#include "console.h"
void initConsole(void){} void terminerConsole(void){} void gotoxy(int x,int y){(void)x;(void)y;}
void effacerEcran(void){} void afficherUnicode(unsigned int c){(void)c;} void cacherCurseur(int c){(void)c;} void setCouleur(int a,int b){(void)a;(void)b;}
void resetCouleur(void){} int lireTouche(void){return 0;} int attendreTouche(void){return 0;}
void viderClavier(void){} void attendreMs(int m){(void)m;} void lireLigne(char*b,int t){(void)t;b[0]=0;}
