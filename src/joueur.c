#include "joueur.h"

void distribuer(Paquet *p, Joueur *j, int nb) {
    for (int i = 0; i < nb; i++) {
        j->cartes[j->nb_cartes] = piocher(p);
        j->nb_cartes++;
    }
}

Carte retirer_carte(Joueur *j, int index) {
    Carte c = j->cartes[index];
    j->cartes[index] = j->cartes[j->nb_cartes - 1];
    j->nb_cartes--;
    return c;
}

int a_une_carte_jouable(const Joueur *j, const Carte *dessus, Couleur couleur_active) {
    for (int i = 0; i < j->nb_cartes; i++) {
        if (carte_jouable(&j->cartes[i], dessus, couleur_active)) {
            return 1;
        }
    }
    return 0;
}