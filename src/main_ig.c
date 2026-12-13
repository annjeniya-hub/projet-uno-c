/* main_ig.c : interface graphique du Uno (joueur contre bot).
   Raylib (raylib.h) : rcore = fenetre/souris, rshapes = formes, rtext = texte.
   Les regles viennent du code de l'equipe : carte.h, paquet.h, joueur.h, partie.h, config.h. */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "raylib.h"
#include "config.h"
#include "partie.h"

#define LARGEUR    1000
#define HAUTEUR    700
#define CARTE_LARG 80     /* largeur d'une carte */
#define CARTE_HAUT 120    /* hauteur d'une carte */
#define PIOCHE_X   380
#define DESSUS_X   540
#define CENTRE_Y   250
#define MAIN_Y     540    /* ma main, en bas */
#define CHOIX_Y    410    /* carres de couleur apres un joker */

/* Ce que l'ecran attend */
typedef enum { TOUR_JOUEUR, CHOIX_COULEUR, TOUR_BOT, FIN } Etat;

/* Texte de chaque Valeur, dans le meme ordre que l'enum Valeur de carte.h */
const char *textes[15] = { "0", "1", "2", "3", "4", "5", "6", "7", "8", "9",
                           "+4", "+2", "PASSE", "SENS", "JOKER" };

char message[80] = "A toi de jouer !";

/* Couleur du jeu (carte.h) -> couleur Raylib */
Color couleur_raylib(Couleur c)
{
    switch (c) {
        case ROUGE: return RED;
        case JAUNE: return GOLD;
        case VERT:  return DARKGREEN;
        case BLEU:  return BLUE;
        default:    return BLACK;   /* NOIR : joker et +4 */
    }
}

/* Dessine une carte en (x, y). jouable = 1 : gros contour blanc */
void dessiner_carte(Carte c, int x, int y, int jouable)
{
    const char *t = textes[c.valeur];
    Rectangle bord = { x, y, CARTE_LARG, CARTE_HAUT };

    DrawRectangle(x, y, CARTE_LARG, CARTE_HAUT, couleur_raylib(c.couleur));
    DrawEllipse(x + CARTE_LARG / 2, y + CARTE_HAUT / 2,
                CARTE_LARG / 2 - 6, CARTE_HAUT / 2 - 20, RAYWHITE);
    DrawText(t, x + (CARTE_LARG - MeasureText(t, 18)) / 2,
             y + CARTE_HAUT / 2 - 9, 18, BLACK);

    if (jouable) {
        DrawRectangleLinesEx(bord, 5, WHITE);
    } else {
        DrawRectangleLinesEx(bord, 1, BLACK);
    }
}

/* Dos d'une carte (pioche et main du bot) */
void dessiner_dos(int x, int y)
{
    DrawRectangle(x, y, CARTE_LARG, CARTE_HAUT, BLACK);
    DrawEllipse(x + CARTE_LARG / 2, y + CARTE_HAUT / 2,
                CARTE_LARG / 2 - 6, CARTE_HAUT / 2 - 20, RED);
    DrawText("UNO", x + 18, y + CARTE_HAUT / 2 - 12, 24, GOLD);
    DrawRectangleLines(x, y, CARTE_LARG, CARTE_HAUT, WHITE);
}

/* 1 si on vient de cliquer dans le rectangle (x, y, l, h), sinon 0 */
int clic_dans(int x, int y, int l, int h)
{
    Rectangle zone = { x, y, l, h };

    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        return 0;
    }
    return CheckCollisionPointRec(GetMousePosition(), zone);
}

/* Position x de la carte numero i d'une main de nb cartes (main centree) */
int x_carte(int i, int nb)
{
    int ecart = CARTE_LARG + 10;

    if (nb * ecart > LARGEUR - 40) {
        ecart = (LARGEUR - 40 - CARTE_LARG) / nb;
    }
    return (LARGEUR - ((nb - 1) * ecart + CARTE_LARG)) / 2 + i * ecart;
}

/* Tour du joueur : lit les clics et renvoie le nouvel etat. */
Etat tour_joueur(Partie *partie, Joueur *moi)
{
    if (clic_dans(PIOCHE_X, CENTRE_Y, CARTE_LARG, CARTE_HAUT)) {
        if (partie->cartes_a_piocher > 0) {
            sprintf(message, "Tu pioches %d cartes.", subir_penalite(partie, moi));
        } else {
            faire_piocher(partie, moi, 1);
            sprintf(message, "Tu as pioche.");
        }
        return TOUR_BOT;
    }
    for (int i = moi->nb_cartes - 1; i >= 0; i--) {
        if (clic_dans(x_carte(i, moi->nb_cartes), MAIN_Y, CARTE_LARG, CARTE_HAUT)) {
            if (!peut_poser(partie, &moi->cartes[i])) {
                sprintf(message, "Cette carte ne peut pas etre posee.");
                return TOUR_JOUEUR;
            }
            int rejoue = poser_carte(partie, moi, i);
            if (moi->nb_cartes == 0) {
                return FIN;
            }
            if (partie->dessus.couleur == NOIR) {
                sprintf(message, "Choisis une couleur.");
                return CHOIX_COULEUR;
            }
            if (rejoue) {
                return TOUR_JOUEUR;
            }
            sprintf(message, "Au tour du bot...");
            return TOUR_BOT;
        }
    }
    return TOUR_JOUEUR;
}

/* Apres un joker : clic sur un des 4 carres (0 BLEU, 1 JAUNE, 2 ROUGE, 3 VERT) */
Etat choix_couleur(Partie *partie)
{
    for (int i = 0; i < 4; i++) {
        if (clic_dans(380 + i * 60, CHOIX_Y, 50, 50)) {
            partie->couleur_active = i;
            sprintf(message, "Au tour du bot...");
            return TOUR_BOT;
        }
    }
    return CHOIX_COULEUR;
}

/* Tour du bot */
Etat tour_bot(Partie *partie, Joueur *bot)
{
    int i = choisir_carte_bot(partie, bot);
    int rejoue;

    if (i == -1) {
        if (partie->cartes_a_piocher > 0) {
            subir_penalite(partie, bot);
        } else {
            faire_piocher(partie, bot, 1);
        }
        sprintf(message, "Le bot pioche. A toi !");
        return TOUR_JOUEUR;
    }
    rejoue = poser_carte(partie, bot, i);
    if (partie->dessus.couleur == NOIR) {
        partie->couleur_active = couleur_preferee(bot);
    }
    if (bot->nb_cartes == 0) {
        return FIN;
    }
    if (rejoue) {
        return TOUR_BOT;
    }
    sprintf(message, "Le bot a pose une carte. A toi !");
    return TOUR_JOUEUR;
}

/* Dessine tout l'ecran */
void dessiner_ecran(Partie *partie, Joueur *moi, Joueur *bot, Etat etat)
{
    BeginDrawing();
    ClearBackground(DARKGRAY);
    for (int i = 0; i < bot->nb_cartes; i++) {
        dessiner_dos(x_carte(i, bot->nb_cartes), 30);
    }
    dessiner_dos(PIOCHE_X, CENTRE_Y);
    dessiner_carte(partie->dessus, DESSUS_X, CENTRE_Y, 0);
    DrawRectangle(DESSUS_X + 100, CENTRE_Y + 40, 40, 40,
                  couleur_raylib(partie->couleur_active));
    DrawText(message, 20, 470, 22, WHITE);
    if (etat == CHOIX_COULEUR) {
        for (int i = 0; i < 4; i++) {
            DrawRectangle(380 + i * 60, CHOIX_Y, 50, 50, couleur_raylib(i));
        }
    }
    for (int i = 0; i < moi->nb_cartes; i++) {
        int jouable = (etat == TOUR_JOUEUR) && peut_poser(partie, &moi->cartes[i]);
        dessiner_carte(moi->cartes[i], x_carte(i, moi->nb_cartes), MAIN_Y, jouable);
    }
    if (etat == FIN && moi->nb_cartes == 0) {
        DrawText("Tu as gagne !", 330, 180, 50, GOLD);
    }
    if (etat == FIN && bot->nb_cartes == 0) {
        DrawText("Le bot a gagne !", 330, 180, 50, GOLD);
    }
    EndDrawing();
}

int main(void)
{
    ConfigJeu cfg;
    Partie partie;
    Joueur moi = { "Moi", {{0}}, 0, 0 };
    Joueur bot = { "Bot", {{0}}, 0, 1 };
    Etat etat = TOUR_JOUEUR;
    float attente = 0;

    config_charger("config/jeu.cfg", &cfg);
    srand(time(NULL));
    partie_demarrer(&partie, &moi, &bot, cfg.cartes_depart);

    InitWindow(LARGEUR, HAUTEUR, "Uno Integra");
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        if (etat == TOUR_JOUEUR) {
            etat = tour_joueur(&partie, &moi);
        } else if (etat == CHOIX_COULEUR) {
            etat = choix_couleur(&partie);
        } else if (etat == TOUR_BOT) {
            attente = attente + GetFrameTime();
            if (attente >= 1.0f) {
                attente = 0;
                etat = tour_bot(&partie, &bot);
            }
        }
        dessiner_ecran(&partie, &moi, &bot, etat);
    }
    CloseWindow();
    return 0;
}