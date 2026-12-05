/* affichage.h : dessin du plateau et des ecrans */
#ifndef AFFICHAGE_H
#define AFFICHAGE_H
#include "jeu.h"

/* IN : jeu, enPause */
void afficherPlateau(const Jeu *jeu, int enPause);
void afficherRegles(void);
void afficherTitre(void);

#endif
