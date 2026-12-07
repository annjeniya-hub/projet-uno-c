#ifndef CARD_H
#define CARD_H

typedef enum {
    COLOR_RED,
    COLOR_YELLOW,
    COLOR_GREEN,
    COLOR_BLUE,
    COLOR_WILD
} CardColor;

typedef enum {
    CARD_0 = 0,
    CARD_1,
    CARD_2,
    CARD_3,
    CARD_4,
    CARD_5,
    CARD_6,
    CARD_7,
    CARD_8,
    CARD_9,
    CARD_SKIP,
    CARD_REVERSE,
    CARD_DRAW_TWO,
    CARD_WILD,
    CARD_WILD_DRAW_FOUR
} CardType;

typedef struct {
    CardColor color;
    CardType type;
} Card;

/* Affiche une carte lisiblement dans le terminal (ex: [Rouge 7]) */
void card_print(const Card *card);

/* Retourne 1 si la carte peut etre jouee sur la carte du dessus de la defausse */
int card_can_play(const Card *card, const Card *top_card, CardColor active_color);

#endif