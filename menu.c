/* menu.c : menu a fleche, boucle de jeu, victoire et defaite */
#include <stdio.h>
#include <string.h>
#include "menu.h"
#include "jeu.h"
#include "niveau.h"
#include "affichage.h"
#include "console.h"
#include "ecran.h"
#include "sauvegarde.h"
#include "scores.h"
#include "intro.h"

/* Laisse lacher la touche precedente, vide le clavier puis attend une touche */
static void attendreEntree(void)
{
    pauseMs(300);
    while (lireTouche() != T_AUCUNE) {}
    ecranAttendreTouche();
}

/* Panneau d'information puis attente d'une touche */
static void message(const char *titre, int coul, int n, const char *const *lignes, const int *couls)
{
    afficherMessage(titre, coul, n, lignes, couls);
    attendreEntree();
}

/* Saisie d'une ligne de texte dans un ecran de saisie centre.
 * IN : titre, info (ou NULL), invite, taille     OUT : buf */
static void saisir(const char *titre, const char *info, const char *invite, char *buf, int taille)
{
    while (lireTouche() != T_AUCUNE) {}
    afficherSaisie(titre, info, invite);
    ecranCurseur(SAISIE_L, SAISIE_C);
    lireTexte(buf, taille);
    ecranInvalider();
}

static void finDePartie(const Jeu *j, const char *titre)
{
    char nom[21], info[64];
    snprintf(info, sizeof info, "Score final : %d points", j->score);
    saisir(titre, info, "Entrez votre nom pour le tableau des scores :", nom, sizeof nom);
    enregistrerScore(nom, j->score, j->niveau);
}

static void demanderSauvegarde(const Jeu *j)
{
    char nom[100];
    const char *ok[1] = { nom };
    const char *ko[1] = { "Aucun fichier n'a été écrit." };
    saisir("SAUVEGARDE", NULL, "Nom du fichier de sauvegarde :", nom, sizeof nom);
    if (*nom && sauvegarderPartie(nom, j)) message("PARTIE SAUVEGARDÉE", C_VERT, 1, ok, NULL);
    else message("SAUVEGARDE ANNULÉE", C_ROUGE, 1, ko, NULL);
}

static void erreurNiveau(int n)
{
    char l1[64];
    const char *lignes[2] = { l1, "Lancez le jeu depuis son dossier." };
    snprintf(l1, sizeof l1, "Impossible de charger %s/niveau%d.txt", DOSSIER_NIVEAUX, n);
    message("ERREUR", C_ROUGE, 2, lignes, NULL);
}

/* Panneau affiche a la fin d'un niveau : bonus de temps, score et code du niveau suivant */
static void niveauReussi(const Jeu *j, int sec, int gain)
{
    char l1[64], l2[64], l3[64], l4[64], titre[32];
    const char *lignes[5];
    int couls[5], n = 0;
    snprintf(titre, sizeof titre, "NIVEAU %d RÉUSSI", j->niveau);
    snprintf(l1, sizeof l1, "Temps restant : %d s", sec);
    snprintf(l2, sizeof l2, "Bonus : %d × %d = +%d points", sec, POINTS_PAR_SEC, gain);
    snprintf(l3, sizeof l3, "Score total : %d points", j->score);
    lignes[n] = l1; couls[n++] = C_NORMAL;
    lignes[n] = l2; couls[n++] = C_VERT;
    lignes[n] = l3; couls[n++] = C_JAUNE;
    if (j->niveau < NB_NIVEAUX) {
        snprintf(l4, sizeof l4, "Code d'accès du niveau %d : %s", j->niveau + 1, motDePasse(j->niveau + 1));
        lignes[n] = "";  couls[n++] = C_NORMAL;
        lignes[n] = l4;  couls[n++] = C_CYAN;
    }
    message(titre, C_VERT, n, lignes, couls);
}

/* Boucle d'une partie, jusqu'a la victoire, la defaite ou le retour au menu */
static void jouer(Jeu *j)
{
    int pause = 0, touche, coulMsg;
    int oiseauxVus = j->oiseaux;        /* pour detecter une capture d'oiseau */
    long finFlash = 0;                  /* fin de l'effet "oiseau attrape"    */
    long suivant = tempsMs() + TICK_MS;
    char msg[96];
    ecranInvalider();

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

        /* effet : message colore pendant 1,2 s quand un oiseau est attrape */
        if (j->oiseaux < oiseauxVus) oiseauxVus = j->oiseaux;          /* nouveau niveau */
        if (j->oiseaux > oiseauxVus) { oiseauxVus = j->oiseaux; finFlash = tempsMs() + 1200; }
        msg[0] = '\0'; coulMsg = C_NORMAL;
        if (!j->mort && !niveauResolu(j) && tempsMs() < finFlash) {
            snprintf(msg, sizeof msg, "♫ Oiseau attrapé !  %d/%d ♫", j->oiseaux, NB_OISEAUX);
            coulMsg = ((tempsMs() / 150) % 2) ? C_JAUNE : C_VERT;
        }
        afficherPlateau(j, pause, msg, coulMsg);

        if (j->mort) {
            j->vies--;
            snprintf(msg, sizeof msg, "%s  Vies restantes : %d",
                     j->ticksRestants ? "Snoopy est touché !" : "Temps écoulé !", j->vies);
            afficherPlateau(j, 0, msg, C_ROUGE);
            attendreEntree();
            if (j->vies <= 0) { afficherGameOver(); finDePartie(j, "GAME OVER"); return; }
            if (!chargerNiveau(j, j->niveau)) { erreurNiveau(j->niveau); return; }
            pause = 0; suivant = tempsMs() + TICK_MS;
            ecranInvalider();
        } else if (niveauResolu(j)) {
            int sec = secondesRestantes(j), gain = sec * POINTS_PAR_SEC;
            j->score += gain;                      /* le score est complet avant tout affichage */
            niveauReussi(j, sec, gain);
            if (j->niveau == NB_NIVEAUX) {
                afficherVictoire(j->score);        /* BRAVO avec le score final */
                finDePartie(j, "FÉLICITATIONS");
                return;
            }
            if (!chargerNiveau(j, j->niveau + 1)) { erreurNiveau(j->niveau + 1); return; }
            pause = 0; suivant = tempsMs() + TICK_MS;
            ecranInvalider();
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
static const char *const ENTREES[NB_ENTREES] = {
    "Règles du jeu", "Nouveau jeu", "Charger une partie",
    "Mot de passe", "Meilleurs scores", "Quitter"
};

/* Menu a fleche : Haut/Bas deplacent la selection, ENTREE valide.
 * Les touches 1 a 6 restent des raccourcis.
 * IN/OUT : sel (entree surlignee)     Retour : entree choisie (0..5) */
static int choisirMenu(int *sel)
{
    int touche;
    ecranInvalider();
    for (;;) {
        afficherMenu(ENTREES, NB_ENTREES, *sel);
        while ((touche = lireTouche()) == T_AUCUNE) {
            pauseMs(30);
            ecranAfficher();                       /* recentre si la fenetre change de taille */
        }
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
    static Score sc[10];
    char saisie[100];
    const char *inconnu[1] = { "Ce mot de passe ne correspond à aucun niveau." };
    const char *invalide[1] = { "Fichier introuvable ou invalide." };
    Jeu j;
    int sel = 0, niv, n;
    afficherIntro();
    for (;;) {
        switch (choisirMenu(&sel)) {
        case 0: afficherRegles(); attendreEntree(); break;
        case 1: nouvellePartie(1); break;
        case 2:
            saisir("CHARGER UNE PARTIE", NULL, "Nom du fichier de sauvegarde :", saisie, sizeof saisie);
            if (!*saisie) break;
            if (chargerPartie(saisie, &j)) jouer(&j);
            else message("CHARGEMENT IMPOSSIBLE", C_ROUGE, 1, invalide, NULL);
            break;
        case 3:
            saisir("MOT DE PASSE", NULL, "Entrez le mot de passe d'un niveau :", saisie, sizeof saisie);
            if (!*saisie) break;
            niv = niveauDuMotDePasse(saisie);
            if (niv) nouvellePartie(niv);
            else message("MOT DE PASSE INCONNU", C_ROUGE, 1, inconnu, NULL);
            break;
        case 4:
            n = chargerScores(sc, 10);
            afficherEcranScores(sc, n);
            attendreEntree();
            break;
        default: return;
        }
    }
}
