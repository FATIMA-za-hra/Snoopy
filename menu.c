/* menu.c : menu, boucle de jeu, victoire et defaite */
#include <stdio.h>
#include <string.h>
#include "menu.h"
#include "jeu.h"
#include "niveau.h"
#include "affichage.h"
#include "console.h"
#include "sauvegarde.h"
#include "scores.h"
#include "intro.h"

static void continuer(void)
{
    couleur(C_NORMAL);
    printf("\nAppuyez sur une touche...\n");
    pauseMs(400);
    while (lireTouche() != T_AUCUNE) {}     /* vide le tampon clavier */
    attendreTouche();
}

static void finDePartie(const Jeu *j, const char *titre)
{
    char nom[21];
    effacerEcran();
    couleur(C_JAUNE);
    printf("%s\n\nScore final : %d\n\nVotre nom : ", titre, j->score);
    couleur(C_NORMAL);
    while (lireTouche() != T_AUCUNE) {}
    lireTexte(nom, sizeof nom);
    enregistrerScore(nom, j->score, j->niveau);
}

static void demanderSauvegarde(const Jeu *j)
{
    char nom[100];
    effacerEcran();
    printf("Nom du fichier de sauvegarde : ");
    lireTexte(nom, sizeof nom);
    if (*nom && sauvegarderPartie(nom, j)) printf("Partie sauvegardee.\n");
    else printf("Echec de la sauvegarde.\n");
    continuer();
}

static int erreurNiveau(int n)
{
    effacerEcran();
    printf("Impossible de charger %s/niveau%d.txt\n", DOSSIER_NIVEAUX, n);
    printf("Lancez le jeu depuis son dossier.\n");
    continuer();
    return 0;
}

/* Boucle d'une partie, jusqu'a la victoire, la defaite ou le retour au menu */
static void jouer(Jeu *j)
{
    int pause = 0, touche;
    int oiseauxVus = j->oiseaux;        /* pour detecter une capture d'oiseau */
    long finFlash = 0;                  /* fin de l'effet "oiseau attrape"    */
    long suivant = tempsMs() + TICK_MS;
    effacerEcran();

    for (;;) {
        while ((touche = lireTouche()) != T_AUCUNE && !j->mort && !niveauResolu(j)) {
            if (touche == 'p' || touche == 'P') pause = !pause;
            else if (touche == 's' || touche == 'S') { demanderSauvegarde(j); return; }
            else if (touche == T_ECHAP) return;
            else if (!pause) {
                if      (touche == T_HAUT)   deplacerSnoopy(j, HAUT);
                else if (touche == T_BAS)    deplacerSnoopy(j, BAS);
                else if (touche == T_GAUCHE) deplacerSnoopy(j, GAUCHE);
                else if (touche == T_DROITE) deplacerSnoopy(j, DROITE);
                else if (touche == ' ')      casserBloc(j);
            }
        }
        if (tempsMs() - suivant >= 0) {
            suivant = tempsMs() + TICK_MS;
            if (!pause && !j->mort && !niveauResolu(j)) avancerTemps(j);
        }
        afficherPlateau(j, pause);

        /* effet : message colore pendant 1,2 s quand un oiseau est attrape */
        if (j->oiseaux < oiseauxVus) oiseauxVus = j->oiseaux;      /* nouveau niveau */
        if (j->oiseaux > oiseauxVus) { oiseauxVus = j->oiseaux; finFlash = tempsMs() + 1200; }
        if (!j->mort && !niveauResolu(j)) {
            if (tempsMs() < finFlash) {
                couleur((tempsMs() / 150) % 2 ? C_JAUNE : C_VERT);
                afficherSymbole(SYM_OISEAU);
                printf(" Oiseau attrape ! %d/%d ", j->oiseaux, NB_OISEAUX);
                afficherSymbole(SYM_OISEAU);
                printf("         \n");
                couleur(C_NORMAL);
            } else printf("                                        \n");
        }

        if (j->mort) {
            j->vies--;
            couleur(C_ROUGE);
            printf("%s Vies restantes : %d\n", j->ticksRestants ? "Snoopy est touche !" : "Temps ecoule !", j->vies);
            continuer();
            if (j->vies <= 0) { afficherGameOver(); finDePartie(j, "*** GAME OVER ***"); return; }
            if (!chargerNiveau(j, j->niveau)) { erreurNiveau(j->niveau); return; }
            effacerEcran(); pause = 0;
        } else if (niveauResolu(j)) {
            int gain = secondesRestantes(j) * POINTS_PAR_SEC;
            j->score += gain;
            couleur(C_VERT);
            printf("Niveau %d reussi ! +%d points (total %d)\n", j->niveau, gain, j->score);
            if (j->niveau == NB_NIVEAUX) {
                continuer();
                afficherVictoire(j->score);
                finDePartie(j, "BRAVO ! Vous avez termine le jeu !");
                return;
            }
            printf("Code d'acces du niveau %d : %s\n", j->niveau + 1, motDePasse(j->niveau + 1));
            continuer();
            if (!chargerNiveau(j, j->niveau + 1)) { erreurNiveau(j->niveau + 1); return; }
            effacerEcran(); pause = 0;
        }
        pauseMs(15);
    }
}

static void nouvellePartie(int niveau)
{
    Jeu j;
    memset(&j, 0, sizeof j);
    j.vies = VIES_INIT;
    if (chargerNiveau(&j, niveau)) jouer(&j);
    else erreurNiveau(niveau);
}

/* Entrees du menu principal (ordre = ordre d'affichage) */
#define NB_ENTREES 6
static const char *ENTREES[NB_ENTREES] = {
    "Regles du jeu", "Nouveau jeu", "Charger une partie",
    "Mot de passe", "Scores", "Quitter"
};

/* Menu a fleche : Haut/Bas deplacent la fleche, ENTREE valide.
 * Les touches 1 a 6 restent des raccourcis.
 * IN/OUT : sel (entree surlignee)     Retour : entree choisie (0..5) */
static int choisirMenu(int *sel)
{
    int i, touche;
    effacerEcran();
    for (;;) {
        curseurDebut();
        afficherTitre();
        printf("\n");
        for (i = 0; i < NB_ENTREES; i++) {
            if (i == *sel) {
                couleur(C_JAUNE);
                printf("   ");
                afficherSymbole(SYM_FLECHE_MENU);
                printf(" %d. %-24s\n", i + 1, ENTREES[i]);
            } else {
                couleur(C_NORMAL);
                printf("     %d. %-24s\n", i + 1, ENTREES[i]);
            }
        }
        couleur(C_NORMAL);
        printf("\n  Haut/Bas : choisir    ENTREE : valider\n");

        touche = attendreTouche();
        if (touche == T_HAUT)        *sel = (*sel + NB_ENTREES - 1) % NB_ENTREES;
        else if (touche == T_BAS)    *sel = (*sel + 1) % NB_ENTREES;
        else if (touche == '\r' || touche == '\n' || touche == ' ') return *sel;
        else if (touche >= '1' && touche < '1' + NB_ENTREES) {
            *sel = touche - '1';
            return *sel;
        }
    }
}

void menuPrincipal(void)
{
    char saisie[100];
    Jeu j;
    int sel = 0;
    afficherIntro();
    for (;;) {
        switch (choisirMenu(&sel) + '1') {
        case '1': effacerEcran(); afficherRegles(); continuer(); break;
        case '2': nouvellePartie(1); break;
        case '3':
            effacerEcran();
            printf("Nom du fichier de sauvegarde : ");
            lireTexte(saisie, sizeof saisie);
            if (chargerPartie(saisie, &j)) jouer(&j);
            else { printf("Fichier introuvable ou invalide.\n"); continuer(); }
            break;
        case '4':
            effacerEcran();
            printf("Mot de passe : ");
            lireTexte(saisie, sizeof saisie);
            if (niveauDuMotDePasse(saisie)) nouvellePartie(niveauDuMotDePasse(saisie));
            else { printf("Mot de passe inconnu.\n"); continuer(); }
            break;
        case '5': effacerEcran(); afficherScores(); continuer(); break;
        case '6': return;
        default: break;
        }
    }
}
