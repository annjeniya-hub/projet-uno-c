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

/* Donne nb cartes du paquet au joueur (s'arrete si le paquet est vide ou la main pleine) */
void distribuer(Paquet *p, Joueur *j, int nb);

/* Retire la carte a la position index de la main et la retourne (l'ordre de la main est garde) */
Carte retirer_carte(Joueur *j, int index);

/* Trie la main : par couleur puis par chiffre, ou par chiffre puis par couleur */
void trier_par_couleur(Joueur *j);
void trier_par_chiffre(Joueur *j);

/* Retourne la couleur que le joueur a le plus en main (pour le choix du bot apres un joker) */
Couleur couleur_preferee(const Joueur *j);

#endif
