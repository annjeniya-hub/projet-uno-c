#ifndef CONFIG_H
#define CONFIG_H

typedef struct {
    int nb_joueurs;
    int cartes_depart;
    int missions_visibles;
    int points_bonus;
} ConfigJeu;

void config_par_defaut(ConfigJeu *cfg);
int config_charger(const char *chemin, ConfigJeu *cfg);
void config_afficher(const ConfigJeu *cfg);

#endif
