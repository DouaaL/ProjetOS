/**
 * @file scheduler.h
 * @brief Interface commune pour tous les algorithmes d'ordonnancement
 * @authors Arslane (100%)
 *
 * POUR AJOUTER UN NOUVEL ALGORITHME :
 * 1. Creer mon_algo.c dans src/
 * 2. Creer mon_algo.h dans include/
 * 3. Implementer : void simuler_mon_algo(Processus**, int, Metriques*)
 * 4. Ajouter le cas dans main.c
 * C'est tout !
 */

#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "processus.h"
#include "metriques.h"

/**
 * @brief Algorithme FIFO - First In First Out
 * @param procs  Tableau des processus
 * @param nb     Nombre de processus
 * @param m      Structure pour stocker les metriques
 */
void simuler_fifo(Processus** procs, int nb, Metriques* m);

/**
 * @brief Algorithme SJF - Shortest Job First
 * @param procs  Tableau des processus
 * @param nb     Nombre de processus
 * @param m      Structure pour stocker les metriques
 */
void simuler_sjf(Processus** procs, int nb, Metriques* m);

/**
 * @brief Algorithme SJRF - Shortest Job Remaining First (preemptif)
 * @param procs  Tableau des processus
 * @param nb     Nombre de processus
 * @param m      Structure pour stocker les metriques
 */
void simuler_sjrf(Processus** procs, int nb, Metriques* m);

/**
 * @brief Algorithme RR - Round Robin
 * @param procs   Tableau des processus
 * @param nb      Nombre de processus
 * @param quantum Temps maximum par tour en ms
 * @param m       Structure pour stocker les metriques
 */
void simuler_rr(Processus** procs, int nb, int quantum, Metriques* m);

#endif
