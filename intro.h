/* intro.h : ecran d'introduction anime (ajout, ne touche pas aux regles du jeu) */
#ifndef INTRO_H
#define INTRO_H

/* Joue l'animation de lancement. Une touche quelconque l'interrompt. */
void afficherIntro(void);

/* Animation de defaite (balle qui touche Snoopy). Une touche l'interrompt. */
void afficherGameOver(void);

/* Animation de victoire finale. IN : score final. Une touche l'interrompt. */
void afficherVictoire(int score);

#endif
