/* intro.h : animations (lancement, Game Over, victoire) dessinees dans l'ecran virtuel */
#ifndef INTRO_H
#define INTRO_H

/* Ecran de lancement : banniere, journal de demarrage (verifications reelles) et course.
 * Une touche quelconque l'interrompt. */
void afficherIntro(void);

/* Animation de defaite (la balle touche Snoopy). Une touche l'interrompt. */
void afficherGameOver(void);

/* Animation de victoire finale avec le score.  IN : score final. Une touche l'interrompt. */
void afficherVictoire(int score);

#endif
