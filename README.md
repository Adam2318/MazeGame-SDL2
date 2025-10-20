# Maze Game - SDL2

Un jeu de labyrinthe développé en C avec **SDL2**, utilisant des textures, des sons et des menus interactifs.

---

## 🎮 Présentation

- Génération et affichage d’un labyrinthe dynamique
- Gestion des joueurs et des clés
- Affichage des menus et des messages
- Sons et musiques pour améliorer l’expérience
- Optimisé avec des algorithmes pour les murs et les chemins

![Exemple de labyrinthe](assets/images/background.png)

---

## ⚡ Compilation

Assurez-vous d’avoir installé les dépendances SDL2 :

```bash
sudo apt install libsdl2-dev libsdl2-image-dev libsdl2-mixer-dev libsdl2-ttf-dev

Compilez et lancez le jeu avec :
make
./jeu

Pour nettoyer les fichiers objets :
make clean
```
---

##  📂 Structure du projet

```bash
Game/
├─ assets/
│  ├─ images/      # Toutes les images .png
│  └─ sounds/      # Sons et musiques
├─ src/
│  ├─ affichage/   # Gestion de l’affichage
│  ├─ algos/       # Algorithmes du jeu
│  ├─ logic/       # Gestion du jeu et des joueurs
│  ├─ utils/       # Constantes et fonctions utilitaires
│  └─ jeu.c        # Fichier principal (main)
├─ Makefile
└─ murs.dat

```