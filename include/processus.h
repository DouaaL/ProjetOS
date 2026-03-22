/**
 * @file processus.h
 * @brief Definition des structures de donnees pour les processus
 * @authors Arslane (100%)
 */

#ifndef PROCESSUS_H
#define PROCESSUS_H

#define MAX_CYCLES 50

/**
 * @brief Structure representant un cycle CPU ou E/S
 */
typedef struct {
    int duree;  /* Duree en ms */
    int type;   /* 0 = CPU, 1 = E/S */
} Cycle;

/**
 * @brief Etats possibles d'un processus
 */
typedef enum {
    NOUVEAU,
    PRET,
    EN_COURS,
    BLOQUE,
    TERMINE
} EtatProcessus;

/**
 * @brief Structure representant un processus
 */
typedef struct {
    int           pid;
    char          nom[32];
    int           temps_arrivee;
    Cycle         cycles[MAX_CYCLES];
    int           nb_cycles;
    int           cycle_courant;
    EtatProcessus etat;
    int           temps_debut;
    int           temps_fin;
    int           temps_attente_total;
    int           temps_restitution;
    int           temps_reponse;
    int           temps_restant_cpu;
    int           temps_fin_io;
} Processus;

/* Declarations des fonctions */
Processus* creer_processus(int pid, char* nom, int arrivee);
void       detruire_processus(Processus* p);
void       afficher_processus(Processus* p);
void       reinitialiser_processus(Processus* p);

#endif
