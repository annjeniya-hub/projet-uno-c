#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "config.h"
#include "carte.h"
#include "joueur.h"
#include "partie.h"

/* ---------- Saisie au clavier ---------- */

/* Lit une ligne tapee au clavier. Quitte le programme s'il n'y a plus rien a lire. */
static void lire_ligne(char *texte, int taille) {
    if (fgets(texte, taille, stdin) == NULL) {
        exit(0);
    }
    texte[strcspn(texte, "\r\n")] = '\0';
}

static void attendre_entree(void) {
    char texte[16];
    printf("(Entree pour continuer)");
    lire_ligne(texte, sizeof(texte));
}

static Couleur demander_couleur(void) {
    char texte[16];
    while (1) {
        printf("Choisis une couleur (0 = Bleu, 1 = Jaune, 2 = Rouge, 3 = Vert) : ");
        lire_ligne(texte, sizeof(texte));
        if (texte[0] >= '0' && texte[0] <= '3' && texte[1] == '\0') {
            return texte[0] - '0';
        }
        printf("Choix invalide.\n");
    }
}

/* ---------- Affichage ---------- */

static void afficher_table(const Partie *partie) {
    printf("\nCarte du dessus : ");
    afficher_carte(&partie->dessus);
    if (partie->dessus.couleur == NOIR) {
        printf("  (couleur demandee : %s)", couleur_en_texte(partie->couleur_active));
    }
    printf("\n");
    if (partie->cartes_a_piocher > 0) {
        printf("Attention : +%d en cours ! Pose un +2 ou un +4, sinon tu pioches %d cartes.\n",
               partie->cartes_a_piocher, partie->cartes_a_piocher);
    }
}

static void afficher_main(const Partie *partie, const Joueur *j) {
    printf("\nTa main (%d cartes) :\n", j->nb_cartes);
    for (int i = 0; i < j->nb_cartes; i++) {
        printf("%2d : ", i);
        afficher_carte(&j->cartes[i]);
        if (peut_poser(partie, &j->cartes[i])) {
            printf("  <- jouable");
        }
        printf("\n");
    }
}

/* ---------- Tours de jeu ---------- */

/* Joue le tour de l'humain. Retourne 1 s'il rejoue (Passe / Inversion). */
static int tour_humain(Partie *partie, Joueur *moi) {
    char texte[16];

    printf("\n================ Ton tour ================");
    afficher_table(partie);
    afficher_main(partie, moi);

    while (1) {
        if (!a_un_coup_possible(partie, moi)) {
            printf("\nAucune carte jouable.");
        }
        printf("\nNumero de la carte, p = piocher, c = trier par couleur, v = trier par chiffre : ");
        lire_ligne(texte, sizeof(texte));

        /* trier la main */
        if (strcmp(texte, "c") == 0 || strcmp(texte, "v") == 0) {
            if (texte[0] == 'c') {
                trier_par_couleur(moi);
            } else {
                trier_par_chiffre(moi);
            }
            afficher_main(partie, moi);
            continue;
        }

        /* piocher */
        if (strcmp(texte, "p") == 0) {
            if (partie->cartes_a_piocher > 0) {
                int nb = subir_penalite(partie, moi);
                printf("Tu pioches %d cartes :\n", nb);
                for (int i = moi->nb_cartes - nb; i < moi->nb_cartes; i++) {
                    printf("   ");
                    afficher_carte(&moi->cartes[i]);
                    printf("\n");
                }
                printf("Tu passes ton tour.\n");
                attendre_entree();
                return 0;
            }

            if (faire_piocher(partie, moi, 1) == 0) {
                printf("Plus aucune carte a piocher, tu passes ton tour.\n");
                return 0;
            }
            int derniere = moi->nb_cartes - 1;
            printf("Tu pioches : ");
            afficher_carte(&moi->cartes[derniere]);
            printf("\n");

            if (!peut_poser(partie, &moi->cartes[derniere])) {
                printf("Elle n'est pas jouable, tu passes ton tour.\n");
                attendre_entree();
                return 0;
            }
            printf("Elle est jouable. La poser ? (o/n) : ");
            lire_ligne(texte, sizeof(texte));
            if (strcmp(texte, "o") != 0) {
                printf("Tu la gardes et tu passes ton tour.\n");
                return 0;
            }
            snprintf(texte, sizeof(texte), "%d", derniere); /* on la pose comme si on avait tape son numero */
        }

        /* poser une carte */
        char *fin;
        long choix = strtol(texte, &fin, 10);
        if (texte[0] == '\0' || *fin != '\0') {
            printf("Commande inconnue.\n");
            continue;
        }
        if (choix < 0 || choix >= moi->nb_cartes) {
            printf("Numero invalide.\n");
            continue;
        }
        if (!peut_poser(partie, &moi->cartes[choix])) {
            printf("Carte non jouable.\n");
            continue;
        }

        int rejoue = poser_carte(partie, moi, (int)choix);
        printf("Tu poses : ");
        afficher_carte(&partie->dessus);
        printf("\n");

        if (partie->dessus.couleur == NOIR && moi->nb_cartes > 0) {
            partie->couleur_active = demander_couleur();
        }
        if (rejoue && moi->nb_cartes > 0) {
            printf("Le bot saute son tour, tu rejoues !\n");
        }
        return rejoue;
    }
}

/* Joue le tour du bot. Retourne 1 s'il rejoue (Passe / Inversion). */
static int tour_bot(Partie *partie, Joueur *bot) {
    printf("\n============== Tour de %s ==============\n", bot->nom);

    int index = choisir_carte_bot(partie, bot);
    int rejoue = 0;

    if (index == -1 && partie->cartes_a_piocher > 0) {
        int nb = subir_penalite(partie, bot);
        printf("%s ne peut pas contrer, il pioche %d cartes et passe son tour.\n", bot->nom, nb);
    } else {
        if (index == -1) {
            faire_piocher(partie, bot, 1);
            printf("%s pioche une carte.\n", bot->nom);
            index = choisir_carte_bot(partie, bot);
        }

        if (index == -1) {
            printf("%s passe son tour.\n", bot->nom);
        } else {
            rejoue = poser_carte(partie, bot, index);
            printf("%s pose : ", bot->nom);
            afficher_carte(&partie->dessus);
            printf("\n");

            if (partie->dessus.couleur == NOIR) {
                partie->couleur_active = couleur_preferee(bot);
                printf("%s choisit la couleur %s.\n", bot->nom, couleur_en_texte(partie->couleur_active));
            }
            if (rejoue && bot->nb_cartes > 0) {
                printf("Tu sautes ton tour, %s rejoue !\n", bot->nom);
            }
        }
    }

    printf("%s a %d cartes.\n", bot->nom, bot->nb_cartes);
    attendre_entree();
    return rejoue;
}

/* ---------- Programme principal ---------- */

int main(void) {
    ConfigJeu cfg;

    if (config_charger("config/jeu.cfg", &cfg)) {
        printf("Configuration chargee avec succes.\n");
    }
    config_afficher(&cfg);

    srand(time(NULL));

    Joueur joueurs[2] = {
        {"Orelia", {{0}}, 0, 0},
        {"Bot", {{0}}, 0, 1}
    };

    Partie partie;
    partie_demarrer(&partie, &joueurs[0], &joueurs[1], cfg.cartes_depart);

    int courant = 0; /* 0 = toi, 1 = le bot */

    /* boucle de jeu : chacun son tour jusqu'a ce que quelqu'un n'ait plus de cartes */
    while (1) {
        Joueur *j = &joueurs[courant];
        int rejoue;

        if (j->est_bot) {
            rejoue = tour_bot(&partie, j);
        } else {
            rejoue = tour_humain(&partie, j);
        }

        if (j->nb_cartes == 0) {
            if (j->est_bot) {
                printf("\n*** %s a gagne ! ***\n", j->nom);
            } else {
                printf("\n*** Bravo %s, tu as gagne ! ***\n", j->nom);
            }
            break;
        }

        if (!rejoue) {
            courant = 1 - courant; /* on passe a l'autre joueur */
        }
    }

    return 0;
}
