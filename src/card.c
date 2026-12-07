#include "card.h"
#include <stdio.h>

static const char *color_to_string(CardColor color) {
    switch (color) {
        case COLOR_RED:    return "Rouge";
        case COLOR_YELLOW: return "Jaune";
        case COLOR_GREEN:  return "Vert";
        case COLOR_BLUE:   return "Bleu";
        case COLOR_WILD:   return "Noir";
        default:           return "?";
    }
}

static const char *type_to_string(CardType type) {
    switch (type) {
        case CARD_0:              return "0";
        case CARD_1:              return "1";
        case CARD_2:              return "2";
        case CARD_3:              return "3";
        case CARD_4:              return "4";
        case CARD_5:              return "5";
        case CARD_6:              return "6";
        case CARD_7:              return "7";
        case CARD_8:              return "8";
        case CARD_9:              return "9";
        case CARD_SKIP:           return "Passer";
        case CARD_REVERSE:        return "Inversion";
        case CARD_DRAW_TWO:       return "+2";
        case CARD_WILD:           return "Joker";
        case CARD_WILD_DRAW_FOUR: return "+4";
        default:                  return "?";
    }
}

void card_print(const Card *card) {
    if (!card) return;
    printf("[%s %s]", color_to_string(card->color), type_to_string(card->type));
}

int card_can_play(const Card *card, const Card *top_card, CardColor active_color) {
    if (!card || !top_card) return 0;

    /* Un Joker ou un +4 peut toujours etre joue */
    if (card->color == COLOR_WILD) {
        return 1;
    }

    /* Meme couleur que la couleur active ou meme symbole/chiffre */
    if (card->color == active_color || card->type == top_card->type) {
        return 1;
    }

    return 0;
}