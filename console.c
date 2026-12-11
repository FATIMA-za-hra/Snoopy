/* console.c : clavier sans ENTREE, curseur et couleurs */
#ifndef _WIN32
#define _DEFAULT_SOURCE
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "console.h"

#ifdef _WIN32
#include <windows.h>
#include <conio.h>

static HANDLE sortie(void) { return GetStdHandle(STD_OUTPUT_HANDLE); }

static void curseurVisible(int v)
{
    CONSOLE_CURSOR_INFO i = { 20, FALSE };
    i.bVisible = v;
    SetConsoleCursorInfo(sortie(), &i);
}

void initConsole(void)      { setvbuf(stdout, NULL, _IONBF, 0); curseurVisible(0); }
void montrerCurseur(int v)  { curseurVisible(v); }
void afficherTexteW(const wchar_t *s, int n) { DWORD k; WriteConsoleW(sortie(), s, (DWORD)n, &k, NULL); }

void tailleConsole(int *lignes, int *colonnes)
{
    CONSOLE_SCREEN_BUFFER_INFO i;
    if (GetConsoleScreenBufferInfo(sortie(), &i)) {
        *colonnes = i.srWindow.Right - i.srWindow.Left + 1;
        *lignes   = i.srWindow.Bottom - i.srWindow.Top + 1;
    } else { *lignes = 24; *colonnes = 80; }
}

void positionner(int l, int c)
{
    CONSOLE_SCREEN_BUFFER_INFO i;
    COORD p;
    GetConsoleScreenBufferInfo(sortie(), &i);
    p.X = (SHORT)(i.srWindow.Left + c);
    p.Y = (SHORT)(i.srWindow.Top + l);
    SetConsoleCursorPosition(sortie(), p);
}
void restaurerConsole(void) { couleur(7); curseurVisible(1); }
void effacerEcran(void)     { system("cls"); }
void curseurDebut(void)     { COORD p = { 0, 0 }; SetConsoleCursorPosition(sortie(), p); }
void couleur(int c)         { SetConsoleTextAttribute(sortie(), (WORD)c); }
void afficherSymbole(wchar_t s) { DWORD n; WriteConsoleW(sortie(), &s, 1, &n, NULL); }
void pauseMs(int ms)        { Sleep(ms); }
long tempsMs(void)          { return (long)GetTickCount(); }

int lireTouche(void)
{
    int t;
    if (!_kbhit()) return T_AUCUNE;
    t = _getch();
    if (t == 0 || t == 224) {
        switch (_getch()) {
        case 72: return T_HAUT;
        case 80: return T_BAS;
        case 75: return T_GAUCHE;
        case 77: return T_DROITE;
        default: return T_AUCUNE;
        }
    }
    return t == 27 ? T_ECHAP : t;
}

void lireTexte(char *buf, int taille)
{
    curseurVisible(1);
    if (!fgets(buf, taille, stdin)) exit(0);
    if (!strchr(buf, '\n')) { int c; while ((c = getchar()) != '\n' && c != EOF) {} }
    buf[strcspn(buf, "\r\n")] = '\0';
    curseurVisible(0);
}

#else
#include <termios.h>
#include <unistd.h>
#include <sys/select.h>
#include <sys/time.h>
#include <sys/ioctl.h>

static struct termios origine;

static void modeJeu(void)
{
    struct termios t = origine;
    t.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &t);
    printf("\033[?25l");
}

void initConsole(void) { setvbuf(stdout, NULL, _IOFBF, 1 << 16); tcgetattr(STDIN_FILENO, &origine); modeJeu(); }
void restaurerConsole(void) { tcsetattr(STDIN_FILENO, TCSANOW, &origine); printf("\033[0m\033[?25h"); }
void effacerEcran(void) { printf("\033[2J\033[H"); }
void curseurDebut(void) { printf("\033[H"); }

void couleur(int c)
{
    static const int fg[16] = {30,34,32,36,31,35,33,37,90,94,92,96,91,95,93,97};
    static const int bg[16] = {40,44,42,46,41,45,43,47,100,104,102,106,101,105,103,107};
    int f = c & 15, b = (c >> 4) & 15;
    if (b) printf("\033[0;%d;%dm", fg[f], bg[b]);
    else   printf("\033[0;%dm", fg[f]);
}

void tailleConsole(int *lignes, int *colonnes)
{
    struct winsize w;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0 && w.ws_row > 0 && w.ws_col > 0) {
        *lignes = w.ws_row; *colonnes = w.ws_col;
    } else { *lignes = 24; *colonnes = 80; }
}

void positionner(int l, int c) { printf("\033[%d;%dH", l + 1, c + 1); }
void montrerCurseur(int v)     { printf(v ? "\033[?25h" : "\033[?25l"); }

void afficherSymbole(wchar_t s)
{
    unsigned u = (unsigned)s;
    if (u < 0x80) putchar((int)u);
    else if (u < 0x800) printf("%c%c", 0xC0 | (u >> 6), 0x80 | (u & 63));
    else printf("%c%c%c", 0xE0 | (u >> 12), 0x80 | ((u >> 6) & 63), 0x80 | (u & 63));
}

void afficherTexteW(const wchar_t *s, int n) { int i; for (i = 0; i < n; i++) afficherSymbole(s[i]); }
void pauseMs(int ms) { fflush(stdout); usleep(ms * 1000); }
long tempsMs(void) { struct timeval t; gettimeofday(&t, NULL); return t.tv_sec * 1000L + t.tv_usec / 1000; }

static int octet(void)
{
    fd_set f; struct timeval t = { 0, 0 }; unsigned char c;
    FD_ZERO(&f); FD_SET(STDIN_FILENO, &f);
    if (select(1, &f, NULL, NULL, &t) <= 0) return -1;
    return read(STDIN_FILENO, &c, 1) == 1 ? c : -1;
}

int lireTouche(void)
{
    int c = octet();
    if (c < 0) return T_AUCUNE;
    if (c != 27) return c;
    if (octet() != '[') return T_ECHAP;
    switch (octet()) {
    case 'A': return T_HAUT;
    case 'B': return T_BAS;
    case 'C': return T_DROITE;
    case 'D': return T_GAUCHE;
    default:  return T_AUCUNE;
    }
}

void lireTexte(char *buf, int taille)
{
    fflush(stdout);
    tcsetattr(STDIN_FILENO, TCSANOW, &origine);
    printf("\033[?25h");
    fflush(stdout);
    if (!fgets(buf, taille, stdin)) { restaurerConsole(); exit(0); }
    if (!strchr(buf, '\n')) { int c; while ((c = getchar()) != '\n' && c != EOF) {} }
    buf[strcspn(buf, "\r\n")] = '\0';
    modeJeu();
}
#endif

int attendreTouche(void)
{
    int t;
    while ((t = lireTouche()) == T_AUCUNE) {
#ifndef _WIN32
        if (feof(stdin)) exit(0);
#endif
        pauseMs(20);
    }
    return t;
}
