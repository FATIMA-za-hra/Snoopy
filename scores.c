/* scores.c : scores stockes dans un fichier texte (un score par ligne : score niveau nom) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "scores.h"
#include "config.h"

void enregistrerScore(const char *nom, int score, int niveau)
{
    FILE *f = fopen(FICHIER_SCORES, "a");
    if (!f) return;
    fprintf(f, "%d %d %.20s\n", score, niveau, *nom ? nom : "Anonyme");
    fclose(f);
}

static int comparer(const void *a, const void *b)
{
    return ((const Score *)b)->score - ((const Score *)a)->score;
}

int chargerScores(Score *t, int max)
{
    static Score tout[MAX_SCORES];
    int n = 0, i;
    FILE *f = fopen(FICHIER_SCORES, "r");
    if (f) {
        while (n < MAX_SCORES &&
               fscanf(f, "%d %d %20[^\n]", &tout[n].score, &tout[n].niveau, tout[n].nom) == 3) n++;
        fclose(f);
    }
    qsort(tout, (size_t)n, sizeof tout[0], comparer);
    for (i = 0; i < n && i < max; i++) t[i] = tout[i];
    return n;
}
