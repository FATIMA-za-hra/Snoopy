LA REVANCHE DE SNOOPY - 8 niveaux

COMPILATION
  Linux / Mac : make    puis ./snoopy
  Windows (MinGW) :
    gcc -std=c99 main.c menu.c jeu.c niveau.c affichage.c intro.c console.c sauvegarde.c scores.c -o snoopy.exe
  Code::Blocks : creer un projet console C, ajouter tous les .c et .h, copier le dossier
  "niveaux" a cote du .cbp.
  Le jeu doit etre lance depuis le dossier qui contient "niveaux".

TOUCHES
  Fleches : se deplacer    ESPACE : casser le bloc vise    P : pause
  S : sauvegarder et revenir au menu    ECHAP : menu

NIVEAUX (mot de passe : nouveaute)
  1 NICHE  : blocs cassables
  2 OSCAR  : balle + blocs invincibles
  3 PLUME  : blocs a pousser case par case
  4 FUSEE  : blocs fleches
  5 PIEGE  : blocs pieges
  6 OMBRE  : blocs disparition / apparition
  7 CADEAU : blocs surprise + 2 balles
  8 FINAL  : mechant Snoopy

CHOIX D'INTERPRETATION
  - L'invincibilite (bonus) protege des balles, de l'ennemi et des pieges.
  - Sauvegarde en fichier binaire.
  - Les blocs surprise sont des blocs cassables avec une ligne SURPRISE dans le fichier niveau.

FICHIERS
  intro : animation de lancement   config.h : valeurs, caracteres, couleurs   jeu : regles        niveau : chargement, mots de passe
  affichage : dessin   console : systeme     sauvegarde, scores  menu : menu et boucle de jeu
