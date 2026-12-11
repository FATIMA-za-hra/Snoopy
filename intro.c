/* intro.c : animations
 * Lancement : banniere ASCII puis journal de demarrage a la facon des serveurs
 * Spring / Laravel (les verifications sont reelles), puis une petite course.
 */
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "intro.h"
#include "ecran.h"
#include "console.h"
#include "config.h"
#include "affichage.h"
#include "banniere.h"
#include "niveau.h"
#include "scores.h"

#define LARG 58
#define NB_LOG 4

typedef struct { char heure[9]; char texte[48]; int etat; } Journal;   /* etat : 0 en cours, 1 OK, 2 echec */

static const int PAL_TITRE[5] = { C_CYAN, C_CYAN, C_BLEU, C_BLEU, C_MAGENTA };
static const int PAL_FETE[6]  = { C_JAUNE, C_CYAN, C_VERT, C_MAGENTA, C_ROUGE, C_BLANC };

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

/* Laisse le temps de lacher la touche precedente puis vide le clavier */
static void viderClavier(void)
{
    pauseMs(250);
    while (lireTouche() != T_AUCUNE) {}
}

/* ------------------------------------------------------------------ */
/* Lancement                                                           */
/* ------------------------------------------------------------------ */

/* Dessine l'ecran de lancement.
 * IN : visibles (lignes de banniere), sousTitre, j/nbJ (journal), spin (animation),
 *      xs/xb (Snoopy et balle sur la piste, -1 : absent), oiseau, invite */
static void dessinerIntro(int visibles, int sousTitre, const Journal *j, int nbJ, int spin,
                          int xs, int xb, int oiseau, int invite)
{
    static const char tourne[] = "|/-\\";
    const int piste = 3, fin = LARG - 6;           /* colonnes de la piste de course */
    int i, c0, larg, n, p;

    ecranNouveau(19, LARG);
    c0 = dessinerBanniere(1, BAN_SNOOPY, BAN_SNOOPY_N, PAL_TITRE, 5, 0, visibles);
    larg = largeurBanniere(BAN_SNOOPY, BAN_SNOOPY_N);
    if (sousTitre) {
        ecranTexte(7, c0, C_JAUNE, ":: La revanche de Snoopy ::");
        n = (int)strlen(VERSION_JEU) + 3;
        ecranTexte(7, c0 + larg - n, C_GRIS, "(v%s)", VERSION_JEU);
    }
    for (i = 0; i < nbJ; i++) {
        ecranTexte(9 + i, 3, C_GRIS, "%s", j[i].heure);
        ecranTexte(9 + i, 12, C_VERT, "INFO");
        n = ecranTexte(9 + i, 18, C_BLANC, "%s", j[i].texte);
        for (p = 18 + n + 1; p < LARG - 8; p++) ecranCar(9 + i, p, L'.', C_GRIS);
        if (j[i].etat == 0)      ecranCar(9 + i, LARG - 6, tourne[spin & 3], C_JAUNE);
        else if (j[i].etat == 1) ecranTexte(9 + i, LARG - 6, C_VERT, "OK");
        else                     ecranTexte(9 + i, LARG - 8, C_ROUGE, "ECHEC");
    }
    if (xs >= 0) {
        ecranRepeter(15, piste, BOX_H, fin - piste, C_VERT);
        if (oiseau) ecranCar(14, fin - 2, SYM_OISEAU, C_JAUNE);
        if (xb >= 0 && xb != xs) ecranCar(14, piste + xb, SYM_BALLE, C_ROUGE);
        ecranCar(14, piste + xs, SYM_SNOOPY, C_BLANC);
    }
    if (invite) ecranCentre(17, C_JAUNE, "Appuyez sur une touche pour commencer");
    ecranAfficher();
}

static void ouvrirLigne(Journal *j, const char *texte)
{
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    if (tm) strftime(j->heure, sizeof j->heure, "%H:%M:%S", tm);
    else strcpy(j->heure, "00:00:00");
    snprintf(j->texte, sizeof j->texte, "%s", texte);
    j->etat = 0;
}

void afficherIntro(void)
{
    static Score sc[10];
    Journal j[NB_LOG];
    char buf[48];
    Jeu t;
    int v, n, ok = 0, x, lignes, colonnes, nbScores, i;

    memset(j, 0, sizeof j);
    viderClavier();
    ecranInvalider();

    /* 1. la banniere apparait ligne par ligne */
    for (v = 1; v <= BAN_SNOOPY_N; v++) {
        dessinerIntro(v, 0, j, 0, 0, -1, -1, 1, 0);
        if (attente(110)) return;
    }
    dessinerIntro(BAN_SNOOPY_N, 1, j, 0, 0, -1, -1, 1, 0);
    if (attente(250)) return;

    /* 2. journal de demarrage : chaque ligne correspond a une vraie verification */
    tailleConsole(&lignes, &colonnes);
    snprintf(buf, sizeof buf, "Console initialisée (%dx%d)", colonnes, lignes);
    ouvrirLigne(&j[0], buf);
    for (i = 0; i < 4; i++) { dessinerIntro(BAN_SNOOPY_N, 1, j, 1, i, -1, -1, 1, 0); if (attente(70)) return; }
    j[0].etat = 1;

    ouvrirLigne(&j[1], "Chargement des niveaux (0/8)");
    for (n = 1; n <= NB_NIVEAUX; n++) {
        memset(&t, 0, sizeof t);
        t.vies = VIES_INIT;
        if (chargerNiveau(&t, n)) ok++;
        snprintf(j[1].texte, sizeof j[1].texte, "Chargement des niveaux (%d/%d)", ok, NB_NIVEAUX);
        dessinerIntro(BAN_SNOOPY_N, 1, j, 2, n, -1, -1, 1, 0);
        if (attente(60)) return;
    }
    j[1].etat = (ok == NB_NIVEAUX) ? 1 : 2;

    nbScores = chargerScores(sc, 10);
    snprintf(buf, sizeof buf, "Tableau des scores (%d entrée%s)", nbScores, nbScores > 1 ? "s" : "");
    ouvrirLigne(&j[2], buf);
    for (i = 0; i < 4; i++) { dessinerIntro(BAN_SNOOPY_N, 1, j, 3, i, -1, -1, 1, 0); if (attente(70)) return; }
    j[2].etat = 1;

    ouvrirLigne(&j[3], ok == NB_NIVEAUX ? "Application prête" : "Vérifiez le dossier niveaux/");
    for (i = 0; i < 4; i++) { dessinerIntro(BAN_SNOOPY_N, 1, j, 4, i, -1, -1, 1, 0); if (attente(70)) return; }
    j[3].etat = (ok == NB_NIVEAUX) ? 1 : 2;
    if (attente(200)) return;

    /* 3. Snoopy court vers l'oiseau, la balle le poursuit */
    for (x = 1; x <= 47; x += 2) {
        dessinerIntro(BAN_SNOOPY_N, 1, j, NB_LOG, 0, x, x - 10 >= 0 ? x - 10 : -1, 1, 0);
        if (attente(35)) return;
    }

    /* 4. oiseau attrape : l'invite clignote en attendant une touche */
    for (i = 0; ; i++) {
        dessinerIntro(BAN_SNOOPY_N, 1, j, NB_LOG, 0, 47, -1, 0, (i / 4) % 2 == 0);
        if (attente(120)) break;
    }
}

/* ------------------------------------------------------------------ */
/* Game Over                                                           */
/* ------------------------------------------------------------------ */

/* Dessine l'ecran de defaite.
 * IN : visibles (lignes du titre), sc (colonne de Snoopy dans la piste), sch/scoul (son aspect),
 *      bx (colonne de la balle, -1 : absente), msg */
static void dessinerDefaite(int visibles, wchar_t sch, int scoul, int bx, const char *msg)
{
    static const int rouge[5] = { C_ROUGE, C_ROUGE, C_ROUGE, C_ROUGE, C_ROUGE };
    ecranNouveau(16, LARG);
    dessinerBanniere(2, BAN_GAMEOVER, BAN_GAMEOVER_N, rouge, 5, 0, visibles);
    ecranRepeter(11, 3, BOX_H, LARG - 6, C_VERT);
    ecranCar(10, LARG / 2, sch, scoul);
    if (bx >= 0) ecranCar(10, 3 + bx, SYM_BALLE, C_ROUGE);
    ecranCentre(13, C_JAUNE, "%s", msg);
    ecranAfficher();
}

void afficherGameOver(void)
{
    int n, b, k;
    viderClavier();
    ecranInvalider();

    for (n = 1; n <= BAN_GAMEOVER_N; n++) {                 /* le titre s'ecrit */
        dessinerDefaite(n, SYM_SNOOPY, C_BLANC, -1, "");
        if (attente(100)) return;
    }
    for (b = 0; b < LARG / 2 - 3; b++) {                    /* la balle fonce sur Snoopy */
        dessinerDefaite(BAN_GAMEOVER_N, SYM_SNOOPY, C_BLANC, b, "");
        if (attente(30)) return;
    }
    for (k = 0; k < 8; k++) {                               /* touche : il clignote */
        dessinerDefaite(BAN_GAMEOVER_N, (k % 2) ? L'X' : SYM_SNOOPY, (k % 2) ? C_ROUGE : C_BLANC, -1,
                        "Snoopy est K.O. !");
        if (attente(150)) return;
    }
    attente(700);
}

/* ------------------------------------------------------------------ */
/* Victoire                                                            */
/* ------------------------------------------------------------------ */

/* IN : visibles (lignes du titre), t (temps d'animation), score */
static void dessinerFete(int visibles, int t, int score)
{
    const int centre = LARG / 2, lb = 34;
    int x;
    ecranNouveau(17, LARG);
    dessinerBanniere(1, BAN_BRAVO, BAN_BRAVO_N, PAL_FETE, 6, t, visibles);
    if (visibles >= BAN_BRAVO_N) {
        for (x = 3; x < LARG - 3; x++)                       /* les oiseaux defilent */
            if ((x + t) % 4 == 0 && x != centre) ecranCar(8, x, SYM_OISEAU, PAL_FETE[(x + t) % 6]);
        ecranCar(9 - (t % 2), centre, SYM_SNOOPY, (t % 2) ? C_JAUNE : C_BLANC);   /* Snoopy saute */
        ecranRepeter(10, 3, BOX_H, LARG - 6, C_VERT);
        /* le score final est dans le cadre du bas */
        ecranCadre(12, (LARG - lb) / 2, 3, lb, C_JAUNE);
        ecranCentre(13, C_JAUNE, "SCORE FINAL : %d points", score);
    }
    ecranAfficher();
}

void afficherVictoire(int score)
{
    int n, t;
    viderClavier();
    ecranInvalider();

    for (n = 1; n <= BAN_BRAVO_N; n++) {                    /* le titre apparait en couleurs */
        dessinerFete(n, n, score);
        if (attente(110)) return;
    }
    for (t = 0; t < 40; t++) {                              /* fete */
        dessinerFete(BAN_BRAVO_N, t, score);
        if (attente(100)) return;
    }
    attente(500);
}
