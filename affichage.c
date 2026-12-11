/* affichage.c : rendu en mode console, dans l'ecran virtuel centre */
#include <stdio.h>
#include <string.h>
#include "affichage.h"
#include "ecran.h"
#include "console.h"
#include "niveau.h"
#include "banniere.h"

#define LARGEUR_PLATEAU 43      /* 2 bordures + 1 espace + 20 cases de 2 caracteres */

/* ------------------------------------------------------------------ */
/* Bannieres                                                           */
/* ------------------------------------------------------------------ */

int largeurBanniere(const char *const *lignes, int n)
{
    int i, largeur = 0;
    for (i = 0; i < n; i++) if ((int)strlen(lignes[i]) > largeur) largeur = (int)strlen(lignes[i]);
    return largeur;
}

int dessinerBanniere(int l, const char *const *lignes, int n, const int *pal, int npal,
                     int decal, int visibles)
{
    int i, j, c0 = (ecranLargeur() - largeurBanniere(lignes, n)) / 2;
    if (c0 < 0) c0 = 0;
    for (i = 0; i < n && i < visibles; i++)
        for (j = 0; lignes[i][j]; j++)
            if (lignes[i][j] != ' ')
                ecranCar(l + i, c0 + j, (wchar_t)(unsigned char)lignes[i][j], pal[(i + decal) % npal]);
    return c0;
}

/* ------------------------------------------------------------------ */
/* Plateau                                                             */
/* ------------------------------------------------------------------ */

/* Symbole et couleur d'une case du plateau (balles, ennemi et Snoopy au-dessus du decor) */
static void aspectCase(const Jeu *j, int l, int c, wchar_t *ch, int *coul)
{
    static const wchar_t fleches[4] = { SYM_FL_HAUT, SYM_FL_BAS, SYM_FL_GAUCHE, SYM_FL_DROITE };
    int i;
    *ch = SYM_VIDE; *coul = C_NORMAL;
    if (j->snoopy.l == l && j->snoopy.c == c) { *ch = SYM_SNOOPY; *coul = j->invincible ? C_CYAN : C_BLANC; return; }
    for (i = 0; i < j->nbBalles; i++)
        if (j->balles[i].pos.l == l && j->balles[i].pos.c == c) { *ch = SYM_BALLE; *coul = C_ROUGE; return; }
    if (j->aEnnemi && j->ennemi.l == l && j->ennemi.c == c) { *ch = SYM_ENNEMI; *coul = C_MAGENTA; return; }

    switch (j->grille[l][c]) {
    case CASSABLE:
        if (j->surprise[l][c]) { *ch = SYM_SURPRISE; *coul = C_MAGENTA; }
        else                   { *ch = SYM_CASSABLE; *coul = C_VERT; }
        break;
    case FLECHE:     *ch = fleches[j->sens[l][c] & 3]; *coul = C_CYAN; break;
    case PIEGE:      *ch = SYM_PIEGE; *coul = C_ROUGE; break;
    case INVINCIBLE: *ch = SYM_INVINCIBLE; *coul = C_BLEU; break;
    case DISPARAIT:  *ch = j->disparusCaches ? L'.' : SYM_DISPARAIT; *coul = C_GRIS; break;
    case POUSSABLE:  *ch = SYM_POUSSABLE; *coul = j->pousse[l][c] ? C_GRIS : C_JAUNE; break;
    case OISEAU:     *ch = SYM_OISEAU; *coul = C_JAUNE; break;
    default: break;
    }
}

void afficherPlateau(const Jeu *j, int enPause, const char *message, int coulMessage)
{
    static const wchar_t visee[4] = { SYM_FL_HAUT, SYM_FL_BAS, SYM_FL_GAUCHE, SYM_FL_DROITE };
    const int c0 = 3, droite = 3 + LARGEUR_PLATEAU;      /* colonne juste apres le plateau */
    int l, c, i, n, sec = secondesRestantes(j), plein, coulBarre, largCoeurs;
    char txt[64];
    wchar_t ch;
    int coul;

    ecranNouveau(18, 49);

    /* ligne 0 : niveau, mot de passe, score */
    n = ecranTexte(0, c0, C_BLANC, "NIVEAU %d/%d", j->niveau, NB_NIVEAUX);
    ecranTexte(0, c0 + n + 1, C_GRIS, "· %s", motDePasse(j->niveau));
    snprintf(txt, sizeof txt, "SCORE %06d", j->score);
    ecranTexte(0, droite - (int)strlen(txt), C_JAUNE, "%s", txt);

    /* ligne 1 : barre de temps et vies */
    ecranTexte(1, c0, C_GRIS, "TEMPS");
    plein = (sec * 20 + TEMPS_NIVEAU - 1) / TEMPS_NIVEAU;
    if (plein > 20) plein = 20;
    coulBarre = sec > 30 ? C_VERT : (sec > 15 ? C_JAUNE : C_ROUGE);
    for (i = 0; i < 20; i++)
        ecranCar(1, c0 + 6 + i, i < plein ? SYM_PLEIN : SYM_LEGER, i < plein ? coulBarre : C_GRIS);
    ecranTexte(1, c0 + 27, C_BLANC, "%3d s", sec);
    if (j->vies <= 5) {
        largCoeurs = j->vies > 0 ? 2 * j->vies - 1 : 0;
        for (i = 0; i < j->vies; i++) ecranCar(1, droite - largCoeurs + 2 * i, SYM_COEUR, C_ROUGE);
    } else {
        snprintf(txt, sizeof txt, "♥ x%d", j->vies);
        ecranTexte(1, droite - 4 - (j->vies >= 10), C_ROUGE, "%s", txt);
    }

    /* ligne 2 : oiseaux et direction visee */
    ecranTexte(2, c0, C_GRIS, "OISEAUX");
    for (i = 0; i < NB_OISEAUX; i++)
        ecranCar(2, c0 + 8 + 2 * i, SYM_OISEAU, i < j->oiseaux ? C_JAUNE : C_GRIS);
    ecranTexte(2, droite - 7, C_GRIS, "VISÉE");
    ecranCar(2, droite - 1, visee[j->regard & 3], C_CYAN);

    /* plateau */
    ecranCadre(3, c0, LIGNES + 2, LARGEUR_PLATEAU, C_BLEU);
    for (l = 0; l < LIGNES; l++)
        for (c = 0; c < COLONNES; c++) {
            aspectCase(j, l, c, &ch, &coul);
            ecranCar(4 + l, c0 + 2 + 2 * c, ch, coul);
        }

    /* message d'etat */
    if (message && *message)  ecranCentre(15, coulMessage, "%s", message);
    else if (enPause)         ecranCentre(15, C_JAUNE, "— PAUSE —");
    else if (j->gel > 0)      ecranCentre(15, C_CYAN, "Temps figé : %d s", j->gel / TICKS_PAR_SEC + 1);
    else if (j->invincible > 0) ecranCentre(15, C_JAUNE, "Invincible : %d s", j->invincible / TICKS_PAR_SEC + 1);

    ecranCentre(16, C_GRIS, "←↑↓→ déplacer · ESPACE casser");
    ecranCentre(17, C_GRIS, "P pause · S sauvegarder · ECHAP menu");
    ecranAfficher();
}

/* ------------------------------------------------------------------ */
/* Menu, regles, scores                                                */
/* ------------------------------------------------------------------ */

void afficherMenu(const char *const *entrees, int n, int sel)
{
    static const int pal[5] = { C_CYAN, C_CYAN, C_BLEU, C_BLEU, C_MAGENTA };
    const int larg = 30;
    int i, c0, lb, bc, nv;

    ecranNouveau(19, 58);
    c0 = dessinerBanniere(1, BAN_SNOOPY, BAN_SNOOPY_N, pal, 5, 0, BAN_SNOOPY_N);
    lb = largeurBanniere(BAN_SNOOPY, BAN_SNOOPY_N);
    ecranTexte(7, c0, C_JAUNE, ":: La revanche de Snoopy ::");
    nv = (int)strlen(VERSION_JEU) + 3;
    ecranTexte(7, c0 + lb - nv, C_GRIS, "(v%s)", VERSION_JEU);

    bc = (58 - larg) / 2;
    for (i = 0; i < n; i++) {
        if (i == sel) {
            ecranRepeter(9 + i, bc, L' ', larg, C_SELECTION);
            ecranCar(9 + i, bc + 2, SYM_FLECHE_MENU, C_SELECTION);
            ecranTexte(9 + i, bc + 4, C_SELECTION, "%d  %s", i + 1, entrees[i]);
        } else {
            ecranTexte(9 + i, bc + 4, C_CYAN, "%d", i + 1);
            ecranTexte(9 + i, bc + 7, C_NORMAL, "%s", entrees[i]);
        }
    }
    ecranCentre(16, C_GRIS, "↑ ↓ naviguer · ENTRÉE valider · 1-%d raccourcis", n);
    ecranCentre(18, C_GRIS, "ENSET Mohammedia · Projet langage C");
    ecranAfficher();
}

static void legende(int l, wchar_t s, int coul, const char *texte)
{
    ecranCar(l, 4, s, coul);
    ecranTexte(l, 8, C_NORMAL, "%s", texte);
}

void afficherRegles(void)
{
    int l = 6;
    ecranNouveau(23, 58);
    ecranCentre(0, C_JAUNE, "RÈGLES DU JEU");
    ecranRepeter(1, 2, BOX_H, 54, C_BLEU);
    ecranCentre(3, C_BLANC, "Récupérez les %d oiseaux en moins de %d s · %d vies", NB_OISEAUX, TEMPS_NIVEAU, VIES_INIT);
    ecranCentre(4, C_GRIS, "Score d'un niveau : temps restant × %d", POINTS_PAR_SEC);

    legende(l++, SYM_SNOOPY,     C_BLANC,   "Snoopy : se déplace avec les flèches");
    legende(l++, SYM_OISEAU,     C_JAUNE,   "Oiseau à récupérer");
    legende(l++, SYM_BALLE,      C_ROUGE,   "Balle : diagonale, mortelle");
    legende(l++, SYM_CASSABLE,   C_VERT,    "Bloc cassable : viser puis ESPACE");
    legende(l++, SYM_INVINCIBLE, C_BLEU,    "Bloc invincible : fixe et incassable");
    legende(l++, SYM_POUSSABLE,  C_JAUNE,   "Bloc poussable : une fois, d'une case");
    legende(l++, SYM_FL_DROITE,  C_CYAN,    "Bloc flèche : glisse dans son sens");
    legende(l++, SYM_PIEGE,      C_ROUGE,   "Bloc piégé : mortel");
    legende(l++, SYM_DISPARAIT,  C_GRIS,    "Bloc fantôme : disparaît toutes les 3 s");
    legende(l++, SYM_SURPRISE,   C_MAGENTA, "Bloc surprise : vie, invincibilité ou gel");
    legende(l++, SYM_ENNEMI,     C_MAGENTA, "Méchant Snoopy : il vous poursuit");

    ecranRepeter(18, 2, BOX_H, 54, C_BLEU);
    ecranCentre(19, C_GRIS, "←↑↓→ déplacer · ESPACE casser · P pause");
    ecranCentre(20, C_GRIS, "S sauvegarder · ECHAP menu");
    ecranCentre(22, C_JAUNE, "Appuyez sur une touche...");
    ecranAfficher();
}

void afficherEcranScores(const Score *t, int n)
{
    static const int coulRang[3] = { C_JAUNE, C_BLANC, C_CYAN };
    int i;
    ecranNouveau(17, 54);
    ecranCentre(0, C_JAUNE, "MEILLEURS SCORES");
    ecranRepeter(1, 2, BOX_H, 50, C_BLEU);
    ecranTexte(2, 7, C_GRIS, "%-4s %-20s %7s   %s", "RANG", "JOUEUR", "SCORE", "NIV");
    if (n > 10) n = 10;
    if (n == 0) ecranCentre(7, C_GRIS, "Aucun score enregistré.");
    for (i = 0; i < n; i++)
        ecranTexte(4 + i, 7, i < 3 ? coulRang[i] : C_NORMAL, "%2d.  %-20s %7d   %d",
                   i + 1, t[i].nom, t[i].score, t[i].niveau);
    ecranRepeter(15, 2, BOX_H, 50, C_BLEU);
    ecranCentre(16, C_JAUNE, "Appuyez sur une touche...");
    ecranAfficher();
}

/* ------------------------------------------------------------------ */
/* Panneaux et saisie                                                  */
/* ------------------------------------------------------------------ */

void afficherMessage(const char *titre, int coulTitre, int n, const char *const *lignes, const int *couls)
{
    const int larg = 52, h = n + 8;
    int i;
    ecranNouveau(h, larg);
    ecranCadre(0, 0, h, larg, C_BLEU);
    ecranCentre(2, coulTitre, "%s", titre);
    ecranSeparateur(3, 0, larg, C_BLEU);
    for (i = 0; i < n; i++) ecranCentre(5 + i, couls ? couls[i] : C_NORMAL, "%s", lignes[i]);
    ecranCentre(n + 6, C_GRIS, "Appuyez sur une touche...");
    ecranAfficher();
}

void afficherSaisie(const char *titre, const char *info, const char *invite)
{
    const int larg = 56, h = 12;
    ecranNouveau(h, larg);
    ecranCadre(0, 0, h, larg, C_BLEU);
    ecranCentre(2, C_JAUNE, "%s", titre);
    ecranSeparateur(3, 0, larg, C_BLEU);
    if (info) ecranCentre(5, C_VERT, "%s", info);
    ecranCentre(7, C_BLANC, "%s", invite);
    ecranCar(SAISIE_L, SAISIE_C - 2, SYM_FLECHE_MENU, C_JAUNE);
    ecranRepeter(SAISIE_L, SAISIE_C, L'_', 30, C_GRIS);
    ecranCentre(10, C_GRIS, "ENTRÉE pour valider");
    ecranAfficher();
}
