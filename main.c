/* main.c : point d'entree de "La revanche de Snoopy" */
#include <stdlib.h>
#include "console.h"
#include "menu.h"

int main(void)
{
    initConsole();
    atexit(restaurerConsole);
    menuPrincipal();
    effacerEcran();
    return 0;
}
