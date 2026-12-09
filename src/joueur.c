#include "joueur.h"

void distribuer(Paquet *p, Joueur *j, int nb) {
    for (int i = 0; i < nb; i++) {
        if (p->nb_cartes == 0 || j->nb_cartes >= MAX_CARTES_MAIN) {
            return; /* paquet vide ou main pleine : on arrete */
        }
        j->cartes[j->nb_cartes] = piocher(p);
        j->nb_cartes++;
    }
}

Carte retirer_carte(Joueur *j, int index) {
    Carte c = j->cartes[index];

    /* on decale toutes les cartes suivantes d'une case vers la gauche,
       comme ca la main reste triee */
    for (int i = index; i < j->nb_cartes - 1; i++) {
        j->cartes[i] = j->cartes[i + 1];
    }
    j->nb_cartes--;
    return c;
}

/* Retourne 1 si la carte a doit passer avant la carte b */
static int avant(const Carte *a, const Carte *b, int par_couleur) {
    if (par_couleur) {
        if (a->couleur != b->couleur) {
            return a->couleur < b->couleur;
        }
        return a->valeur < b->valeur;
    }
    if (a->valeur != b->valeur) {
        return a->valeur < b->valeur;
    }
    return a->couleur < b->couleur;
}

/* Tri par insertion : on prend chaque carte et on la remonte a sa place */
static void trier_main(Joueur *j, int par_couleur) {
    for (int i = 1; i < j->nb_cartes; i++) {
        Carte carte = j->cartes[i];
        int k = i - 1;
        while (k >= 0 && avant(&carte, &j->cartes[k], par_couleur)) {
            j->cartes[k + 1] = j->cartes[k];
            k--;
        }
        j->cartes[k + 1] = carte;
    }
}

void trier_par_couleur(Joueur *j) {
    trier_main(j, 1);
}

void trier_par_chiffre(Joueur *j) {
    trier_main(j, 0);
}

Couleur couleur_preferee(const Joueur *j) {
    int compte[4] = {0, 0, 0, 0};

    for (int i = 0; i < j->nb_cartes; i++) {
        if (j->cartes[i].couleur != NOIR) {
            compte[j->cartes[i].couleur]++;
        }
    }

    int meilleure = 0;
    for (int c = 1; c < 4; c++) {
        if (compte[c] > compte[meilleure]) {
            meilleure = c;
        }
    }
    return meilleure;
}
