/* affichage.h : dessin des ecrans (tout passe par l'ecran virtuel, centre dans le terminal) */
#ifndef AFFICHAGE_H
#define AFFICHAGE_H
#include "jeu.h"
#include "scores.h"

#define SAISIE_L 9      /* case du cadre ou se place le curseur pendant une saisie */
#define SAISIE_C 8

/* Plateau de jeu.  IN : jeu, enPause, message (ou NULL), coulMessage */
void afficherPlateau(const Jeu *jeu, int enPause, const char *message, int coulMessage);

/* Dessine une banniere ASCII centree. Retourne la colonne de son bord gauche.
 * IN : l (ligne), lignes/n (texte), pal/npal (couleurs par ligne), decal, visibles (nb de lignes) */
int  dessinerBanniere(int l, const char *const *lignes, int n, const int *pal, int npal,
                      int decal, int visibles);
int  largeurBanniere(const char *const *lignes, int n);

/* Menu principal.  IN : entrees, n, sel (entree surlignee) */
void afficherMenu(const char *const *entrees, int n, int sel);
void afficherRegles(void);
/* IN : t (n scores tries), n */
void afficherEcranScores(const Score *t, int n);
/* Panneau d'information encadre.  IN : titre, coulTitre, n lignes (et leurs couleurs, ou NULL) */
void afficherMessage(const char *titre, int coulTitre, int n, const char *const *lignes, const int *couls);
/* Ecran de saisie : le curseur doit ensuite etre place en (SAISIE_L, SAISIE_C).
 * IN : titre, info (ou NULL), invite */
void afficherSaisie(const char *titre, const char *info, const char *invite);

#endif
