CC=gcc
CFLAGS=-Wall -Wextra -std=c99
SRC=main.c menu.c jeu.c niveau.c affichage.c intro.c console.c sauvegarde.c scores.c

snoopy: $(SRC) *.h
	$(CC) $(CFLAGS) $(SRC) -o snoopy
