#ifndef PARTIE_H
#define PARTIE_H

#include "carte.h"
#include "paquet.h"
#include "joueur.h"

/* Tout ce qui decrit la partie en cours (aucun affichage ici, que de la logique) */
typedef struct {
    Paquet pioche;
    Paquet defausse;        /* cartes deja posees, sauf celle du dessus */
    Carte dessus;
    Couleur couleur_active; /* couleur a jouer (utile apres un joker) */
    int cartes_a_piocher;   /* penalite cumulee des +2 et +4 */
} Partie;

/* Prepare la pioche, distribue les cartes et retourne la premiere carte */
void partie_demarrer(Partie *partie, Joueur *j1, Joueur *j2, int cartes_depart);

/* Retourne 1 si la carte peut etre posee maintenant.
   S'il y a une penalite en cours, seuls un +2 ou un +4 peuvent etre poses. */
int peut_poser(const Partie *partie, const Carte *carte);

/* Retourne 1 si le joueur a au moins une carte qu'il peut poser */
int a_un_coup_possible(const Partie *partie, const Joueur *j);

/* Fait piocher nb cartes au joueur (recharge la pioche avec la defausse si besoin).
   Retourne le nombre de cartes vraiment piochees. */
int faire_piocher(Partie *partie, Joueur *j, int nb);

/* Le joueur subit la penalite des +2 / +4 : il pioche tout et la penalite repart a 0.
   Retourne le nombre de cartes piochees. */
int subir_penalite(Partie *partie, Joueur *j);

/* Pose la carte numero index du joueur et applique son effet.
   Retourne 1 si le meme joueur rejoue (Passe ou Inversion a 2 joueurs), 0 sinon. */
int poser_carte(Partie *partie, Joueur *j, int index);

/* Retourne la position de la carte que le bot pose, ou -1 s'il ne peut rien poser */
int choisir_carte_bot(const Partie *partie, const Joueur *bot);

#endif
