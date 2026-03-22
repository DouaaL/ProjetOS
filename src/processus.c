/**
 * @file processus.c
 * @brief Implementation de la gestion des processus
 * @authors Arslane (100%)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/processus.h"

/**
 * @brief Cree et initialise un nouveau processus
 * @param pid     Identifiant unique du processus
 * @param nom     Nom du processus (ex: "P1")
 * @param arrivee Temps d'arrivee en ms
 * @return Pointeur vers le processus cree, NULL si echec
 */
Processus* creer_processus(int pid, char* nom, int arrivee) {
    Processus* p = malloc(sizeof(Processus));
    if (!p) {
        fprintf(stderr, "Erreur: malloc echoue pour processus %d\n", pid);
        return NULL;
    }

    p->pid               = pid;
    strncpy(p->nom, nom, 31);
    p->nom[31]           = '\0';
    p->temps_arrivee     = arrivee;
    p->nb_cycles         = 0;
    p->cycle_courant     = 0;
    p->etat              = NOUVEAU;
    p->temps_debut       = -1;
    p->temps_fin         = -1;
    p->temps_attente_total = 0;
    p->temps_restitution = 0;
    p->temps_reponse     = 0;
    p->temps_restant_cpu = 0;
    p->temps_fin_io      = -1;

    return p;
}

/**
 * @brief Libere la memoire d'un processus
 * @param p Pointeur vers le processus a detruire
 */
void detruire_processus(Processus* p) {
    if (p) free(p);
}

/**
 * @brief Affiche les informations d'un processus (utile pour debug)
 * @param p Pointeur vers le processus a afficher
 */
void afficher_processus(Processus* p) {
    if (!p) return;
    printf("Processus %s (pid=%d) arrivee=%dms cycles=%d\n",
           p->nom, p->pid, p->temps_arrivee, p->nb_cycles);
    for (int i = 0; i < p->nb_cycles; i++) {
        printf("  cycle[%d] : %s duree=%dms\n",
               i,
               p->cycles[i].type == 0 ? "CPU" : "E/S",
               p->cycles[i].duree);
    }
}

/**
 * @brief Remet un processus a son etat initial (pour relancer une simulation)
 * @param p Pointeur vers le processus a reinitialiser
 */
void reinitialiser_processus(Processus* p) {
    if (!p) return;
    p->cycle_courant       = 0;
    p->etat                = NOUVEAU;
    p->temps_debut         = -1;
    p->temps_fin           = -1;
    p->temps_attente_total = 0;
    p->temps_restitution   = 0;
    p->temps_reponse       = 0;
    p->temps_restant_cpu   = (p->nb_cycles > 0) ? p->cycles[0].duree : 0;
    p->temps_fin_io        = -1;
}
