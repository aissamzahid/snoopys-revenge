/*
 * test_logique.c
 * Tests des modules sans affichage : make test (depuis la racine du projet).
 */
#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "plateau.h"
#include "niveau.h"
#include "snoopy.h"
#include "blocs.h"
#include "balle.h"
#include "timer.h"
#include "score.h"
#include "motdepasse.h"
#include "sauvegarde.h"
int main(void){
  /* score */
  assert(calculerScoreNiveau(90.4)==9040);
  int tot=0; ajouterScore(&tot,calculerScoreNiveau(90)); ajouterScore(&tot,calculerScoreNiveau(65)); ajouterScore(&tot,calculerScoreNiveau(61));
  assert(tot==21600);
  /* niveaux */
  assert(nombreNiveaux()==4);
  Niveau n; for(int i=1;i<=4;i++) assert(chargerNiveau(i,&n));
  assert(!chargerNiveau(9,&n));
  /* bornes */
  Plateau p; initPlateau(&p); Position h={-1,3}; assert(getCase(&p,h)==ID_HORS_PLATEAU); assert(!setCase(&p,h,1));
  /* deplacement + bord */
  Snoopy s; Position o={0,0}; initSnoopy(&s,o);
  assert(deplacerSnoopy(&p,&s,DIR_HAUT)==DEPLACEMENT_BLOQUE);
  /* cassable */
  Position b={0,1}; setCase(&p,b,ID_CASSABLE);
  assert(deplacerSnoopy(&p,&s,DIR_DROITE)==DEPLACEMENT_BLOQUE); assert(casserBloc(&p,&s)); assert(getCase(&p,b)==ID_VIDE);
  /* poussable une fois */
  setCase(&p,b,ID_POUSSABLE);
  assert(deplacerSnoopy(&p,&s,DIR_DROITE)==DEPLACEMENT_OK); Position b2={0,2}; assert(getCase(&p,b2)==ID_BLOC_POUSSE);
  assert(deplacerSnoopy(&p,&s,DIR_DROITE)==DEPLACEMENT_BLOQUE);
  /* auto */
  initPlateau(&p); initSnoopy(&s,o); setCase(&p,b,ID_POUSSABLE_AUTO);
  assert(deplacerSnoopy(&p,&s,DIR_DROITE)==DEPLACEMENT_OK); Position fin={0,COLONNES-1}; assert(getCase(&p,fin)==ID_BLOC_POUSSE);
  /* bloc contre mur */
  initPlateau(&p); Position m={0,COLONNES-2}; initSnoopy(&s,m); setCase(&p,fin,ID_POUSSABLE);
  assert(deplacerSnoopy(&p,&s,DIR_DROITE)==DEPLACEMENT_BLOQUE);
  /* piege + oiseau */
  initPlateau(&p); initSnoopy(&s,o); setCase(&p,b,ID_OISEAU); assert(deplacerSnoopy(&p,&s,DIR_DROITE)==DEPLACEMENT_OK && s.oiseaux==1);
  setCase(&p,b2,ID_PIEGE); assert(deplacerSnoopy(&p,&s,DIR_DROITE)==DEPLACEMENT_MORT);
  /* apparition */
  initPlateau(&p); setCase(&p,b,ID_APPARITION); gererBlocsApparition(&p,o); assert(getCase(&p,b)==ID_APPARITION_CACHE);
  gererBlocsApparition(&p,b); assert(getCase(&p,b)==ID_APPARITION_CACHE); gererBlocsApparition(&p,o); assert(getCase(&p,b)==ID_APPARITION);
  /* balle */
  Balle ba; initBalle(&ba,o,1); ba.dLigne=-1; ba.dColonne=-1; deplacerBalle(&ba); assert(ba.pos.ligne==1&&ba.pos.colonne==1);
  /* timer pause */
  Timer t; demarrerTimer(&t,120); pauseTimer(&t); double a=tempsRestant(&t); assert(tempsRestant(&t)==a);
  definirTempsRestant(&t,90.4); assert(fabs(tempsRestant(&t)-90.4)<1e-9);
  /* mdp */
  assert(verifierMotDePasse(" wood stock ")==2); assert(verifierMotDePasse("xx")==-1); assert(verifierMotDePasse("")==-1);
  char md[32]; assert(motDePasseDuNiveau(4,md,32)); 
  /* sauvegarde aller-retour */
  Partie P={0}; assert(chargerNiveau(3,&n)); P.numeroNiveau=3; P.vies=2; P.score=9040; P.plateau=n.plateau; initSnoopy(&P.snoopy,n.departSnoopy);
  P.balle=n.balle; demarrerTimer(&P.timer,120); definirTempsRestant(&P.timer,77.5); pauseTimer(&P.timer);
  assert(sauvegarderPartie(&P,"test_ar")); Partie Q={0}; assert(chargerPartie(&Q,"test_ar"));
  assert(Q.numeroNiveau==3&&Q.vies==2&&Q.score==9040&&positionsEgales(Q.snoopy.pos,P.snoopy.pos)&&positionsEgales(Q.balle.pos,P.balle.pos));
  for(int l=0;l<LIGNES;l++)for(int c=0;c<COLONNES;c++)assert(Q.plateau.cases[l][c]==P.plateau.cases[l][c]);
  assert(fabs(tempsRestant(&Q.timer)-77.5)<0.01);
  assert(!chargerPartie(&Q,"inexistant")); assert(!chargerPartie(&Q,"../x")); assert(!nomSauvegardeValide(""));
  FILE*f=fopen("saves/corrompu.txt","w"); fputs("SNOOPY_SAUVEGARDE 1\nniveau 3\nvies abc\n",f); fclose(f); assert(!chargerPartie(&Q,"corrompu"));
  remove("saves/test_ar.txt"); remove("saves/corrompu.txt");
  puts("TOUS LES TESTS PASSENT"); return 0; }
