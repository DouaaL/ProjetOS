/**
 * @file parseur.h
 * @brief Declaration des fonctions de lecture du fichier d'entree
 * @authors Arslane (100%)
 */

#ifndef PARSEUR_H
#define PARSEUR_H

#include "processus.h"

Processus** lire_fichier(const char* chemin, int* nb_proc);
void        liberer_processus(Processus** procs, int nb);

#endif
