#ifndef JOUEUR_H
#define JOUEUR_H

#include "carte.h"
#include "paquet.h"

#define MAX_CARTES_MAIN 30

typedef struct {
    char nom[20];
    Carte cartes[MAX_CARTES_MAIN];
    int nb_cartes;
    int est_bot;
} Joueur;

/* Donne nb cartes du paquet au joueur */
void distribuer(Paquet *p, Joueur *j, int nb);

/* Retire la carte a la position index de la main et la retourne */
Carte retirer_carte(Joueur *j, int index);

/* Retourne 1 si le joueur a au moins une carte jouable, 0 sinon */
int a_une_carte_jouable(const Joueur *j, const Carte *dessus, Couleur couleur_active);

#endif
