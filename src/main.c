#include "config.h"
#include "card.h"
#include <stdio.h>

int main(void) {
    GameConfig cfg;

    if (config_load("config/game.cfg", &cfg)) {
        printf("Configuration chargee avec succes.\n");
    }
    config_print(&cfg);
    fflush(stdout);

    return 0;
}