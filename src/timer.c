/*
 * timer.c
 * Chronomètre basé sur l'horloge réelle du système
 * (clock() mesure le temps processeur sur certains systèmes : à éviter).
 */
#ifndef _WIN32
#define _POSIX_C_SOURCE 199309L
#endif
#include "timer.h"

#ifdef _WIN32
#include <windows.h>

double horlogeMs(void)
{
    return (double)GetTickCount();
}
#else
#include <time.h>

double horlogeMs(void)
{
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec * MS_PAR_SECONDE + (double)ts.tv_nsec / 1.0e6;
}
#endif

void demarrerTimer(Timer *t, double dureeSecondes)
{
    t->debutMs = horlogeMs();
    t->ecouleMs = 0.0;
    t->dureeMs = dureeSecondes * MS_PAR_SECONDE;
    t->enPause = 0;
}

double tempsEcoule(const Timer *t)
{
    double ms = t->ecouleMs;

    if (!t->enPause) {
        ms += horlogeMs() - t->debutMs;
    }
    return ms / MS_PAR_SECONDE;
}

double tempsRestant(const Timer *t)
{
    double restant = t->dureeMs / MS_PAR_SECONDE - tempsEcoule(t);

    return restant > 0.0 ? restant : 0.0;
}

void pauseTimer(Timer *t)
{
    if (!t->enPause) {
        t->ecouleMs += horlogeMs() - t->debutMs;
        t->enPause = 1;
    }
}

void reprendreTimer(Timer *t)
{
    if (t->enPause) {
        t->debutMs = horlogeMs();
        t->enPause = 0;
    }
}

void definirTempsRestant(Timer *t, double secondes)
{
    double restantMs = secondes * MS_PAR_SECONDE;

    if (restantMs < 0.0) {
        restantMs = 0.0;
    }
    if (restantMs > t->dureeMs) {
        restantMs = t->dureeMs;
    }
    t->ecouleMs = t->dureeMs - restantMs;
    t->debutMs = horlogeMs();
}
