/* ecran.c : ecran virtuel centre dans le terminal */
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "ecran.h"
#include "console.h"
#include "config.h"

static wchar_t       car[ECRAN_L][ECRAN_C],  avant[ECRAN_L][ECRAN_C];     /* caracteres */
static unsigned char col[ECRAN_L][ECRAN_C],  colAvant[ECRAN_L][ECRAN_C];  /* couleurs   */
static int H = 1, W = 1;                       /* taille du cadre courant            */
static int geoH = -1, geoW = -1, geoLignes = -1, geoColonnes = -1;
static int forcer = 1;                         /* 1 : effacer tout au prochain affichage */
static int haut = 0, gauche = 0;               /* position du cadre dans le terminal */

static void vider(void)
{
    int l, c;
    for (l = 0; l < ECRAN_L; l++)
        for (c = 0; c < ECRAN_C; c++) { car[l][c] = L' '; col[l][c] = C_NORMAL; }
}

void ecranNouveau(int hauteur, int largeur)
{
    H = hauteur < 1 ? 1 : (hauteur > ECRAN_L ? ECRAN_L : hauteur);
    W = largeur < 1 ? 1 : (largeur > ECRAN_C ? ECRAN_C : largeur);
    vider();
}

int ecranLargeur(void) { return W; }
int ecranHauteur(void) { return H; }

void ecranInvalider(void) { forcer = 1; }

void ecranCar(int l, int c, wchar_t ch, int coul)
{
    if (l < 0 || l >= H || c < 0 || c >= W) return;
    car[l][c] = ch;
    col[l][c] = (unsigned char)coul;
}

/* Formate une chaine et la decode en caracteres Unicode.
 * Le texte source est en UTF-8 ; un octet invalide est lu comme du Latin-1,
 * ce qui permet aussi aux fichiers enregistres en ANSI d'afficher les accents. */
static int formater(wchar_t *sortie, int max, const char *fmt, va_list ap)
{
    char tmp[512];
    const unsigned char *p = (const unsigned char *)tmp;
    int n = 0;
    vsnprintf(tmp, sizeof tmp, fmt, ap);
    while (*p && n < max) {
        unsigned b = *p, cp;
        if (b < 0x80) { cp = b; p++; }
        else if ((b & 0xE0) == 0xC0 && (p[1] & 0xC0) == 0x80) {
            cp = ((b & 0x1Fu) << 6) | (p[1] & 0x3Fu); p += 2;
        } else if ((b & 0xF0) == 0xE0 && (p[1] & 0xC0) == 0x80 && (p[2] & 0xC0) == 0x80) {
            cp = ((b & 0x0Fu) << 12) | ((p[1] & 0x3Fu) << 6) | (p[2] & 0x3Fu); p += 3;
        } else { cp = b; p++; }
        sortie[n++] = (wchar_t)cp;
    }
    return n;
}

int ecranTexte(int l, int c, int coul, const char *fmt, ...)
{
    wchar_t s[256];
    va_list ap;
    int n, i;
    va_start(ap, fmt);
    n = formater(s, 256, fmt, ap);
    va_end(ap);
    for (i = 0; i < n; i++) ecranCar(l, c + i, s[i], coul);
    return n;
}

int ecranCentre(int l, int coul, const char *fmt, ...)
{
    wchar_t s[256];
    va_list ap;
    int n, i, c;
    va_start(ap, fmt);
    n = formater(s, 256, fmt, ap);
    va_end(ap);
    c = (W - n) / 2;
    if (c < 0) c = 0;
    for (i = 0; i < n; i++) ecranCar(l, c + i, s[i], coul);
    return n;
}

void ecranRepeter(int l, int c, wchar_t ch, int n, int coul)
{
    int i;
    for (i = 0; i < n; i++) ecranCar(l, c + i, ch, coul);
}

void ecranCadre(int l, int c, int h, int w, int coul)
{
    int i;
    ecranRepeter(l, c + 1, BOX_H, w - 2, coul);
    ecranRepeter(l + h - 1, c + 1, BOX_H, w - 2, coul);
    for (i = 1; i < h - 1; i++) { ecranCar(l + i, c, BOX_V, coul); ecranCar(l + i, c + w - 1, BOX_V, coul); }
    ecranCar(l, c, BOX_HG, coul);         ecranCar(l, c + w - 1, BOX_HD, coul);
    ecranCar(l + h - 1, c, BOX_BG, coul); ecranCar(l + h - 1, c + w - 1, BOX_BD, coul);
}

void ecranSeparateur(int l, int c, int w, int coul)
{
    ecranRepeter(l, c + 1, BOX_H, w - 2, coul);
    ecranCar(l, c, BOX_TG, coul);
    ecranCar(l, c + w - 1, BOX_TD, coul);
}

void ecranAfficher(void)
{
    int lignes, colonnes, l, c, n, h, w;
    tailleConsole(&lignes, &colonnes);
    haut   = (lignes - H) / 2;     if (haut < 0)   haut = 0;
    gauche = (colonnes - W) / 2;   if (gauche < 0) gauche = 0;
    h = H < lignes ? H : lignes;               /* on rogne si le terminal est trop petit */
    w = W < colonnes ? W : colonnes;

    /* nouvel ecran ou fenetre redimensionnee : on efface tout et on redessine */
    if (forcer || lignes != geoLignes || colonnes != geoColonnes || H != geoH || W != geoW) {
        couleur(C_NORMAL);
        effacerEcran();
        memset(avant, 0, sizeof avant);
        memset(colAvant, 255, sizeof colAvant);
        geoLignes = lignes; geoColonnes = colonnes; geoH = H; geoW = W;
        forcer = 0;
    }
    for (l = 0; l < h; l++) {
        if (memcmp(car[l], avant[l], (size_t)w * sizeof(wchar_t)) == 0 &&
            memcmp(col[l], colAvant[l], (size_t)w) == 0) continue;        /* ligne inchangee */
        positionner(haut + l, gauche);
        for (c = 0; c < w; c += n) {                                     /* par plages de meme couleur */
            for (n = 1; c + n < w && col[l][c + n] == col[l][c]; n++) { }
            couleur(col[l][c]);
            afficherTexteW(&car[l][c], n);
        }
        memcpy(avant[l], car[l], (size_t)w * sizeof(wchar_t));
        memcpy(colAvant[l], col[l], (size_t)w);
    }
    couleur(C_NORMAL);
    fflush(stdout);
}

void ecranCurseur(int l, int c)
{
    positionner(haut + l, gauche + c);
    fflush(stdout);
}

int ecranAttendreTouche(void)
{
    int t;
    while ((t = lireTouche()) == T_AUCUNE) {
        pauseMs(30);
        ecranAfficher();            /* redessine si la fenetre a change de taille */
    }
    return t;
}
