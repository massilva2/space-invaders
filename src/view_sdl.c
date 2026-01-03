#include "view_sdl.h"

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <stdio.h>
#include <stdbool.h>

#include "model.h"
#include "controller.h"

#define WINDOW_WIDTH  800
#define WINDOW_HEIGHT 600

static SDL_Window   *gWindow   = NULL;
static SDL_Renderer *gRenderer = NULL;

static SDL_Texture *tex_player  = NULL;
static SDL_Texture *tex_invader = NULL;

static float scale_x(void) {
    float s = (float)WINDOW_WIDTH / (float)WORLD_WIDTH;
    return (s < 1.0f) ? 1.0f : s;
}

static float scale_y(void) {
    float s = (float)WINDOW_HEIGHT / (float)WORLD_HEIGHT;
    return (s < 1.0f) ? 1.0f : s;
}

static SDL_Texture* load_texture_or_null(const char *path) {
    SDL_Texture *t = IMG_LoadTexture(gRenderer, path);
    if (!t) {
        fprintf(stderr, "IMG_LoadTexture failed for '%s': %s\n", path, SDL_GetError());
    }
    return t;
}

bool view_sdl_init(void) {
    /* init */
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "x11");

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return false;
    }

    gWindow = SDL_CreateWindow("Space Invaders", WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    if (!gWindow) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return false;
    }

    gRenderer = SDL_CreateRenderer(gWindow, NULL);
    if (!gRenderer) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(gWindow);
        gWindow = NULL;
        SDL_Quit();
        return false;
    }

    /* Charger les sprites (facultatif: si absent => fallback rectangles) */
    tex_player  = load_texture_or_null("assets/player.png");
    tex_invader = load_texture_or_null("assets/invader.png");

    return true;
}

GameCommand view_sdl_poll_input(void) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_EVENT_QUIT) return CMD_QUIT;

        if (e.type == SDL_EVENT_KEY_DOWN) {
            SDL_Keycode k = e.key.key;
            if (k == SDLK_LEFT)   return CMD_LEFT;
            if (k == SDLK_RIGHT)  return CMD_RIGHT;
            if (k == SDLK_SPACE)  return CMD_SHOOT;
            if (k == SDLK_P ) return CMD_PAUSE;
            
            if (k == SDLK_ESCAPE) return CMD_QUIT;
            if (k == SDLK_Q)      return CMD_QUIT;
        }
    }
    return CMD_NONE;
}

static void draw_tex_or_rect(SDL_Texture *tex, const SDL_FRect *dst,
                            Uint8 r, Uint8 g, Uint8 b) {
    if (tex) {
        SDL_RenderTexture(gRenderer, tex, NULL, dst);
    } else {
        SDL_SetRenderDrawColor(gRenderer, r, g, b, 255);
        SDL_RenderFillRect(gRenderer, dst);
    }
}

void view_sdl_render(GameState *state) {
    if (!state || !gRenderer) return;

    const float sx = scale_x();
    const float sy = scale_y();

    SDL_SetRenderDrawColor(gRenderer, 0, 0, 0, 255); // Couleur d'arrière-plan (noir)
    SDL_RenderClear(gRenderer);

    // Si le jeu est en pause, afficher "PAUSE"
    if (state->status == GAME_PAUSED) {
        // Afficher le fond rectangulaire pour "PAUSE"
        SDL_SetRenderDrawColor(gRenderer, 0, 0, 0, 150);  // Gris semi-transparent
        SDL_FRect pauseRect = {
            (WINDOW_WIDTH / 2) - 100,  // x
            (WINDOW_HEIGHT / 2) - 50,  // y
            200,                       // largeur
            100                        // hauteur
        };
        SDL_RenderFillRect(gRenderer, &pauseRect);  // Remplir le rectangle

        // Afficher le texte "PAUSE" dans une couleur contrastée (blanc)
        SDL_SetRenderDrawColor(gRenderer, 255, 255, 255, 255); // Blanc pour le texte

        //  alors utilisons un rectangle pour simuler le texte
        SDL_FRect pauseText = { 
            (WINDOW_WIDTH / 2) - 50, 
            (WINDOW_HEIGHT / 2) - 30, 
            100, 
            20 
        };

        SDL_RenderFillRect(gRenderer, &pauseText);  // Remplir le rectangle pour simuler du texte (place-holder)
    } 
    else {
        // Dessiner les éléments du jeu quand ce n'est pas en pause
        // Dessiner le VAISSEAU (Player)
        SDL_FRect player = { state->player.pos.x * sx, state->player.pos.y * sy, sx, sy };
        draw_tex_or_rect(tex_player, &player, 0, 255, 0);  // Dessiner le vaisseau

        // Dessiner les ENNEMIS (Invaders)
        for (int i = 0; i < MAX_INVADERS; i++) {
            if (state->invaders[i].active) {
                SDL_FRect inv = { state->invaders[i].pos.x * sx, state->invaders[i].pos.y * sy, sx, sy };
                draw_tex_or_rect(tex_invader, &inv, 255, 255, 255);  // Dessiner l'envahisseur
            }
        }

        // Dessiner les PROJECTILES
        for (int i = 0; i < MAX_PROJECTILES; i++) {
            if (state->projectiles[i].active) {
                SDL_FRect proj = { state->projectiles[i].pos.x * sx, state->projectiles[i].pos.y * sy, (sx / 4.0f < 1.0f) ? 1.0f : (sx / 4.0f), sy };
                SDL_SetRenderDrawColor(gRenderer, state->projectiles[i].from_player ? 255 : 255, state->projectiles[i].from_player ? 0 : 255, 0, 255);  // Rouge pour les tirs du joueur, jaune pour les ennemis
                SDL_RenderFillRect(gRenderer, &proj);
            }
        }
    }

    // Afficher le score et les vies dans la barre en haut
    char title[128];
    if (state->status == GAME_RUNNING) {
        snprintf(title, sizeof(title), "Score: %d | Lives: %d", state->player.score, state->player.lives);
    } else {
        snprintf(title, sizeof(title), "Game Over | Final score: %d", state->player.score);
    }
    SDL_SetWindowTitle(gWindow, title);  // Mettre à jour la fenêtre avec le score et les vies

    SDL_RenderPresent(gRenderer);  // Appliquer les changements
}

void view_sdl_show_end(GameState *state) {
    if (!state || !gRenderer) return;

    const char *result = (state->player.lives > 0) ? "VICTORY" : "GAME OVER";
    char title[160];
    snprintf(title, sizeof(title), "%s | Final score: %d | Press ESC/Q or close window",
             result, state->player.score);
    SDL_SetWindowTitle(gWindow, title);

    SDL_SetRenderDrawColor(gRenderer, 0, 0, 0, 255);
    SDL_RenderClear(gRenderer);
    SDL_RenderPresent(gRenderer);

    bool waiting = true;
    while (waiting) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) waiting = false;
            if (e.type == SDL_EVENT_KEY_DOWN) {
                SDL_Keycode k = e.key.key;
                if (k == SDLK_ESCAPE || k == SDLK_Q) waiting = false;
            }
        }
        SDL_Delay(16);
    }
}

void view_sdl_cleanup(void) {
    if (tex_player)  { SDL_DestroyTexture(tex_player);  tex_player = NULL; }
    if (tex_invader) { SDL_DestroyTexture(tex_invader); tex_invader = NULL; }

    if (gRenderer) { SDL_DestroyRenderer(gRenderer); gRenderer = NULL; }
    if (gWindow)   { SDL_DestroyWindow(gWindow);     gWindow = NULL; }

    SDL_Quit();
}
