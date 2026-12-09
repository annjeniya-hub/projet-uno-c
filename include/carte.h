#ifndef CARTE_H
#define CARTE_H

typedef enum {
    BLEU,
    JAUNE,
    ROUGE,
    VERT,
    NOIR
} Couleur;

typedef enum {
    ZERO,
    UN,
    DEUX,
    TROIS,
    QUATRE,
    CINQ,
    SIX,
    SEPT,
    HUIT,
    NEUF,
    PLUS_QUATRE,
    PLUS_DEUX,
    SAUT_DE_TOUR,
    CHANGEMENT_DE_SENS,
    CHANGEMENT_DE_COULEUR
} Valeur;

typedef struct {
    Couleur couleur;
    Valeur valeur;
} Carte;

/* Retourne le nom d'une couleur, par exemple "Rouge" */
const char *couleur_en_texte(Couleur couleur);

/* Affiche une carte dans le terminal, par exemple [Rouge 7] */
void afficher_carte(const Carte *carte);

/* Retourne 1 si la carte peut etre posee sur la carte du dessus, 0 sinon.
   couleur_active : la couleur a jouer (utile apres un joker). */
int carte_jouable(const Carte *carte, const Carte *dessus, Couleur couleur_active);

#endif
