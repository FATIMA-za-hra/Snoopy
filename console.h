/* console.h : fonctions dependantes du systeme (Windows ou Linux/Mac) */
#ifndef CONSOLE_H
#define CONSOLE_H
#include <wchar.h>

enum { T_AUCUNE = 0, T_HAUT = 1000, T_BAS, T_GAUCHE, T_DROITE, T_ECHAP };

void initConsole(void);
void tailleConsole(int *lignes, int *colonnes); /* OUT : taille visible du terminal */
void positionner(int ligne, int colonne);       /* curseur (origine 0,0) */
void montrerCurseur(int visible);
void afficherTexteW(const wchar_t *s, int n);   /* ecrit n caracteres Unicode */
void restaurerConsole(void);
void effacerEcran(void);
void curseurDebut(void);              /* replace le curseur en haut a gauche */
void couleur(int c);                  /* IN : texte 0..15 + fond (c >> 4) */
void afficherSymbole(wchar_t s);      /* IN : code Unicode */
int  lireTouche(void);                /* non bloquant, T_AUCUNE si rien */
int  attendreTouche(void);            /* bloquant */
void pauseMs(int ms);
long tempsMs(void);                   /* horloge en millisecondes */
void lireTexte(char *buf, int taille);/* OUT : ligne saisie sans '\n' */

#endif
