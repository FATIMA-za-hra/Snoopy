/* jeu.h : structures et regles du jeu (aucun affichage ici) */
#ifndef JEU_H
#define JEU_H
#include "config.h"

typedef struct { int l, c; } Position;
typedef struct { Position pos; int dl, dc; } Balle;
typedef enum { HAUT, BAS, GAUCHE, DROITE } Direction;
typedef enum { RIEN, SURPRISE_VIE, SURPRISE_INVINCIBLE, SURPRISE_GEL } Surprise;

typedef struct {
    int  grille[LIGNES][COLONNES];    /* decor : identifiants de config.h          */
    int  sens[LIGNES][COLONNES];      /* direction des blocs fleches               */
    int  pousse[LIGNES][COLONNES];    /* 1 si le bloc a deja ete pousse            */
    int  surprise[LIGNES][COLONNES];  /* contenu cache d'un bloc cassable          */
    Position snoopy;
    Direction regard;                 /* direction visee pour casser               */
    Balle balles[MAX_BALLES];
    int  nbBalles;
    Position ennemi;
    int  aEnnemi;
    int  niveau, vies, score, oiseaux;
    int  ticksRestants, horloge;
    int  invincible, gel;             /* ticks restants des bonus                  */
    int  disparusCaches;              /* 1 : les blocs a disparition sont absents  */
    int  mort;                        /* 1 : Snoopy vient d'etre touche            */
} Jeu;

/* Deplace Snoopy d'une case.            IN/OUT : jeu   IN : d */
void deplacerSnoopy(Jeu *jeu, Direction d);
/* Casse le bloc situe devant Snoopy.    IN/OUT : jeu */
void casserBloc(Jeu *jeu);
/* Avance le temps d'un tick.            IN/OUT : jeu */
void avancerTemps(Jeu *jeu);
/* Retourne 1 si les oiseaux sont tous pris.  IN : jeu */
int  niveauResolu(const Jeu *jeu);
/* Temps restant en secondes (arrondi sup.).  IN : jeu */
int  secondesRestantes(const Jeu *jeu);
/* Decalage (ligne, colonne) d'une direction. IN : d   OUT : dl, dc */
void decalage(Direction d, int *dl, int *dc);

#endif
