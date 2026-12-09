#include "carte.h"
#include <stdio.h>

static const char *couleur_en_texte(Couleur couleur) {
    switch (couleur) {
        case BLEU:  return "Bleu";
        case JAUNE: return "Jaune";
        case ROUGE: return "Rouge";
        case VERT:  return "Vert";
        case NOIR:  return "Noir";
        default:    return "?";
    }
}

static const char *valeur_en_texte(Valeur valeur) {
    switch (valeur) {
        case ZERO:                  return "0";
        case UN:                    return "1";
        case DEUX:                  return "2";
        case TROIS:                 return "3";
        case QUATRE:                return "4";
        case CINQ:                  return "5";
        case SIX:                   return "6";
        case SEPT:                  return "7";
        case HUIT:                  return "8";
        case NEUF:                  return "9";
        case PLUS_QUATRE:           return "+4";
        case PLUS_DEUX:             return "+2";
        case SAUT_DE_TOUR:          return "Passe";
        case CHANGEMENT_DE_SENS:    return "Inversion";
        case CHANGEMENT_DE_COULEUR: return "Joker";
        default:                    return "?";
    }
}

void afficher_carte(const Carte *carte) {
    if (!carte) {
        return;
    }
    printf("[%s %s]", couleur_en_texte(carte->couleur), valeur_en_texte(carte->valeur));
}

int carte_jouable(const Carte *carte, const Carte *dessus, Couleur couleur_active) {
    if (!carte || !dessus) {
        return 0;
    }
    if (carte->couleur == NOIR) {
        return 1;
    }
    if (carte->couleur == couleur_active || carte->valeur == dessus->valeur) {
        return 1;
    }
    return 0;
}
