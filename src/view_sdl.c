#include "view_sdl.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>

static SDL_Window *gWindow = NULL;
static SDL_Renderer *gRenderer = NULL;
static int gWinW = 960;
static int gWinH = 540;

static void world_to_screen(float wx, float wy, float *sx, float *sy) {
    *sx = wx * ((float)gWinW / (float)WORLD_WIDTH);
    *sy = wy * ((float)gWinH / (float)WORLD_HEIGHT);
}

bool view_sdl_init(void) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return false;
    }

    int imgFlags = IMG_INIT_PNG;
    if ((IMG_Init(imgFlags) & imgFlags) != imgFlags) {
        fprintf(stderr, "IMG_Init warning: %s\n", IMG_GetError());
        // OK: on peut dessiner sans images
    }

    gWindow = SDL_CreateWindow("Space Invaders (SDL2)",
                               SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                               gWinW, gWinH,
                               SDL_WINDOW_RESIZABLE);
    if (!gWindow) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        IMG_Quit();
        SDL_Quit();
        return false;
    }

    gRenderer = SDL_CreateRenderer(gWindow, -1, SDL_RENDERER_ACCELERATED);
    if (!gRenderer) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(gWindow);
        gWindow = NULL;
        IMG_Quit();
        SDL_Quit();
        return false;
    }

    return true;
}

GameCommand view_sdl_poll_input(void) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT) return CMD_QUIT;

        if (e.type == SDL_KEYDOWN) {
            SDL_Keycode k = e.key.keysym.sym;
            if (k == SDLK_LEFT)   return CMD_LEFT;
            if (k == SDLK_RIGHT)  return CMD_RIGHT;
            if (k == SDLK_SPACE)  return CMD_SHOOT;
            if (k == SDLK_ESCAPE) return CMD_QUIT;
        }
    }
    return CMD_NONE;
}

static void fill_rect_world(float wx, float wy, float ww, float wh) {
    float x, y;
    world_to_screen(wx, wy, &x, &y);

    float w = ww * ((float)gWinW / (float)WORLD_WIDTH);
    float h = wh * ((float)gWinH / (float)WORLD_HEIGHT);

    SDL_FRect r = { x, y, w, h };
    SDL_RenderFillRectF(gRenderer, &r);
}

void view_sdl_render(GameState *state) {
    if (!gWindow || !gRenderer) return;

    SDL_GetWindowSize(gWindow, &gWinW, &gWinH);

    SDL_SetRenderDrawColor(gRenderer, 0, 0, 0, 255);
    SDL_RenderClear(gRenderer);

    // Joueur (vert)
    SDL_SetRenderDrawColor(gRenderer, 0, 255, 0, 255);
    fill_rect_world(state->player.pos.x - 1.0f, state->player.pos.y, 2.0f, 1.0f);

    // Envahisseurs (blanc)
    SDL_SetRenderDrawColor(gRenderer, 255, 255, 255, 255);
    for (int i = 0; i < MAX_INVADERS; i++) {
        if (!state->invaders[i].active) continue;
        fill_rect_world(state->invaders[i].pos.x - 1.0f, state->invaders[i].pos.y, 2.0f, 1.0f);
    }

    // Projectiles (rouge joueur / jaune ennemi)
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (!state->projectiles[i].active) continue;

        if (state->projectiles[i].from_player)
            SDL_SetRenderDrawColor(gRenderer, 255, 0, 0, 255);
        else
            SDL_SetRenderDrawColor(gRenderer, 255, 200, 0, 255);

        fill_rect_world(state->projectiles[i].pos.x, state->projectiles[i].pos.y, 0.3f, 0.8f);
    }

    SDL_RenderPresent(gRenderer);
}

void view_sdl_show_end(GameState *state) {
    (void)state; // optionnel
}

void view_sdl_cleanup(void) {
    if (gRenderer) { SDL_DestroyRenderer(gRenderer); gRenderer = NULL; }
    if (gWindow) { SDL_DestroyWindow(gWindow); gWindow = NULL; }
    IMG_Quit();
    SDL_Quit();
}
