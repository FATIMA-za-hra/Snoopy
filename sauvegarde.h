/* sauvegarde.h : sauvegarde binaire d'une partie */
#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H
#include "jeu.h"

/* IN : nom, jeu      Retour : 1 si OK */
int sauvegarderPartie(const char *nom, const Jeu *jeu);
/* IN : nom  OUT : jeu  Retour : 1 si OK */
int chargerPartie(const char *nom, Jeu *jeu);

#endif
