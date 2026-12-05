/* affichage.c : rendu en mode console */
#include <stdio.h>
#include "affichage.h"
#include "console.h"
#include "niveau.h"

static void dessiner(wchar_t s, int c) { couleur(c); afficherSymbole(s); }

static void dessinerCase(const Jeu *j, int l, int c)
{
    static const wchar_t fleches[4] = { SYM_FL_HAUT, SYM_FL_BAS, SYM_FL_GAUCHE, SYM_FL_DROITE };
    int i;
    if (j->snoopy.l == l && j->snoopy.c == c) { dessiner(SYM_SNOOPY, j->invincible ? C_CYAN : C_BLANC); return; }
    for (i = 0; i < j->nbBalles; i++)
        if (j->balles[i].pos.l == l && j->balles[i].pos.c == c) { dessiner(SYM_BALLE, C_ROUGE); return; }
    if (j->aEnnemi && j->ennemi.l == l && j->ennemi.c == c) { dessiner(SYM_ENNEMI, C_MAGENTA); return; }

    switch (j->grille[l][c]) {
    case CASSABLE:
        if (j->surprise[l][c]) dessiner(SYM_SURPRISE, C_MAGENTA);
        else dessiner(SYM_CASSABLE, C_VERT);
        break;
    case FLECHE:     dessiner(fleches[j->sens[l][c] & 3], C_CYAN); break;
    case PIEGE:      dessiner(SYM_PIEGE, C_ROUGE); break;
    case INVINCIBLE: dessiner(SYM_INVINCIBLE, C_BLEU); break;
    case DISPARAIT:  dessiner(j->disparusCaches ? L'.' : SYM_DISPARAIT, C_NORMAL); break;
    case POUSSABLE:  dessiner(SYM_POUSSABLE, j->pousse[l][c] ? C_NORMAL : C_JAUNE); break;
    case OISEAU:     dessiner(SYM_OISEAU, C_JAUNE); break;
    default:         dessiner(SYM_VIDE, C_NORMAL); break;
    }
}

static void bordure(void)
{
    int c;
    couleur(C_BLEU);
    printf("+");
    for (c = 0; c < COLONNES; c++) printf("--");
    printf("-+\n");
}

void afficherPlateau(const Jeu *j, int enPause)
{
    static const char *vise[4] = { "haut", "bas", "gauche", "droite" };
    int l, c, i, sec = secondesRestantes(j);
    curseurDebut();
    couleur(C_BLANC);
    printf("Niveau %d/%d  [%s]   Vies : %d   Score : %d      \n",
           j->niveau, NB_NIVEAUX, motDePasse(j->niveau), j->vies, j->score);
    printf("Temps : %3d s  Oiseaux : %d/%d   ", sec, j->oiseaux, NB_OISEAUX);
    couleur(sec > 30 ? C_VERT : C_ROUGE);
    for (i = 0; i < 20; i++) putchar(i < (sec + 5) / 6 ? '#' : '.');
    printf("\n");
    bordure();
    for (l = 0; l < LIGNES; l++) {
        couleur(C_BLEU); printf("| ");
        for (c = 0; c < COLONNES; c++) { dessinerCase(j, l, c); putchar(' '); }
        couleur(C_BLEU); printf("|\n");
    }
    bordure();
    couleur(C_NORMAL);
    printf("Fleches : bouger   ESPACE : casser (vise : %-6s)\n", vise[j->regard]);
    printf("P : pause   S : sauvegarder   ECHAP : menu\n");
    couleur(C_JAUNE);
    if (enPause)               printf("*** PAUSE ***                    \n");
    else if (j->gel > 0)       printf("Temps fige : %2d s                \n", j->gel / TICKS_PAR_SEC + 1);
    else if (j->invincible > 0) printf("Invincible : %2d s                \n", j->invincible / TICKS_PAR_SEC + 1);
    else                       printf("                                 \n");
    couleur(C_NORMAL);
}

void afficherTitre(void)
{
    couleur(C_JAUNE);
    printf("=====================================\n");
    printf("       LA REVANCHE DE SNOOPY\n");
    printf("=====================================\n");
    couleur(C_NORMAL);
}

static void legende(wchar_t s, int c, const char *texte)
{
    printf("  "); dessiner(s, c); couleur(C_NORMAL); printf("  %s\n", texte);
}

void afficherRegles(void)
{
    afficherTitre();
    printf("Recuperez les 4 oiseaux en moins de %d s. Vous avez %d vies.\n", TEMPS_NIVEAU, VIES_INIT);
    printf("Score par niveau : temps restant x %d.\n\n", POINTS_PAR_SEC);
    legende(SYM_SNOOPY, C_BLANC, "Snoopy (4 directions)");
    legende(SYM_OISEAU, C_JAUNE, "Oiseau a recuperer");
    legende(SYM_BALLE, C_ROUGE, "Balle : diagonale, mortelle");
    legende(SYM_CASSABLE, C_VERT, "Bloc cassable : le viser puis ESPACE");
    legende(SYM_INVINCIBLE, C_BLEU, "Bloc invincible : ne bouge pas, ne casse pas");
    legende(SYM_POUSSABLE, C_JAUNE, "Bloc poussable d'une case, une seule fois");
    legende(SYM_FL_DROITE, C_CYAN, "Fleche : poussee dans son sens, glisse jusqu'a un obstacle");
    legende(SYM_PIEGE, C_ROUGE, "Bloc piege : mortel");
    legende(SYM_DISPARAIT, C_NORMAL, "Bloc qui disparait (.) et reapparait toutes les 3 s");
    legende(SYM_SURPRISE, C_MAGENTA, "Bloc surprise a casser : vie, invincibilite ou gel");
    legende(SYM_ENNEMI, C_MAGENTA, "Mechant Snoopy : il vous poursuit");
}
