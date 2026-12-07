#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static char *trim(char *str) {
    char *end;
    while (isspace((unsigned char)*str)) {
        str++;
    }
    if (*str == '\0') {
        return str;
    }
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) {
        *end = '\0';
        end--;
    }
    return str;
}

void config_set_defaults(GameConfig *cfg) {
    if (!cfg) {
        return;
    }
    cfg->nb_players = 3;
    cfg->start_cards = 7;
    cfg->missions_visible = 0;
    cfg->bonus_points = 50;
}

int config_load(const char *path, GameConfig *cfg) {
    FILE *file;
    char line[256];

    if (!cfg) {
        return 0;
    }
    config_set_defaults(cfg);

    file = fopen(path, "r");
    if (!file) {
        fprintf(stderr, "Attention : impossible d'ouvrir %s, valeurs par defaut utilisees.\n", path);
        return 0;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        char *eq;
        char *key;
        char *val_str;
        char *endptr;
        long val;

        line[strcspn(line, "\r\n")] = '\0';
        key = trim(line);

        if (key[0] == '\0' || key[0] == '#') {
            continue;
        }

        eq = strchr(key, '=');
        if (!eq) {
            continue;
        }

        *eq = '\0';
        key = trim(key);
        val_str = trim(eq + 1);

        val = strtol(val_str, &endptr, 10);
        if (val_str[0] == '\0' || *endptr != '\0') {
            continue;
        }

        if (strcmp(key, "nb_players") == 0 && val >= 2 && val <= 4) {
            cfg->nb_players = (int)val;
        } else if (strcmp(key, "start_cards") == 0 && val > 0) {
            cfg->start_cards = (int)val;
        } else if (strcmp(key, "missions_visible") == 0 && (val == 0 || val == 1)) {
            cfg->missions_visible = (int)val;
        } else if (strcmp(key, "bonus_points") == 0 && val >= 0) {
            cfg->bonus_points = (int)val;
        }
    }

    fclose(file);
    return 1;
}

void config_print(const GameConfig *cfg) {
    if (!cfg) {
        return;
    }
    printf("=== Configuration UNO ===\n");
    printf("Nombre de joueurs : %d\n", cfg->nb_players);
    printf("Cartes de depart  : %d\n", cfg->start_cards);
    printf("Missions visibles : %s\n", cfg->missions_visible ? "oui" : "non");
    printf("Points bonus      : %d\n", cfg->bonus_points);
}