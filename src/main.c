#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "config.h"
#include "carte.h"
#include "paquet.h"
#include "joueur.h"

int main(void) {
    ConfigJeu cfg;

    if (config_charger("config/jeu.cfg", &cfg)) {
        printf("Configuration chargee avec succes.\n");
    }
    config_afficher(&cfg);
    printf("\n");

    srand(time(NULL));

    Paquet p;
    creer_paquet(&p);
    melanger_paquet(&p);

    Joueur moi = {"Orelia", {{0}}, 0, 0};
    Joueur bot = {"Bot", {{0}}, 0, 1};

    distribuer(&p, &moi, cfg.cartes_depart);
    distribuer(&p, &bot, cfg.cartes_depart);

    Carte dessus = piocher(&p);
    Couleur couleur_active = dessus.couleur;
    if (couleur_active == NOIR) {
        couleur_active = rand() % 4; /* joker au depart : couleur au hasard */
    }

    printf("Carte du dessus : ");
    afficher_carte(&dessus);
    printf("\n\nMain de %s :\n", moi.nom);

    for (int i = 0; i < moi.nb_cartes; i++) {
        printf("%d : ", i);
        afficher_carte(&moi.cartes[i]);
        printf("\n");
    }

        if (!a_une_carte_jouable(&moi, &dessus, couleur_active)) {
        printf("\nAucune carte jouable, tu pioches : ");
        distribuer(&p, &moi, 1);
        afficher_carte(&moi.cartes[moi.nb_cartes - 1]);
        printf("\n");

        if (!a_une_carte_jouable(&moi, &dessus, couleur_active)) {
            printf("Toujours rien de jouable, tu passes ton tour.\n");
            printf("Il te reste %d cartes.\n", moi.nb_cartes);
            return 0;
        }
        printf("Cette carte est jouable : c'est la numero %d.\n", moi.nb_cartes - 1);
    }

    int choix;
    while (1) {
        printf("\nNumero de la carte a poser : ");
        if (scanf("%d", &choix) != 1) {
            while (getchar() != '\n') {
            } /* vide la saisie si on a tape autre chose qu'un nombre */
            printf("Tape un nombre.\n");
        } else if (choix < 0 || choix >= moi.nb_cartes) {
            printf("Numero invalide.\n");
        } else if (!carte_jouable(&moi.cartes[choix], &dessus, couleur_active)) {
            printf("Carte non jouable.\n");
        } else {
            break;
        }
    }

    dessus = retirer_carte(&moi, choix);
    printf("\nTu as pose : ");
    afficher_carte(&dessus);
    printf("\nIl te reste %d cartes.\n", moi.nb_cartes);

    return 0;
}
