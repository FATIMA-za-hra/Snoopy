LA REVANCHE DE SNOOPY - 8 niveaux

COMPILATION
  Linux / Mac : make    puis ./snoopy
  Windows (MinGW) :
    gcc -std=c99 main.c menu.c jeu.c niveau.c affichage.c intro.c ecran.c banniere.c console.c sauvegarde.c scores.c -o snoopy.exe
  Code::Blocks : creer un projet console C, ajouter tous les .c et .h, copier le dossier
  "niveaux" a cote du .cbp.
  Le jeu doit etre lance depuis le dossier qui contient "niveaux".

AJOUTS (creativite, sans changer les regles)
  - affichage centre dans le terminal (ecran virtuel : ecran.c), meme si la fenetre est redimensionnee
  - banniere ASCII et journal de demarrage a la facon Spring / Laravel (banniere.c, intro.c)
  - plateau avec barre de temps, coeurs, oiseaux et direction visee
  - intro.c : ecran de lancement anime (titre lettre par lettre, Snoopy poursuivi par la balle)
  - animation de Game Over (la balle touche Snoopy) et de victoire finale (oiseaux en fete)
  - message "Oiseau attrape ! n/4" pendant 1,2 s a chaque oiseau recupere
  - menu a fleche : Haut/Bas + ENTREE (les touches 1 a 6 marchent toujours)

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
