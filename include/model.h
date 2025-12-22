#ifndef GAME_MODEL_H
#define GAME_MODEL_H

#include <stdbool.h>
#include "controller.h" // Pour GameCommand

// Constantes logiques (indépendantes des pixels ou du terminal)
#define WORLD_WIDTH 80
#define WORLD_HEIGHT 24
#define MAX_INVADERS 55
#define MAX_PROJECTILES 10

// Entités du jeu
typedef struct {
    float x, y;
} Position;

typedef struct {
    Position pos;
    int lives;
    int score;
} Player;

typedef struct {
    Position pos;
    bool active;
} Invader;

typedef struct {
    Position pos;
    float speed_y;
    bool active;
    bool from_player;
} Projectile;

// État Global (Le Modèle)
typedef struct {
    Player player;
    Invader invaders[MAX_INVADERS];
    Projectile projectiles[MAX_PROJECTILES];
    int invader_dir; // 1 pour droite, -1 pour gauche
    bool is_running;
} GameState;

// Fonctions API du Modèle
void model_init(GameState *state);
void model_update(GameState *state, float delta_time);
void model_handle_command(GameState *state, enum GameCommand cmd);

#endif
