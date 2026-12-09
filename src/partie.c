#include "partie.h"
#include <stdlib.h>

void partie_demarrer(Partie *partie, Joueur *j1, Joueur *j2, int cartes_depart) {
    partie->defausse.nb_cartes = 0;
    partie->cartes_a_piocher = 0;

    creer_paquet(&partie->pioche);
    melanger_paquet(&partie->pioche);

    distribuer(&partie->pioche, j1, cartes_depart);
    distribuer(&partie->pioche, j2, cartes_depart);

    /* premiere carte du dessus (son effet n'est pas applique) */
    partie->dessus = piocher(&partie->pioche);
    partie->couleur_active = partie->dessus.couleur;
    if (partie->couleur_active == NOIR) {
        partie->couleur_active = rand() % 4; /* joker au depart : couleur au hasard */
    }
}

static int est_carte_plus(const Carte *carte) {
    return carte->valeur == PLUS_DEUX || carte->valeur == PLUS_QUATRE;
}

int peut_poser(const Partie *partie, const Carte *carte) {
    if (partie->cartes_a_piocher > 0) {
        /* regle du groupe : on peut poser un +2 ou un +4 sur un +2 ou un +4 */
        return est_carte_plus(carte);
    }
    return carte_jouable(carte, &partie->dessus, partie->couleur_active);
}

int a_un_coup_possible(const Partie *partie, const Joueur *j) {
    for (int i = 0; i < j->nb_cartes; i++) {
        if (peut_poser(partie, &j->cartes[i])) {
            return 1;
        }
    }
    return 0;
}

int faire_piocher(Partie *partie, Joueur *j, int nb) {
    int avant = j->nb_cartes;

    for (int i = 0; i < nb; i++) {
        if (partie->pioche.nb_cartes == 0) {
            recharger_pioche(&partie->pioche, &partie->defausse);
        }
        distribuer(&partie->pioche, j, 1);
    }
    return j->nb_cartes - avant;
}

int subir_penalite(Partie *partie, Joueur *j) {
    int nb = faire_piocher(partie, j, partie->cartes_a_piocher);
    partie->cartes_a_piocher = 0;
    return nb;
}

int poser_carte(Partie *partie, Joueur *j, int index) {
    /* l'ancienne carte du dessus part dans la defausse */
    partie->defausse.cartes[partie->defausse.nb_cartes] = partie->dessus;
    partie->defausse.nb_cartes++;

    partie->dessus = retirer_carte(j, index);
    if (partie->dessus.couleur != NOIR) {
        partie->couleur_active = partie->dessus.couleur;
    }

    switch (partie->dessus.valeur) {
        case PLUS_DEUX:
            partie->cartes_a_piocher += 2;
            return 0;
        case PLUS_QUATRE:
            partie->cartes_a_piocher += 4;
            return 0;
        case SAUT_DE_TOUR:
        case CHANGEMENT_DE_SENS:
            /* a 2 joueurs, Passe et Inversion font rejouer le meme joueur */
            return 1;
        default:
            return 0;
    }
}

int choisir_carte_bot(const Partie *partie, const Joueur *bot) {
    for (int i = 0; i < bot->nb_cartes; i++) {
        if (peut_poser(partie, &bot->cartes[i])) {
            return i;
        }
    }
    return -1;
}
