#include "paquet.h"
#include <stdlib.h>

static void ajouter_carte(Paquet *p, Couleur c, Valeur v) {
    p->cartes[p->nb_cartes].couleur = c;
    p->cartes[p->nb_cartes].valeur = v;
    p->nb_cartes++;
}

void creer_paquet(Paquet *p) {
    p->nb_cartes = 0;

    for (int c = BLEU; c <= VERT; c++) {
        /* 1 ZERO */
        ajouter_carte(p, c, ZERO);

        /* 2 fois chaque chiffre de UN a NEUF */
        for (int v = UN; v <= NEUF; v++) {
            for (int i = 0; i < 2; i++) {
                ajouter_carte(p, c, v);
            }
        }

        /* 2 de chaque carte speciale de couleur */
        for (int i = 0; i < 2; i++) {
            ajouter_carte(p, c, PLUS_DEUX);
            ajouter_carte(p, c, SAUT_DE_TOUR);
            ajouter_carte(p, c, CHANGEMENT_DE_SENS);
        }
    }

    /* 4 cartes noires de chaque */
    for (int i = 0; i < 4; i++) {
        ajouter_carte(p, NOIR, CHANGEMENT_DE_COULEUR);
        ajouter_carte(p, NOIR, PLUS_QUATRE);
    }
}

void melanger_paquet(Paquet *p) {
    for (int i = p->nb_cartes - 1; i > 0; i--) {
        int j = rand() % (i + 1);

        Carte tmp = p->cartes[i];
        p->cartes[i] = p->cartes[j];
        p->cartes[j] = tmp;
    }
}

Carte piocher(Paquet *p) {
    p->nb_cartes--;
    return p->cartes[p->nb_cartes];
}

void recharger_pioche(Paquet *pioche, Paquet *defausse) {
    while (defausse->nb_cartes > 0) {
        pioche->cartes[pioche->nb_cartes] = piocher(defausse);
        pioche->nb_cartes++;
    }
    melanger_paquet(pioche);
}
