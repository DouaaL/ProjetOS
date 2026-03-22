/**
 * @file parseur.c
 * @brief Lecture et parsing du fichier de processus
 * @authors Arslane (100%)
 *
 * Format du fichier d'entree :
 *   # Commentaire
 *   NOM  ARRIVEE  CPU1  IO1  CPU2  IO2 ...
 *
 * Exemple :
 *   P1  0   5  10   3
 *   P2  2   4   6   4
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/parseur.h"

/**
 * @brief Lit un fichier texte et cree les processus en memoire
 * @param chemin  Chemin vers le fichier
 * @param nb_proc Recoit le nombre de processus lus
 * @return Tableau de Processus**, NULL si erreur
 */
Processus** lire_fichier(const char* chemin, int* nb_proc) {
    FILE* f = fopen(chemin, "r");
    if (!f) {
        fprintf(stderr, "Erreur: impossible d'ouvrir '%s'\n", chemin);
        return NULL;
    }

    Processus** liste = malloc(sizeof(Processus*) * 100);
    if (!liste) { fclose(f); return NULL; }

    *nb_proc = 0;
    char ligne[256];

    while (fgets(ligne, sizeof(ligne), f)) {
        /* Ignorer commentaires et lignes vides */
        if (ligne[0] == '#' || ligne[0] == '\n' || ligne[0] == '\r')
            continue;

        /* Lire nom et arrivee */
        char nom[32];
        int  arrivee;
        if (sscanf(ligne, "%s %d", nom, &arrivee) != 2)
            continue;

        Processus* p = creer_processus(*nb_proc, nom, arrivee);
        if (!p) continue;

        /* Copier la ligne pour tokeniser */
        char copie[256];
        strncpy(copie, ligne, 255);

        /* Sauter nom et arrivee */
        char* token = strtok(copie, " \t\n\r"); /* nom    */
        token = strtok(NULL, " \t\n\r");         /* arrivee */
        token = strtok(NULL, " \t\n\r");         /* 1er cycle */

        /* Lire les cycles en alternant CPU(0) et E/S(1) */
        int type = 0;
        while (token != NULL && p->nb_cycles < MAX_CYCLES) {
            int duree = atoi(token);
            if (duree > 0) {
                p->cycles[p->nb_cycles].duree = duree;
                p->cycles[p->nb_cycles].type  = type;
                p->nb_cycles++;
            }
            type  = 1 - type;
            token = strtok(NULL, " \t\n\r");
        }

        /* Init temps_restant_cpu pour SJRF */
        if (p->nb_cycles > 0 && p->cycles[0].type == 0)
            p->temps_restant_cpu = p->cycles[0].duree;

        liste[(*nb_proc)++] = p;
        printf("  [OK] %s : arrivee=%dms, %d cycles\n",
               p->nom, p->temps_arrivee, p->nb_cycles);
    }

    fclose(f);
    printf("[parseur] %d processus charges depuis '%s'\n", *nb_proc, chemin);
    return liste;
}

/**
 * @brief Libere tout le tableau de processus
 * @param procs Tableau a liberer
 * @param nb    Nombre de processus
 */
void liberer_processus(Processus** procs, int nb) {
    if (!procs) return;
    for (int i = 0; i < nb; i++)
        detruire_processus(procs[i]);
    free(procs);
}
