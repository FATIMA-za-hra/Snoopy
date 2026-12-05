/* scores.h : tableau des meilleurs scores */
#ifndef SCORES_H
#define SCORES_H

/* Ajoute un score au fichier.   IN : nom, score, niveau atteint */
void enregistrerScore(const char *nom, int score, int niveau);
/* Affiche les 10 meilleurs scores. */
void afficherScores(void);

#endif
