/* ecran.h : ecran virtuel.
 * On dessine dans un cadre (tampon de caracteres + couleurs) puis ecranAfficher()
 * le centre dans le terminal et ne reecrit que les lignes modifiees.
 * Le jeu reste donc centre meme si la fenetre est redimensionnee. */
#ifndef ECRAN_H
#define ECRAN_H
#include <wchar.h>

#define ECRAN_L 40      /* taille maximale d'un cadre */
#define ECRAN_C 100

/* Commence un nouveau cadre vide.       IN : hauteur, largeur */
void ecranNouveau(int hauteur, int largeur);
int  ecranLargeur(void);
int  ecranHauteur(void);

/* Ecriture dans le cadre (l, c : origine 0,0 en haut a gauche du cadre) */
void ecranCar(int l, int c, wchar_t ch, int coul);
int  ecranTexte(int l, int c, int coul, const char *fmt, ...);  /* retourne la largeur ecrite */
int  ecranCentre(int l, int coul, const char *fmt, ...);        /* texte centre dans le cadre */
void ecranRepeter(int l, int c, wchar_t ch, int n, int coul);
void ecranCadre(int l, int c, int h, int w, int coul);
void ecranSeparateur(int l, int c, int w, int coul);

/* Affiche le cadre au centre du terminal. */
void ecranAfficher(void);
/* Force un effacement complet au prochain affichage (changement d'ecran). */
void ecranInvalider(void);
/* Place le vrai curseur sur une case du cadre (pour une saisie). */
void ecranCurseur(int l, int c);
/* Attend une touche en redessinant le cadre si le terminal change de taille. */
int  ecranAttendreTouche(void);

#endif
