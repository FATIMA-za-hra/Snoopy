/* niveau.c : lecture des fichiers texte des niveaux
 * Format : 10 lignes de 20 chiffres, puis des lignes optionnelles :
 *   FLECHE l c d      (d : 0 haut, 1 bas, 2 gauche, 3 droite)
 *   SURPRISE l c t    (t : 1 vie, 2 invincibilite, 3 gel)
 *   BALLE l c dl dc   (direction diagonale d'une balle placee par un 8)
 *   ENNEMI l c
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "niveau.h"

static const char *MDP[NB_NIVEAUX] = MOTS_DE_PASSE;

const char *motDePasse(int numero) { return MDP[numero - 1]; }

int niveauDuMotDePasse(const char *mot)
{
    int i;
    for (i = 0; i < NB_NIVEAUX; i++) {
        const char *a = mot, *b = MDP[i];
        while (*a && toupper((unsigned char)*a) == *b) { a++; b++; }
        if (!*a && !*b) return i + 1;
    }
    return 0;
}

static int valide(int l, int c) { return l >= 0 && l < LIGNES && c >= 0 && c < COLONNES; }

int chargerNiveau(Jeu *jeu, int numero)
{
    char chemin[128], ligne[128];
    int l, c, a, b, nbSnoopy = 0, nbOiseaux = 0, i;
    Jeu n;
    FILE *f;

    sprintf(chemin, "%s/niveau%d.txt", DOSSIER_NIVEAUX, numero);
    f = fopen(chemin, "r");
    if (!f) return 0;

    memset(&n, 0, sizeof n);
    for (l = 0; l < LIGNES; l++) {
        if (!fgets(ligne, sizeof ligne, f)) { fclose(f); return 0; }
        for (c = 0; c < COLONNES; c++) {
            if (!isdigit((unsigned char)ligne[c])) { fclose(f); return 0; }
            a = ligne[c] - '0';
            if (a == SNOOPY) { n.snoopy.l = l; n.snoopy.c = c; nbSnoopy++; a = VIDE; }
            else if (a == BALLE) {
                if (n.nbBalles < MAX_BALLES) {
                    Balle *x = &n.balles[n.nbBalles++];
                    x->pos.l = l; x->pos.c = c; x->dl = 1; x->dc = 1;
                }
                a = VIDE;
            }
            else if (a == OISEAU) nbOiseaux++;
            n.grille[l][c] = a;
        }
    }
    while (fgets(ligne, sizeof ligne, f)) {
        int d, e;
        if (sscanf(ligne, "FLECHE %d %d %d", &l, &c, &a) == 3 && valide(l, c)) n.sens[l][c] = a;
        else if (sscanf(ligne, "SURPRISE %d %d %d", &l, &c, &a) == 3 && valide(l, c)) n.surprise[l][c] = a;
        else if (sscanf(ligne, "BALLE %d %d %d %d", &l, &c, &d, &e) == 4) {
            for (i = 0; i < n.nbBalles; i++)
                if (n.balles[i].pos.l == l && n.balles[i].pos.c == c) {
                    n.balles[i].dl = d < 0 ? -1 : 1;
                    n.balles[i].dc = e < 0 ? -1 : 1;
                }
        }
        else if (sscanf(ligne, "ENNEMI %d %d", &a, &b) == 2 && valide(a, b)) {
            n.aEnnemi = 1; n.ennemi.l = a; n.ennemi.c = b;
        }
    }
    fclose(f);
    if (nbSnoopy != 1 || nbOiseaux != NB_OISEAUX) return 0;

    n.regard = BAS;
    n.niveau = numero;
    n.vies = jeu->vies;
    n.score = jeu->score;
    n.ticksRestants = TEMPS_NIVEAU * TICKS_PAR_SEC;
    *jeu = n;
    return 1;
}
