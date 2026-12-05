/* niveau.h : chargement des niveaux et mots de passe */
#ifndef NIVEAU_H
#define NIVEAU_H
#include "jeu.h"

/* Charge un niveau (conserve vies et score).  IN : numero  OUT : jeu  Retour : 1 si OK */
int chargerNiveau(Jeu *jeu, int numero);
/* Mot de passe d'un niveau.                   IN : numero (1..NB_NIVEAUX) */
const char *motDePasse(int numero);
/* Niveau correspondant a un mot de passe.     IN : mot     Retour : numero ou 0 */
int niveauDuMotDePasse(const char *mot);

#endif
