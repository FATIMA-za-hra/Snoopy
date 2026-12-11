/* config.h : toutes les valeurs modifiables du jeu */
#ifndef CONFIG_H
#define CONFIG_H

#define LIGNES        10
#define COLONNES      20
#define NB_NIVEAUX    8
#define NB_OISEAUX    4
#define VIES_INIT     3
#define MAX_BALLES    2

/* Temps : 1 tick = 100 ms */
#define TICK_MS            100
#define TICKS_PAR_SEC      10
#define TEMPS_NIVEAU       120                    /* secondes */
#define PERIODE_BALLE      4                      /* la balle avance tous les 4 ticks */
#define PERIODE_ENNEMI     12
#define PERIODE_DISPARITION 30
#define DUREE_INVINCIBLE   (8 * TICKS_PAR_SEC)
#define DUREE_GEL          (5 * TICKS_PAR_SEC)
#define POINTS_PAR_SEC     100

/* Identifiants utilises dans les fichiers de niveaux */
enum { VIDE = 0, CASSABLE, FLECHE, PIEGE, INVINCIBLE, DISPARAIT, POUSSABLE, SNOOPY, BALLE, OISEAU };

/* Caracteres affiches (codes Unicode des symboles de la page 850) */
#define SYM_VIDE        L' '
#define SYM_CASSABLE    0x2660   /* pique */
#define SYM_FL_HAUT     0x2191
#define SYM_FL_BAS      0x2193
#define SYM_FL_GAUCHE   0x2190
#define SYM_FL_DROITE   0x2192
#define SYM_PIEGE       0x2663   /* trefle */
#define SYM_INVINCIBLE  0x263C   /* soleil */
#define SYM_DISPARAIT   0x25D9
#define SYM_POUSSABLE   0x25AC
#define SYM_SNOOPY      0x263A
#define SYM_BALLE       0x2642
#define SYM_OISEAU      0x266B
#define SYM_SURPRISE    L'?'
#define SYM_ENNEMI      0x263B
#define SYM_FLECHE_MENU 0x25BA   /* fleche du menu */

/* Couleurs (palette console Windows, 0 a 15) */
#define C_NORMAL   7
#define C_BLEU     9
#define C_VERT    10
#define C_CYAN    11
#define C_ROUGE   12
#define C_MAGENTA 13
#define C_JAUNE   14
#define C_BLANC   15

#define FICHIER_SCORES "scores.txt"
#define DOSSIER_NIVEAUX "niveaux"

/* Mots de passe des niveaux 1 a 8 */
#define MOTS_DE_PASSE { "NICHE", "OSCAR", "PLUME", "FUSEE", "PIEGE", "OMBRE", "CADEAU", "FINAL" }


/* Interface (ecran virtuel, bannieres, menu) */
#define VERSION_JEU     "1.0.0"
#define SYM_COEUR       0x2665
#define SYM_PLEIN       0x2588   /* barre de temps : partie pleine */
#define SYM_LEGER       0x2591   /* barre de temps : partie vide   */
#define BOX_H   0x2500
#define BOX_V   0x2502
#define BOX_HG  0x250C
#define BOX_HD  0x2510
#define BOX_BG  0x2514
#define BOX_BD  0x2518
#define BOX_TG  0x251C
#define BOX_TD  0x2524
#define C_GRIS  8
#define FOND(c) ((c) << 4)                  /* couleur de fond */
#define C_SELECTION (C_BLANC | FOND(1))     /* barre du menu : blanc sur bleu */

#endif
