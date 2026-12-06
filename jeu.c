/* jeu.c : regles du jeu */
#include "jeu.h"

void decalage(Direction d, int *dl, int *dc)
{
    *dl = (d == BAS) - (d == HAUT);
    *dc = (d == DROITE) - (d == GAUCHE);
}

static int dansNiveau(int l, int c)
{
    return l >= 0 && l < LIGNES && c >= 0 && c < COLONNES;
}

/* Une case est libre pour un bloc : vide, sans ennemi */
static int libre(const Jeu *j, int l, int c)
{
    if (!dansNiveau(l, c) || j->grille[l][c] != VIDE) return 0;
    return !(j->aEnnemi && j->ennemi.l == l && j->ennemi.c == c);
}

/* Teste le contact avec une balle ou l'ennemi */
static void verifierCollisions(Jeu *j)
{
    int i;
    if (j->invincible > 0) return;
    for (i = 0; i < j->nbBalles; i++)
        if (j->balles[i].pos.l == j->snoopy.l && j->balles[i].pos.c == j->snoopy.c) j->mort = 1;
    if (j->aEnnemi && j->ennemi.l == j->snoopy.l && j->ennemi.c == j->snoopy.c) j->mort = 1;
}

/* Deplace un bloc et ses proprietes */
static void deplacerBloc(Jeu *j, int l, int c, int nl, int nc)
{
    j->grille[nl][nc] = j->grille[l][c];
    j->sens[nl][nc]   = j->sens[l][c];
    j->pousse[nl][nc] = 1;
    j->grille[l][c] = VIDE;
    j->pousse[l][c] = 0;
}

void deplacerSnoopy(Jeu *j, Direction d)
{
    int dl, dc, l, c, type;
    decalage(d, &dl, &dc);
    j->regard = d;
    l = j->snoopy.l + dl;
    c = j->snoopy.c + dc;
    if (!dansNiveau(l, c)) return;              /* Snoopy ne sort pas du niveau */
    type = j->grille[l][c];

    switch (type) {
    case PIEGE:                                 /* mort instantanee */
        if (j->invincible == 0) j->mort = 1;
        return;
    case CASSABLE:
    case INVINCIBLE:
        return;
    case DISPARAIT:
        if (!j->disparusCaches) return;
        break;
    case POUSSABLE:                             /* une case, une seule fois */
        if (j->pousse[l][c] || !libre(j, l + dl, c + dc)) return;
        deplacerBloc(j, l, c, l + dl, c + dc);
        break;
    case FLECHE: {                              /* glisse jusqu'a un obstacle */
        int adl, adc, nl = l, nc = c;
        if (j->pousse[l][c]) return;
        /* Le sens du bloc fleche vient de sa fleche, pas de la
           direction dans laquelle Snoopy l'a pousse. */
        adl = (j->sens[l][c] == BAS) - (j->sens[l][c] == HAUT);
        adc = (j->sens[l][c] == DROITE) - (j->sens[l][c] == GAUCHE);
        if (adl == 0 && adc == 0) return;
        while (libre(j, nl + adl, nc + adc)) { nl += adl; nc += adc; }
        if (nl == l && nc == c) return;
        deplacerBloc(j, l, c, nl, nc);
        break;
    }
    case OISEAU:
        j->grille[l][c] = VIDE;
        j->oiseaux++;
        break;
    default:
        break;
    }
    j->snoopy.l = l;
    j->snoopy.c = c;
    verifierCollisions(j);
}

void casserBloc(Jeu *j)
{
    int dl, dc, l, c;
    decalage(j->regard, &dl, &dc);
    l = j->snoopy.l + dl;
    c = j->snoopy.c + dc;
    if (!dansNiveau(l, c) || j->grille[l][c] != CASSABLE) return;
    j->grille[l][c] = VIDE;
    switch (j->surprise[l][c]) {
    case SURPRISE_VIE:        j->vies++; break;
    case SURPRISE_INVINCIBLE: j->invincible = DUREE_INVINCIBLE; break;
    case SURPRISE_GEL:        j->gel = DUREE_GEL; break;
    default: break;
    }
    j->surprise[l][c] = RIEN;
}

/* Les balles vont en diagonale et ne rebondissent que sur les bords */
static void deplacerBalles(Jeu *j)
{
    int i;
    for (i = 0; i < j->nbBalles; i++) {
        Balle *b = &j->balles[i];
        if (b->pos.l + b->dl < 0 || b->pos.l + b->dl >= LIGNES)   b->dl = -b->dl;
        if (b->pos.c + b->dc < 0 || b->pos.c + b->dc >= COLONNES) b->dc = -b->dc;
        b->pos.l += b->dl;
        b->pos.c += b->dc;
    }
}

/* Le mechant Snoopy se rapproche du vrai, uniquement par les cases vides */
static void deplacerEnnemi(Jeu *j)
{
    int dl = (j->snoopy.l > j->ennemi.l) - (j->snoopy.l < j->ennemi.l);
    int dc = (j->snoopy.c > j->ennemi.c) - (j->snoopy.c < j->ennemi.c);
    if (dc && libre(j, j->ennemi.l, j->ennemi.c + dc))      j->ennemi.c += dc;
    else if (dl && libre(j, j->ennemi.l + dl, j->ennemi.c)) j->ennemi.l += dl;
}

void avancerTemps(Jeu *j)
{
    if (j->invincible > 0) j->invincible--;
    if (j->gel > 0) { j->gel--; verifierCollisions(j); return; }  /* temps fige */

    j->horloge++;
    if (j->ticksRestants > 0) j->ticksRestants--;
    if (j->horloge % PERIODE_DISPARITION == 0) {
        /* un bloc ne reapparait pas sur Snoopy : on attend qu'il parte */
        if (!j->disparusCaches || j->grille[j->snoopy.l][j->snoopy.c] != DISPARAIT)
            j->disparusCaches = !j->disparusCaches;
    }
    if (j->horloge % PERIODE_BALLE == 0) deplacerBalles(j);
    verifierCollisions(j);
    if (j->aEnnemi && j->horloge % PERIODE_ENNEMI == 0) deplacerEnnemi(j);
    verifierCollisions(j);
    if (j->ticksRestants == 0) j->mort = 1;
}

int niveauResolu(const Jeu *j)      { return j->oiseaux >= NB_OISEAUX; }
int secondesRestantes(const Jeu *j) { return (j->ticksRestants + TICKS_PAR_SEC - 1) / TICKS_PAR_SEC; }
