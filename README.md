# SpaceInvaders
# Space Invaders
# Imane TALBI & Massilva

Bienvenue dans notre projet Space Invaders ! 
Ce projet est une réimplémentation du célèbre jeu **Space Invaders** en langage C. Il a été conçu avec une architecture **MVC** (Modèle-Vue-Contrôleur) et propose deux interfaces : une interface terminal (Ncurses) et une interface graphique (SDL3).

## Équipe
* **Imane** : Développement du Modèle, de la logique de jeu et de l'interface Ncurses.
* **Massilva** : Développement de l'interface graphique SDL3 et gestion des assets.

---

## Installation (Dépendances)

Pour compiler et lancer le jeu, votre système a besoin de quelques bibliothèques. 
Sur Ubuntu ou Debian, ouvrez votre terminal et lancez cette commande :


## **Execution**
  1. Compiler le projet : make
  2. Lancer en mode Terminal : make run-ncurses
  3. Lancer en mode Graphique : make run-sdl
  4. Nettoyer les fichiers de compilation : make clean
  5. Vérifier les fuites de mémoire : make valgrind



# Commandes clavier
  **Flèches Gauche/Droite**: Déplacer le vaisseau.
  **Espace** : Tirer un missile.
  **'Q'** : Quitter le jeu proprement.

# Architecture du Projet (MVC)
Le projet est divisé en trois couches distinctes pour assurer une séparation des responsabilités :

  **Modèle (src/model.c)** : Contient les données (structures des ennemis, du joueur, projectiles) et toute la logique métier (calcul des collisions, mise à jour des positions, gestion des scores et des vies).

  **Vue (src/view_ncurses.c & src/view_sdl.c)** : Responsable uniquement de l'affichage. Elle lit l'état du modèle pour dessiner les éléments à l'écran.

  **Contrôleur (src/controller.c)** : Gère les entrées utilisateur (clavier) et transmet les ordres au modèle.

  
```bash
sudo apt update && sudo apt install build-essential libncurses5-dev libsdl2-dev libsdl2-image-dev valgrind


