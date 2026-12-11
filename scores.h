/* scores.h : tableau des meilleurs scores (donnees seulement, l'affichage est dans affichage.c) */
#ifndef SCORES_H
#define SCORES_H

#define MAX_SCORES 500

typedef struct { char nom[21]; int score, niveau; } Score;

/* Ajoute un score au fichier.   IN : nom, score, niveau atteint */
void enregistrerScore(const char *nom, int score, int niveau);

/* Lit le fichier, trie par score decroissant et copie les max meilleurs dans t.
 * OUT : t     IN : max     Retour : nombre total de scores enregistres */
int chargerScores(Score *t, int max);

#endif
