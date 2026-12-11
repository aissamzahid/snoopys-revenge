/*
 * main.c
 * Point d'entrée : aucune logique de jeu ici.
 */
#include "console.h"
#include "menu.h"

int main(void)
{
    initConsole();
    boucleMenu();
    terminerConsole();
    return 0;
}
