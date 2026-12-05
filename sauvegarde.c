/* sauvegarde.c : la structure Jeu complete est ecrite dans un fichier binaire */
#include <stdio.h>
#include <string.h>
#include "sauvegarde.h"

#define SIGNATURE "SNOOPY1"

int sauvegarderPartie(const char *nom, const Jeu *jeu)
{
    FILE *f = fopen(nom, "wb");
    int ok;
    if (!f) return 0;
    ok = fwrite(SIGNATURE, sizeof SIGNATURE, 1, f) == 1 && fwrite(jeu, sizeof *jeu, 1, f) == 1;
    if (fclose(f) != 0) ok = 0;
    return ok;
}

static int dedans(Position p) { return p.l >= 0 && p.l < LIGNES && p.c >= 0 && p.c < COLONNES; }

int chargerPartie(const char *nom, Jeu *jeu)
{
    char sig[sizeof SIGNATURE];
    Jeu lu;
    int i, ok;
    FILE *f = fopen(nom, "rb");
    if (!f) return 0;
    ok = fread(sig, sizeof sig, 1, f) == 1 && memcmp(sig, SIGNATURE, sizeof sig) == 0
         && fread(&lu, sizeof lu, 1, f) == 1;
    fclose(f);
    /* controle des valeurs pour refuser un fichier abime */
    if (!ok || lu.niveau < 1 || lu.niveau > NB_NIVEAUX || !dedans(lu.snoopy)
        || lu.nbBalles < 0 || lu.nbBalles > MAX_BALLES || (lu.aEnnemi && !dedans(lu.ennemi)))
        return 0;
    for (i = 0; i < lu.nbBalles; i++)
        if (!dedans(lu.balles[i].pos)) return 0;
    *jeu = lu;
    return 1;
}
