/* intro.c : animation de lancement
 * Le titre apparait lettre par lettre, puis Snoopy court apres l'oiseau
 * pendant que la balle le poursuit. Tous les symboles viennent de config.h.
 */
#include <stdio.h>
#include <string.h>
#include "intro.h"
#include "console.h"
#include "config.h"

#define TITRE        "LA REVANCHE DE SNOOPY"
#define LARGEUR      41                 /* largeur de la scene en cases */
#define POS_OISEAU   (LARGEUR - 3)
#define DELAI_LETTRE 70                 /* ms entre deux lettres du titre */
#define DELAI_COURSE 90                 /* ms entre deux pas de Snoopy */

/* Palette du titre (couleurs de config.h) */
static const int PALETTE[] = { C_JAUNE, C_CYAN, C_VERT, C_MAGENTA, C_ROUGE, C_BLANC };
#define NB_COULEURS ((int)(sizeof PALETTE / sizeof PALETTE[0]))

/* Attend ms millisecondes. Retourne 1 si une touche a ete pressee. */
static int attente(int ms)
{
    while (ms > 0) {
        if (lireTouche() != T_AUCUNE) return 1;
        pauseMs(20);
        ms -= 20;
    }
    return 0;
}

/* Dessine un cadre complet.
 * IN : lettres      nombre de lettres du titre visibles
 *      snoopy,balle positions sur la ligne de course (-1 : absent)
 *      oiseau       1 si l'oiseau est encore la
 *      invite       1 pour afficher "Appuyez sur une touche"
 *      decor        decalage de couleur (fait scintiller le titre)            */
static void dessinerCadre(int lettres, int snoopy, int balle, int oiseau, int invite, int decor)
{
    int i, x;
    curseurDebut();
    printf("\n");
    couleur(C_BLEU);
    printf("  +");
    for (i = 0; i < LARGEUR; i++) putchar('=');
    printf("+\n\n");

    /* titre centre, lettre par lettre */
    printf("  ");
    for (i = 0; i < (LARGEUR - (int)strlen(TITRE)) / 2 + 1; i++) putchar(' ');
    for (i = 0; i < (int)strlen(TITRE); i++) {
        if (i < lettres) { couleur(PALETTE[(i + decor) % NB_COULEURS]); putchar(TITRE[i]); }
        else putchar(' ');
    }
    printf("\n\n");

    /* ligne de course */
    printf("   ");
    for (x = 0; x < LARGEUR - 2; x++) {
        if (x == snoopy)                    { couleur(C_BLANC); afficherSymbole(SYM_SNOOPY); }
        else if (x == balle)                { couleur(C_ROUGE); afficherSymbole(SYM_BALLE); }
        else if (x == POS_OISEAU && oiseau) { couleur(C_JAUNE); afficherSymbole(SYM_OISEAU); }
        else putchar(' ');
    }
    printf("\n");
    couleur(C_VERT);
    printf("   ");
    for (x = 0; x < LARGEUR - 2; x++) putchar('_');
    printf("\n\n");

    couleur(invite ? C_JAUNE : C_NORMAL);
    if (invite) printf("        Appuyez sur une touche...          \n");
    else        printf("                                           \n");

    couleur(C_BLEU);
    printf("\n  +");
    for (i = 0; i < LARGEUR; i++) putchar('=');
    printf("+\n");
    couleur(C_NORMAL);
}

void afficherIntro(void)
{
    int n, x, t, titre = (int)strlen(TITRE);

    effacerEcran();

    /* 1. le titre apparait */
    for (n = 0; n <= titre; n++) {
        dessinerCadre(n, -1, -1, 1, 0, n);
        if (attente(DELAI_LETTRE)) return;
    }

    /* 2. Snoopy court vers l'oiseau, la balle le poursuit */
    for (x = 0; x < POS_OISEAU; x++) {
        dessinerCadre(titre, x, x - 8 >= 0 ? x - 8 : -1, 1, 0, x);
        if (attente(DELAI_COURSE)) return;
    }

    /* 3. oiseau attrape : le titre clignote en attendant une touche */
    for (t = 0; ; t++) {
        dessinerCadre(titre, POS_OISEAU, -1, 0, (t / 4) % 2 == 0, t);
        if (attente(120)) break;
    }
}

/* ------------------------------------------------------------------ */
/* Animations de fin de partie                                         */
/* ------------------------------------------------------------------ */

#define NB_CASES (LARGEUR - 2)

/* Dessine un cadre generique : titre colore, ligne de scene, message.
 * IN : titre, lettres (visibles), pal/npal (couleurs du titre), decal (rotation),
 *      cases/coul (contenu et couleur de chaque case de la scene), message */
static void cadreFin(const char *titre, int lettres, const int *pal, int npal, int decal,
                     const wchar_t *cases, const int *coul, const char *message)
{
    int i, n = (int)strlen(titre);
    curseurDebut();
    printf("\n");
    couleur(C_BLEU);
    printf("  +");
    for (i = 0; i < LARGEUR; i++) putchar('=');
    printf("+\n\n  ");
    for (i = 0; i < (LARGEUR - n) / 2 + 1; i++) putchar(' ');
    for (i = 0; i < n; i++) {
        if (i < lettres) { couleur(pal[(i + decal) % npal]); putchar(titre[i]); }
        else putchar(' ');
    }
    printf("\n\n   ");
    for (i = 0; i < NB_CASES; i++) { couleur(coul[i]); afficherSymbole(cases[i]); }
    printf("\n");
    couleur(C_VERT);
    printf("   ");
    for (i = 0; i < NB_CASES; i++) putchar('_');
    printf("\n\n");
    couleur(C_JAUNE);
    printf("   %-39s\n", message);
    couleur(C_BLEU);
    printf("\n  +");
    for (i = 0; i < LARGEUR; i++) putchar('=');
    printf("+\n");
    couleur(C_NORMAL);
}

/* Vide la scene : que des espaces */
static void viderScene(wchar_t *cases, int *coul)
{
    int i;
    for (i = 0; i < NB_CASES; i++) { cases[i] = L' '; coul[i] = C_NORMAL; }
}

/* Laisse le temps de lacher la touche precedente puis vide le clavier */
static void viderClavier(void)
{
    pauseMs(250);
    while (lireTouche() != T_AUCUNE) {}
}

void afficherGameOver(void)
{
    static const int rouge[1] = { C_ROUGE };
    const char *titre = "GAME OVER";
    wchar_t cases[NB_CASES];
    int coul[NB_CASES], n, b, k, centre = NB_CASES / 2;

    viderClavier();
    effacerEcran();

    /* 1. le titre s'ecrit en rouge, Snoopy attend au centre */
    for (n = 0; n <= (int)strlen(titre); n++) {
        viderScene(cases, coul);
        cases[centre] = SYM_SNOOPY; coul[centre] = C_BLANC;
        cadreFin(titre, n, rouge, 1, 0, cases, coul, "");
        if (attente(90)) return;
    }
    /* 2. la balle fonce sur lui */
    for (b = 0; b < centre; b++) {
        viderScene(cases, coul);
        cases[centre] = SYM_SNOOPY; coul[centre] = C_BLANC;
        cases[b] = SYM_BALLE; coul[b] = C_ROUGE;
        cadreFin(titre, (int)strlen(titre), rouge, 1, 0, cases, coul, "");
        if (attente(45)) return;
    }
    /* 3. touche : Snoopy clignote */
    for (k = 0; k < 8; k++) {
        viderScene(cases, coul);
        cases[centre] = (k % 2) ? L'X' : SYM_SNOOPY;
        coul[centre]  = (k % 2) ? C_ROUGE : C_BLANC;
        cadreFin(titre, (int)strlen(titre), rouge, 1, 0, cases, coul, "Snoopy est K.O. !");
        if (attente(150)) return;
    }
    attente(700);
}

void afficherVictoire(int score)
{
    const char *titre = "BRAVO !";
    wchar_t cases[NB_CASES];
    int coul[NB_CASES], n, t, x, centre = NB_CASES / 2;
    char msg[64];

    sprintf(msg, "Score final : %d points", score);
    viderClavier();
    effacerEcran();

    /* 1. le titre apparait en couleurs */
    for (n = 0; n <= (int)strlen(titre); n++) {
        viderScene(cases, coul);
        cases[centre] = SYM_SNOOPY; coul[centre] = C_BLANC;
        cadreFin(titre, n, PALETTE, NB_COULEURS, n, cases, coul, "");
        if (attente(110)) return;
    }
    /* 2. fete : les oiseaux defilent autour de Snoopy qui saute */
    for (t = 0; t < 35; t++) {
        viderScene(cases, coul);
        for (x = 0; x < NB_CASES; x++)
            if ((x + t) % 4 == 0 && x != centre) { cases[x] = SYM_OISEAU; coul[x] = PALETTE[(x + t) % NB_COULEURS]; }
        cases[centre] = SYM_SNOOPY; coul[centre] = (t % 2) ? C_JAUNE : C_BLANC;
        cadreFin(titre, (int)strlen(titre), PALETTE, NB_COULEURS, t, cases, coul, msg);
        if (attente(100)) return;
    }
    attente(500);
}
