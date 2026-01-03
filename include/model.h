#ifndef MODEL_H
#define MODEL_H

#include <stdbool.h>
#include "controller.h" // GameCommand

// Constantes logiques (indépendantes des pixels ou du terminal)
#define WORLD_WIDTH 80
#define WORLD_HEIGHT 24
#define MAX_INVADERS 55
#define MAX_PROJECTILES 10

// =====================
// Types de base
// =====================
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
    float speed_y;      // peut servir si tu veux des vitesses différentes
    bool active;
    bool from_player;
} Projectile;

// =====================
// État global du jeu
// =====================
typedef enum {
    GAME_RUNNING,
    GAME_PAUSED,
    GAME_OVER,
    GAME_VICTORY
} GameStatus;

typedef struct {
    Player player;
    Invader invaders[MAX_INVADERS];
    Projectile projectiles[MAX_PROJECTILES];

    int invader_dir;     // 1 = droite, -1 = gauche
    int level;           // niveau courant (1,2,3,...)
    GameStatus status;   // running / paused / over / victory
} GameState;

// =====================
// API du modèle (aucune dépendance aux vues)
// =====================
void model_init(GameState *state);

/**
 * Met à jour la logique du jeu.
 * dt = temps écoulé en secondes depuis la dernière frame (ex: 0.016f)
 */
void model_update(GameState *state, float dt);

void model_handle_command(GameState *state, GameCommand cmd);

#endif
