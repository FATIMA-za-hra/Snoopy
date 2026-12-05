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

        if (j->mort) {
            j->vies--;
            couleur(C_ROUGE);
            printf("%s Vies restantes : %d\n", j->ticksRestants ? "Snoopy est touche !" : "Temps ecoule !", j->vies);
            continuer();
            if (j->vies <= 0) { finDePartie(j, "*** GAME OVER ***"); return; }
            if (!chargerNiveau(j, j->niveau)) { erreurNiveau(j->niveau); return; }
            effacerEcran(); pause = 0;
        } else if (niveauResolu(j)) {
            int gain = secondesRestantes(j) * POINTS_PAR_SEC;
            j->score += gain;
            couleur(C_VERT);
            printf("Niveau %d reussi ! +%d points (total %d)\n", j->niveau, gain, j->score);
            if (j->niveau == NB_NIVEAUX) {
                continuer();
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

void menuPrincipal(void)
{
    char saisie[100];
    Jeu j;
    for (;;) {
        effacerEcran();
        afficherTitre();
        printf("1. Regles du jeu\n2. Nouveau jeu\n3. Charger une partie\n");
        printf("4. Mot de passe\n5. Scores\n6. Quitter\n\nVotre choix : ");
        switch (attendreTouche()) {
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
