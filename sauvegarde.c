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
    int i, l, c, ok;
    FILE *f = fopen(nom, "rb");
    if (!f) return 0;
    ok = fread(sig, sizeof sig, 1, f) == 1 && memcmp(sig, SIGNATURE, sizeof sig) == 0
         && fread(&lu, sizeof lu, 1, f) == 1;
    fclose(f);
    /* controle des valeurs pour refuser un fichier abime */
    if (!ok || lu.niveau < 1 || lu.niveau > NB_NIVEAUX || !dedans(lu.snoopy)
        || lu.vies < 0 || lu.vies > 100 || lu.score < 0
        || lu.oiseaux < 0 || lu.oiseaux > NB_OISEAUX
        || lu.ticksRestants < 0 || lu.ticksRestants > TEMPS_NIVEAU * TICKS_PAR_SEC
        || lu.invincible < 0 || lu.gel < 0
        || lu.horloge < 0 || lu.regard < HAUT || lu.regard > DROITE
        || lu.nbBalles < 0 || lu.nbBalles > MAX_BALLES || (lu.aEnnemi && !dedans(lu.ennemi)))
        return 0;
    for (i = 0; i < lu.nbBalles; i++)
        if (!dedans(lu.balles[i].pos)) return 0;
    for (l = 0; l < LIGNES; l++) {
        for (c = 0; c < COLONNES; c++) {
            if (lu.grille[l][c] < VIDE || lu.grille[l][c] > OISEAU
                || lu.sens[l][c] < 0 || lu.sens[l][c] > DROITE
                || lu.pousse[l][c] < 0 || lu.pousse[l][c] > 1
                || lu.surprise[l][c] < RIEN || lu.surprise[l][c] > SURPRISE_GEL)
                return 0;
        }
    }
    *jeu = lu;
    return 1;
}
