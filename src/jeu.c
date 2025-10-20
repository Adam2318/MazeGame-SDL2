#include <SDL2/SDL_render.h>
#define SDL_MAIN_HANDLED
#include "./algos/partition_avec_arete.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "./affichage/affichage_labyrinthe.h"
#include "./affichage/affichage_menus.h"
#include "./utils/constantes.h"
#include "./algos/dist_connu.h"
#include "./logic/gestion_cles.h"
#include "./logic/gestion_joueurs.h"
#include "./logic/logique_jeu.h"

void jouer_parcours(SDL_Renderer *renderer, joueur *joueur2,
                    SDL_Texture *joueur2tex, file *F, int width, int height,
                    cle *cle_dist, cle *cles, int labyrinthe[N][N],
                    garde gardiens[]) {


  if (collision_avec_garde(joueur2, gardiens, 2)) {
    printf("collision detecte");
    joueur2->nbr_cles_joueur = 0;
    joueur2->score = 0;
    joueur2->x = 0;
    joueur2->y = 0;
    int origine = 0;
    int min_distance = INF;
    for (int i = 0; i < nb_cles; i++) {
      if (cles[i].active) {
        int dest = cles[i].n;
        file tmp;
        initialiser_file(&tmp);
        algo_destination_connu(labyrinthe, origine, dest, &tmp);

        int d = taille_file(&tmp);
        if (d > 0 && d < min_distance) {
          min_distance = d;
          *cle_dist = cles[i];
        }
      }
    }
    initialiser_file(F);
    algo_destination_connu(labyrinthe, origine, cle_dist->n, F);
    jouer_parcours(renderer, joueur2, joueur2tex, F, width, height, cle_dist,
                   cles, labyrinthe, gardiens);
    return;
  } else {
    if (joueur2->nbr_cles_joueur >= 5) {
      if (!filevide(F)) {
        int prochain = defiler(F);
        int x = prochain % N_LABY;
        int y = prochain / N_LABY;
        joueur2->x = x;
        joueur2->y = y;
        afficher_joueur(renderer, joueur2tex, x, y, width, height);

      } else {
        int dist_ancienne = cle_dist->n;
        initialiser_file(F);
        if (dist_ancienne != 19) {
          algo_destination_connu(labyrinthe, dist_ancienne, 19, F);
          jouer_parcours(renderer, joueur2, joueur2tex, F, width, height,
                         cle_dist, cles, labyrinthe, gardiens);
        }
      }
    } else {
      if (!filevide(F)) {
        int prochain = defiler(F);
        int x = prochain % N_LABY;
        int y = prochain / N_LABY;
        joueur2->x = x;
        joueur2->y = y;
        afficher_joueur(renderer, joueur2tex, x, y, width, height);

      } else {
        int dist_ancienne = cle_dist->n;
        int min_distance = INF;
        for (int i = 0; i < nb_cles; i++) {
          if (cles[i].active) {
            int dest = cles[i].n;
            file tmp;
            initialiser_file(&tmp);
            algo_destination_connu(labyrinthe, dist_ancienne, dest, &tmp);

            int d = taille_file(&tmp);
            if (d > 0 && d < min_distance) {
              min_distance = d;
              *cle_dist = cles[i];
            }
          }
        }
        initialiser_file(F);
        algo_destination_connu(labyrinthe, dist_ancienne, cle_dist->n, F);
        jouer_parcours(renderer, joueur2, joueur2tex, F, width, height,
                       cle_dist, cles, labyrinthe, gardiens);
      }
    }
  }
}

void move_gardiens(SDL_Renderer *renderer, garde *gar,
                   SDL_Texture *texture_gardien, file *g, int width,
                   int height) {
  if (!filevide(g)) {
    int prochain = defiler(g);
    int x = prochain % N_LABY;
    int y = prochain / N_LABY;
    gar->x = x;
    gar->y = y;
    afficher_gardes(renderer, texture_gardien, *gar, width, height);
  }
}
int main() {
  int coor[nb_cles][2] = {{0, 2},  {6, 3},  {14, 2}, {17, 5},  {4, 8},  {8, 9},
                          {19, 8}, {1, 18}, {8, 16}, {13, 14}, {19, 14}};
  int murs[N_LABY][N_LABY];
  int murs_affichage[N_LABY][N_LABY];
  int labyrinthe[N][N];
  if (!charger_murs("murs.dat", murs)) {
    preparer_murs(murs);
  }

  memcpy(murs_affichage, murs, sizeof(murs));
  construire_matrice_adjacence(murs, labyrinthe);

  // initialiser sdl
  if (SDL_Init(SDL_INIT_VIDEO) != 0) {
    fprintf(stderr, "Erreur d'initialisation de SDL: %s\n", SDL_GetError());
    return 1;
  }

  if (IMG_Init(IMG_INIT_JPG | IMG_INIT_PNG) == 0) {
    fprintf(stderr, "Erreur d'initialisation de SDL_image: %s\n",
            IMG_GetError());
    SDL_Quit();
    return 1;
  }

  int width = 1400, height = 600, mode = 0;
  SDL_Window *window = SDL_CreateWindow("Fuite Croisée", SDL_WINDOWPOS_CENTERED,
                                        SDL_WINDOWPOS_CENTERED, width, height,
                                        SDL_WINDOW_RESIZABLE);
  if (!window) {
    fprintf(stderr, "Erreur fenêtre SDL : %s\n", SDL_GetError());
    IMG_Quit();
    SDL_Quit();
    return 1;
  }

  SDL_Renderer *renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
  if (!renderer) {
    fprintf(stderr, "Erreur renderer SDL : %s\n", SDL_GetError());
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
    return 1;
  }

  SDL_Texture *startButton = load_texture(renderer, "./assets/images/start.png"

);
  int largeur1 = 0, hauteur1 = 0;
  if (startButton)
    SDL_QueryTexture(startButton, NULL, NULL, &largeur1, &hauteur1);

  SDL_Texture *background = load_texture(renderer, "./assets/images/background.png"

);
  int largeur2 = 0, hauteur2 = 0;
  if (background)
    SDL_QueryTexture(background, NULL, NULL, &largeur2, &hauteur2);

  SDL_Texture *background2 = load_texture(renderer, "./assets/images/background2.png"

);
  SDL_Texture *grille = load_texture(renderer, "./assets/images/grille.png"

);
  SDL_Texture *porte = load_texture(renderer, "./assets/images/porte.png"

);


  SDL_Surface *surface_tileset = IMG_Load("./assets/images/tileset.png"

);
  if (!surface_tileset) {
    printf("Erreur chargement tileset: %s\n", IMG_GetError());
    exit(1);
  }
  SDL_Texture *tileset =
      SDL_CreateTextureFromSurface(renderer, surface_tileset);
  SDL_FreeSurface(surface_tileset);

  SDL_Surface *surf_joueur1 = IMG_Load("./assets/images/prisonnier1.png"

);
  if (!surf_joueur1) {
    printf("Erreur chargement joueur: %s\n", IMG_GetError());
    exit(1);
  }
  SDL_Texture *texture_joueur1 =
      SDL_CreateTextureFromSurface(renderer, surf_joueur1);
  SDL_FreeSurface(surf_joueur1);

  SDL_Surface *surf_joueur2 = IMG_Load("./assets/images/prisonnier2.png"

);
  if (!surf_joueur2) {
    printf("Erreur chargement joueur: %s\n", IMG_GetError());
    exit(1);
  }
  SDL_Texture *texture_joueur2 =
      SDL_CreateTextureFromSurface(renderer, surf_joueur2);
  SDL_FreeSurface(surf_joueur2);

  SDL_Surface *surf_gardien = IMG_Load("./assets/images/gardien.png"

);
  if (!surf_joueur2) {
    printf("Erreur chargement joueur: %s\n", IMG_GetError());
    exit(1);
  }
  SDL_Texture *texture_gardien =
      SDL_CreateTextureFromSurface(renderer, surf_gardien);
  SDL_FreeSurface(surf_gardien);

  width = largeur2;
  height = hauteur2;
  SDL_SetWindowSize(window, largeur2, hauteur2);

  if (TTF_Init() == -1) {
    fprintf(stderr, "Erreur SDL_ttf : %s\n", TTF_GetError());
    IMG_Quit();
    SDL_Quit();
    return 1;
  }

  TTF_Font *font = TTF_OpenFont("./assets/fonts/police.ttf"

, 24);
  if (!font) {
    fprintf(stderr, "Erreur police\n");
    return 1;
  }

  SDL_Texture *menu_texture = load_texture(renderer, "./assets/images/menu.png"

);
  SDL_Texture *key_texture = load_texture(renderer, "./assets/images/key.png"

);
  SDL_Texture *iconeSonON = load_texture(renderer, "./assets/images/sonOn.png"

);
  SDL_Texture *iconeSonOFF = load_texture(renderer, "./assets/images/sonOff.png"

);
  SDL_Texture *iconeInfo = load_texture(renderer, "./assets/images/info.png"

);
  SDL_Texture *exit = load_texture(renderer, "./assets/images/exit.png"

);
  SDL_Texture *next = load_texture(renderer, "./assets/images/next.png"

);
  SDL_Texture *back = load_texture(renderer, "./assets/images/back.png"

);
  SDL_Texture *iconezoom = load_texture(renderer, "./assets/images/zoom.png"

);
  SDL_Texture *iconedezoom = load_texture(renderer, "./assets/images/dezoom.png"

);
  SDL_Texture *finL = load_texture(renderer, "./assets/images/lose.png"

);
  SDL_Texture *finW = load_texture(renderer, "./assets/images/victory.png"

);

  SDL_Texture *Infos[5];
  for (int i = 0; i < 5; i++) {
    char p[32];
    sprintf(p, "./assets/images/info%d.png"

, i + 1);
    Infos[i] = load_texture(renderer, p);
  }

  if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
    printf("Erreur SDL_mixer : %s\n", Mix_GetError());
    return 1;
  }

  Mix_Music *musiqueFond = Mix_LoadMUS("./assets/sounds/missionImp.mp3"

);
  if (!musiqueFond) {
    fprintf(stderr, "Erreur musique\n");
    return 1;
  }
  Mix_PlayMusic(musiqueFond, -1);

  joueur joueurs[2];
  initialiser_joueurs(joueurs);

  garde gardiens[2];

  cle tab_cles[nb_cles];
  initier_cle(tab_cles, coor);

  bool sonActive = true;
  int etat = 0;
  Uint32 startTime = SDL_GetTicks();

  SDL_Event event;
  int running = 1;
  int x, y;

  int avant = 0;

  file F;
  int origine = 0;
  int destination = tab_cles[0].n;
  cle cle_dist = tab_cles[0];
  algo_destination_connu(labyrinthe, origine, destination, &F);

  /************************************************************** */
  file gardien1;


  int origine1 = 19;
  int destination1 = 405;
  DFS_a(labyrinthe, origine1, destination1, &gardien1);
  /************************************************************** */
  file gardien2;


  int origine2 = 380;
  int destination2 = 405;

  DFS_a(labyrinthe, origine2, destination2, &gardien2);
  /************************************************************** */

  int compteur_mouvements_IA = 0;

  while (running) {
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT)
        running = 0;

      if (event.type == SDL_MOUSEBUTTONDOWN) {
        x = event.button.x;
        y = event.button.y;

        SDL_Rect boutonSon = {width - 90, 10, 80, 80};
        SDL_Rect boutonInfo = {width - 180, 10, 80, 80};

        if (x >= boutonSon.x && x <= boutonSon.x + boutonSon.w &&
            y >= boutonSon.y && y <= boutonSon.y + boutonSon.h) {
          sonActive = !sonActive;
          Mix_VolumeMusic(sonActive ? MIX_MAX_VOLUME : 0);
        } else if (x >= boutonInfo.x && x <= boutonInfo.x + boutonInfo.w &&
                   y >= boutonInfo.y && y <= boutonInfo.y + boutonInfo.h) {
          avant = mode;
          mode = -1;
        }

        if (mode == -1) {
          int w_im, h_im;
          SDL_QueryTexture(Infos[etat], NULL, NULL, &w_im, &h_im);
          int boutonX = (width - w_im / 2) / 2;
          int boutonY = (height - h_im / 2) / 2;

          SDL_Rect nextb = {boutonX + w_im / 2 - 70, boutonY + h_im / 4 - 35,
                            70, 70};
          SDL_Rect exitb = {boutonX + w_im / 2 - 70, boutonY, 70, 70};
          SDL_Rect backb = {boutonX, boutonY + h_im / 4 - 35, 70, 70};

          if (etat < 4 && x >= nextb.x && x <= nextb.x + nextb.w &&
              y >= nextb.y && y <= nextb.y + nextb.h)
            etat++;
          else if (x >= exitb.x && x <= exitb.x + exitb.w && y >= exitb.y &&
                   y <= exitb.y + exitb.h)
            mode = avant;
          else if (etat > 0 && x >= backb.x && x <= backb.x + backb.w &&
                   y >= backb.y && y <= backb.y + backb.h)
            etat--;
        }

        if (mode == 0) {
          int buttonWidth = width / 4;
          int buttonHeight = height / 10;
          int buttonX = width / 2 - buttonWidth / 2;
          int buttonY = height / 2 - buttonHeight / 2;

          if (x >= buttonX && x <= buttonX + buttonWidth && y >= buttonY &&
              y <= buttonY + buttonHeight)
            mode = 1;
        }
      }

      if (event.type == SDL_WINDOWEVENT &&
          event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
        SDL_GetWindowSize(window, &width, &height);
      }


      if (mode == 1) {
        if (event.type == SDL_KEYDOWN) {
          int murs_case = murs[joueurs[0].y][joueurs[0].x];
          if (event.key.keysym.sym == SDLK_UP && !(murs_case & 1) &&
              joueurs[0].y > 0)
            joueurs[0].y--;
          if (event.key.keysym.sym == SDLK_DOWN && !(murs_case & 4) &&
              joueurs[0].y < N - 1)
            joueurs[0].y++;
          if (event.key.keysym.sym == SDLK_LEFT && !(murs_case & 8) &&
              joueurs[0].x > 0)
            joueurs[0].x--;
          if (event.key.keysym.sym == SDLK_RIGHT && !(murs_case & 2) &&
              joueurs[0].x < N - 1)
            joueurs[0].x++;
        }
      }
    }

    
    if (mode == 0) {
      afficherIntroduction(renderer, width, height, largeur1, hauteur1,
                           background, startButton);
      afficherBoutons(renderer, width, iconeSonON, sonActive, iconeSonOFF,
                      iconeInfo);
    } else if (mode == -1) {
      if (avant == 0) {
        afficherIntroduction(renderer, width, height, largeur1, hauteur1,
                             background, startButton);
      } else {
        SDL_RenderCopy(renderer, background2, NULL, NULL);
      }
      afficherBoutons(renderer, width, iconeSonON, sonActive, iconeSonOFF,
                      iconeInfo);
      afficherInfos(renderer, width, height, etat, Infos, exit, next, back);
    } else if (mode == 2) {
      SDL_RenderClear(renderer);
      SDL_RenderCopy(renderer, finW, NULL, NULL); 
    } else if (mode == 3) {
      SDL_RenderClear(renderer);
      SDL_RenderCopy(renderer, finL, NULL, NULL); 
    } else {
      SDL_RenderClear(renderer);


      verifier_cles_recuperees(&joueurs[0], tab_cles);
      verifier_coll_garde(&joueurs[0], gardiens, tab_cles);
      verifier_cles_recuperees(&joueurs[1], tab_cles);

      if (verifier_victoire(&joueurs[0])) {
        mode = 2; 
      }
      if (verifier_victoire(&joueurs[1])) {
        mode = 3;
      }
      SDL_RenderCopy(renderer, background2, NULL, NULL);
      afficher_labyrinthe_textures(renderer, murs_affichage, murs, tileset,
                                   width, height, grille, porte);
      afficherJeu(renderer, width, height, startTime, menu_texture, joueurs,
                  font, key_texture, tab_cles);
      afficherBoutons(renderer, width, iconeSonON, sonActive, iconeSonOFF,
                      iconeInfo);
      afficherBoutonsZoom(renderer, iconezoom, iconedezoom);

      afficher_joueur(renderer, texture_joueur1, joueurs[0].x, joueurs[0].y,
                      width, height);

      if (compteur_mouvements_IA >= 20) {
        move_gardiens(renderer, &gardiens[0], texture_gardien, &gardien1, width,
                      height);
        move_gardiens(renderer, &gardiens[1], texture_gardien, &gardien2, width,
                      height);
        jouer_parcours(renderer, &joueurs[1], texture_joueur2, &F, width,
                       height, &cle_dist, tab_cles, labyrinthe, gardiens);
        compteur_mouvements_IA = 0;
      } else {
        compteur_mouvements_IA++;
      }
      afficher_gardes(renderer, texture_gardien, gardiens[0], width, height);
      afficher_gardes(renderer, texture_gardien, gardiens[1], width, height);
      afficher_joueur(renderer, texture_joueur2, joueurs[1].x, joueurs[1].y,
                      width, height);
    }

    SDL_RenderPresent(renderer);
    SDL_Delay(16);
  }

  for (int i = 0; i < 5; i++)
    SDL_DestroyTexture(Infos[i]);
  SDL_DestroyTexture(background);
  SDL_DestroyTexture(startButton);
  SDL_DestroyTexture(menu_texture);
  SDL_DestroyTexture(key_texture);
  SDL_DestroyTexture(iconeSonON);
  SDL_DestroyTexture(iconeSonOFF);
  SDL_DestroyTexture(iconeInfo);
  SDL_DestroyTexture(exit);
  SDL_DestroyTexture(next);
  SDL_DestroyTexture(tileset);
  SDL_DestroyTexture(back);
  Mix_FreeMusic(musiqueFond);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  TTF_CloseFont(font);
  Mix_CloseAudio();
  IMG_Quit();
  TTF_Quit();
  SDL_Quit();
  return 0;
}