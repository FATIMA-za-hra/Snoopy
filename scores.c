/* scores.c : scores stockes dans un fichier texte */
#include <stdio.h>
#include <stdlib.h>
#include "scores.h"
#include "config.h"

#define MAX_SCORES 500

typedef struct { char nom[21]; int score, niveau; } Score;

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

void afficherScores(void)
{
    static Score t[MAX_SCORES];
    int n = 0, i;
    FILE *f = fopen(FICHIER_SCORES, "r");
    if (f) {
        while (n < MAX_SCORES && fscanf(f, "%d %d %20[^\n]", &t[n].score, &t[n].niveau, t[n].nom) == 3) n++;
        fclose(f);
    }
    printf("=== MEILLEURS SCORES ===\n\n");
    if (n == 0) printf("Aucun score enregistre.\n");
    qsort(t, n, sizeof t[0], comparer);
    for (i = 0; i < n && i < 10; i++)
        printf("%2d. %-20s %7d pts  (niveau %d)\n", i + 1, t[i].nom, t[i].score, t[i].niveau);
}
