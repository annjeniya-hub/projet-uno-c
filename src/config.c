#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Enleve les espaces au debut et a la fin d'une chaine */
static char *nettoyer(char *str) {
    char *fin;
    while (isspace((unsigned char)*str)) {
        str++;
    }
    if (*str == '\0') {
        return str;
    }
    fin = str + strlen(str) - 1;
    while (fin > str && isspace((unsigned char)*fin)) {
        *fin = '\0';
        fin--;
    }
    return str;
}

void config_par_defaut(ConfigJeu *cfg) {
    if (!cfg) {
        return;
    }
    cfg->nb_joueurs = 3;
    cfg->cartes_depart = 7;
    cfg->missions_visibles = 0;
    cfg->points_bonus = 50;
}

int config_charger(const char *chemin, ConfigJeu *cfg) {
    FILE *fichier;
    char ligne[256];

    if (!cfg) {
        return 0;
    }
    config_par_defaut(cfg);

    fichier = fopen(chemin, "r");
    if (!fichier) {
        fprintf(stderr, "Attention : impossible d'ouvrir %s, valeurs par defaut utilisees.\n", chemin);
        return 0;
    }

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        char *egal;
        char *cle;
        char *texte_valeur;
        char *fin;
        long valeur;

        ligne[strcspn(ligne, "\r\n")] = '\0';
        cle = nettoyer(ligne);

        /* Ligne vide ou commentaire */
        if (cle[0] == '\0' || cle[0] == '#') {
            continue;
        }

        egal = strchr(cle, '=');
        if (!egal) {
            continue;
        }

        *egal = '\0';
        cle = nettoyer(cle);
        texte_valeur = nettoyer(egal + 1);

        valeur = strtol(texte_valeur, &fin, 10);
        if (texte_valeur[0] == '\0' || *fin != '\0') {
            continue;
        }

        if (strcmp(cle, "nb_joueurs") == 0 && valeur >= 2 && valeur <= 4) {
            cfg->nb_joueurs = (int)valeur;
        } else if (strcmp(cle, "cartes_depart") == 0 && valeur > 0) {
            cfg->cartes_depart = (int)valeur;
        } else if (strcmp(cle, "missions_visibles") == 0 && (valeur == 0 || valeur == 1)) {
            cfg->missions_visibles = (int)valeur;
        } else if (strcmp(cle, "points_bonus") == 0 && valeur >= 0) {
            cfg->points_bonus = (int)valeur;
        }
    }

    fclose(fichier);
    return 1;
}

void config_afficher(const ConfigJeu *cfg) {
    if (!cfg) {
        return;
    }
    printf("=== Configuration UNO ===\n");
    printf("Nombre de joueurs : %d\n", cfg->nb_joueurs);
    printf("Cartes de depart  : %d\n", cfg->cartes_depart);
    printf("Missions visibles : %s\n", cfg->missions_visibles ? "oui" : "non");
    printf("Points bonus      : %d\n", cfg->points_bonus);
}
