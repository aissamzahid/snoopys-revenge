/*
 * console.c
 * Couche basse Windows (windows.h + conio.h).
 */
#include "console.h"
#include "constantes.h"

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>
#include <conio.h>

/* Retour : le handle de sortie de la console. */
static HANDLE sortieConsole(void)
{
    return GetStdHandle(STD_OUTPUT_HANDLE);
}

/* Convertit un code lu par _getch() en touche du jeu.
   code : premier code lu. Retour : TOUCHE_* ou caractère en minuscule. */
static int convertirTouche(int code)
{
    if (code == PREFIXE_TOUCHE_ETENDUE_1 || code == PREFIXE_TOUCHE_ETENDUE_2) {
        switch (_getch()) {
            case CODE_FLECHE_HAUT:   return TOUCHE_HAUT;
            case CODE_FLECHE_BAS:    return TOUCHE_BAS;
            case CODE_FLECHE_GAUCHE: return TOUCHE_GAUCHE;
            case CODE_FLECHE_DROITE: return TOUCHE_DROITE;
            default:                 return TOUCHE_AUCUNE;
        }
    }
    return code;
}

/* Se place dans le dossier de l'exécutable pour trouver data/ et saves/,
   même si le jeu est lancé depuis un autre dossier. */
static void allerDansDossierExecutable(void)
{
    char chemin[MAX_PATH];
    char *separateur;
    DWORD lg = GetModuleFileNameA(NULL, chemin, MAX_PATH);

    if (lg == 0 || lg >= MAX_PATH) {
        return;
    }
    separateur = strrchr(chemin, '\\');
    if (separateur != NULL) {
        *separateur = '\0';
        SetCurrentDirectoryA(chemin);
    }
}

void initConsole(void)
{
    allerDansDossierExecutable();
    SetConsoleOutputCP(CODE_PAGE_CONSOLE);
    SetConsoleCP(CODE_PAGE_CONSOLE);
    SetConsoleTitleA("La revanche de Snoopy");
    cacherCurseur(1);
    resetCouleur();
    effacerEcran();
}

void terminerConsole(void)
{
    resetCouleur();
    effacerEcran();
    cacherCurseur(0);
}

void gotoxy(int x, int y)
{
    COORD c;
    c.X = (SHORT)x;
    c.Y = (SHORT)y;
    fflush(stdout);
    SetConsoleCursorPosition(sortieConsole(), c);
}

void effacerEcran(void)
{
    HANDLE h = sortieConsole();
    CONSOLE_SCREEN_BUFFER_INFO info;
    DWORD ecrits;
    DWORD taille;
    COORD origine = {0, 0};

    fflush(stdout);
    if (!GetConsoleScreenBufferInfo(h, &info)) {
        return;
    }
    taille = (DWORD)info.dwSize.X * (DWORD)info.dwSize.Y;
    FillConsoleOutputCharacterA(h, ' ', taille, origine, &ecrits);
    FillConsoleOutputAttribute(h, info.wAttributes, taille, origine, &ecrits);
    SetConsoleCursorPosition(h, origine);
}

void cacherCurseur(int cacher)
{
    CONSOLE_CURSOR_INFO info;
    HANDLE h = sortieConsole();

    if (GetConsoleCursorInfo(h, &info)) {
        info.bVisible = cacher ? FALSE : TRUE;
        SetConsoleCursorInfo(h, &info);
    }
}

void afficherUnicode(unsigned int codePoint)
{
    WCHAR caractere = (WCHAR)codePoint;
    DWORD ecrits;

    fflush(stdout);
    WriteConsoleW(sortieConsole(), &caractere, 1, &ecrits, NULL);
}

void setCouleur(int texte, int fond)
{
    fflush(stdout);
    SetConsoleTextAttribute(sortieConsole(), (WORD)(fond * NB_COULEURS + texte));
}

void resetCouleur(void)
{
    setCouleur(COULEUR_GRIS_CLAIR, COULEUR_NOIR);
}

int lireTouche(void)
{
    if (!_kbhit()) {
        return TOUCHE_AUCUNE;
    }
    return convertirTouche(_getch());
}

int attendreTouche(void)
{
    int touche;

    do {
        touche = convertirTouche(_getch());
    } while (touche == TOUCHE_AUCUNE);
    return touche;
}

void viderClavier(void)
{
    while (_kbhit()) {
        _getch();
    }
}

void attendreMs(int ms)
{
    Sleep((DWORD)ms);
}

void lireLigne(char *buffer, int taille)
{
    size_t longueur;
    int c;

    if (buffer == NULL || taille <= 0) {
        return;
    }
    viderClavier();
    cacherCurseur(0);
    fflush(stdout);
    if (fgets(buffer, taille, stdin) == NULL) {
        buffer[0] = '\0';
        clearerr(stdin);
    } else if (strchr(buffer, '\n') == NULL) {
        /* saisie trop longue : on jette le reste de la ligne */
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
    longueur = strlen(buffer);
    while (longueur > 0 && isspace((unsigned char)buffer[longueur - 1])) {
        buffer[--longueur] = '\0';
    }
    cacherCurseur(1);
}
