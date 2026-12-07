#ifndef CONFIG_H
#define CONFIG_H

typedef struct {
    int nb_players;
    int start_cards;
    int missions_visible;
    int bonus_points;
} GameConfig;

void config_set_defaults(GameConfig *cfg);
int config_load(const char *path, GameConfig *cfg);
void config_print(const GameConfig *cfg);

#endif