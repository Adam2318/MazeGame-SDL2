#include "affichage_menus.h"
#include "../logic/gestion_cles.h"



void afficher_menu(SDL_Renderer *renderer, SDL_Texture *texture, int width,
                   int height) {
  SDL_Rect rect = {width * 0.03, height * 0.2, width * 0.2, height * 0.7};
  SDL_RenderCopy(renderer, texture, NULL, &rect);
}

void afficher_compteur(SDL_Renderer *renderer, TTF_Font *font, int secondes,
                       int width, int height) {
  SDL_Color gold = {94.12, 76.47, 0, 255};
  char buffer[20];
  snprintf(buffer, sizeof(buffer), "%d s", secondes);
  SDL_Surface *surf = TTF_RenderText_Blended(font, buffer, gold);
  SDL_Texture *tex = SDL_CreateTextureFromSurface(renderer, surf);
  SDL_Rect dst = {(width * 0.15), (height * 0.68), surf->w, surf->h};
  SDL_RenderCopy(renderer, tex, NULL, &dst);
  SDL_FreeSurface(surf);
  SDL_DestroyTexture(tex);
}

void afficher_scores_joueurs(SDL_Renderer *renderer, TTF_Font *font,
                             joueur *tab_joueurs, int width, int height) {
  SDL_Color gold = {94.12, 76.47, 0, 255};
  for (int i = 0; i < 2; i++) {
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "  %d", tab_joueurs[i].score);

    SDL_Surface *surf = TTF_RenderText_Blended(font, buffer, gold);
    SDL_Texture *tex = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_Rect dst = {(width * 0.17), (height * 0.5 + i * 85), surf->w, surf->h};
    SDL_RenderCopy(renderer, tex, NULL, &dst);
    SDL_FreeSurface(surf);
    SDL_DestroyTexture(tex);
  }
}

void afficherBoutons(SDL_Renderer *renderer, int width,
                     SDL_Texture *iconeSonON, bool sonActive,
                     SDL_Texture *iconeSonOFF, SDL_Texture *iconeInfo) {
  SDL_Rect boutonSon = {width - 90, 10, 80, 80};
  SDL_RenderCopy(renderer, sonActive ? iconeSonON : iconeSonOFF, NULL,
                 &boutonSon);
  SDL_Rect boutonInfo = {width - 180, 10, 80, 80};
  SDL_RenderCopy(renderer, iconeInfo, NULL, &boutonInfo);
}


void afficherBoutonsZoom(SDL_Renderer *renderer,
                     SDL_Texture *iconezoom,
                     SDL_Texture *iconedezoom) {
  SDL_Rect boutonzoom = {10, 10, 80, 80};
  SDL_RenderCopy(renderer, iconezoom, NULL,
                 &boutonzoom);

  SDL_Rect boutondezoom = {100, 10, 80, 80};
  SDL_RenderCopy(renderer, iconedezoom, NULL, &boutondezoom);
}


void afficherIntroduction(SDL_Renderer *renderer, int width, int height, int dx,
                          int dy, SDL_Texture *background,
                          SDL_Texture *startButton) {
  SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
  SDL_RenderClear(renderer);

  if (background) {
    SDL_RenderCopy(renderer, background, NULL, NULL);
  }

  int buttonWidth = dx / 2;
  int buttonHeight = dy / 2;
  int buttonX = width / 2 - buttonWidth / 2;
  int buttonY = height / 2 - buttonHeight / 2;

  SDL_Rect startRect = {buttonX, buttonY, buttonWidth, buttonHeight};
  if (startButton) {
    SDL_RenderCopy(renderer, startButton, NULL, &startRect);
  }
}

void afficherInfos(SDL_Renderer *renderer, int width, int height, int etat,
                   SDL_Texture *infos[5], SDL_Texture *exit, SDL_Texture *next,
                   SDL_Texture *back) {
  int h_im, w_im;
  SDL_QueryTexture(infos[etat], NULL, NULL, &w_im, &h_im);
  int y = (height - h_im / 2) / 2;
  int x = (width - w_im / 2) / 2;
  SDL_Rect info = {x, y, w_im / 2, h_im / 2};
  SDL_RenderCopy(renderer, infos[etat], NULL, &info);

  if (etat < 4) {
    SDL_Rect nextb = {x + w_im / 2 - 70, y + h_im / 4 - 35, 70, 70};
    SDL_RenderCopy(renderer, next, NULL, &nextb);
  }

  SDL_Rect exitb = {x + w_im / 2 - 70, y, 70, 70};
  SDL_RenderCopy(renderer, exit, NULL, &exitb);

  if (etat > 0) {
    SDL_Rect backb = {x, y + h_im / 4 - 35, 70, 70};
    SDL_RenderCopy(renderer, back, NULL, &backb);
  }
}


void afficherJeu(SDL_Renderer *renderer, int width, int height,
                 Uint32 startTime, SDL_Texture *menu_texture,
                 joueur tab_joueurs[2], TTF_Font *font,
                 SDL_Texture *texture_key , cle *cles) {
  SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
  int elapsed = (SDL_GetTicks() - startTime) / 1000;
  afficher_cle(renderer, texture_key, width, height, cles);
  afficher_menu(renderer, menu_texture, width, height);
  afficher_compteur(renderer, font, elapsed, width, height);
  afficher_scores_joueurs(renderer, font, tab_joueurs, width, height);
}


SDL_Texture *load_texture(SDL_Renderer *renderer, const char *path) {
  SDL_Surface *surf = IMG_Load(path);
  if (!surf) {
    fprintf(stderr, "Erreur IMG_Load %s : %s\n", path, IMG_GetError());
    exit(1);
  }
  SDL_Texture *tex = SDL_CreateTextureFromSurface(renderer, surf);
  SDL_FreeSurface(surf);
  if (!tex) {
    fprintf(stderr, "Erreur SDL_CreateTextureFromSurface %s : %s\n", path,
            SDL_GetError());
    exit(1);
  }
  return tex;
}

void afficherFin(SDL_Renderer *renderer, SDL_Texture *finL, SDL_Texture *finW, int p, SDL_Texture *backButton) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);


    if(!p) {
        if(finL) {
          SDL_RenderCopy(renderer, finL, NULL, NULL);
        }

    }
    else {
        if(finW) {
          SDL_RenderCopy(renderer, finW, NULL, NULL);
        }
    }

    SDL_Rect backrect = {10, 10, 80, 80};
    if(backButton) {
        SDL_RenderCopy(renderer, backButton, NULL, &backrect);
    }

    SDL_RenderPresent(renderer);

    
}