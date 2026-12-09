#ifndef PAQUET_H
#define PAQUET_H

#include "carte.h"

#define TAILLE_PAQUET 108

typedef struct {
    Carte cartes[TAILLE_PAQUET];
    int nb_cartes;
} Paquet;

/* Remplit le paquet avec les 108 cartes du Uno */
void creer_paquet(Paquet *p);

/* Melange le paquet (algorithme de Fisher-Yates) */
void melanger_paquet(Paquet *p);

/* Retire et retourne la carte du dessus du paquet */
Carte piocher(Paquet *p);

/* Remet les cartes de la defausse dans la pioche et melange */
void recharger_pioche(Paquet *pioche, Paquet *defausse);

#endif
