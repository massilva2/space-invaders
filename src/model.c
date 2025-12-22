#include "game_model.h"

// Initialisation des données
void model_init(GameState *state) {
    state->player.pos.x = WORLD_WIDTH / 2;
    state->player.pos.y = WORLD_HEIGHT - 2;
    state->player.lives = 3;
    state->player.score = 0;
    state->invader_dir = 1;
    state->is_running = true;

    // Placer les envahisseurs en grille
    for (int i = 0; i < MAX_INVADERS; i++) {
        state->invaders[i].pos.x = (i % 11) * 5 + 10;
        state->invaders[i].pos.y = (i / 11) * 2 + 2;
        state->invaders[i].active = true;
    }

    for (int i = 0; i < MAX_PROJECTILES; i++) state->projectiles[i].active = false;
}

// Gestion des mouvements via le contrôleur
void model_handle_command(GameState *state, enum GameCommand cmd) {
    switch (cmd) {
        case MOVE_LEFT:
            if (state->player.pos.x > 0) state->player.pos.x--;
            break;
        case MOVE_RIGHT:
            if (state->player.pos.x < WORLD_WIDTH - 1) state->player.pos.x++;
            break;
        case SHOOT:
            // Créer un projectile si un emplacement est libre
            for (int i = 0; i < MAX_PROJECTILES; i++) {
                if (!state->projectiles[i].active) {
                    state->projectiles[i].pos = state->player.pos;
                    state->projectiles[i].speed_y = -0.5f; // Monte vers le haut
                    state->projectiles[i].active = true;
                    state->projectiles[i].from_player = true;
                    break;
                }
            }
            break;
        case QUIT:
            state->is_running = false;
            break;
        default: break;
    }
}

// Mise à jour automatique (mouvement des ennemis et collisions)
void model_update(GameState *state, float delta_time) {
    // 1. Mouvement des projectiles
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (state->projectiles[i].active) {
            state->projectiles[i].pos.y += state->projectiles[i].speed_y;
            if (state->projectiles[i].pos.y < 0 || state->projectiles[i].pos.y > WORLD_HEIGHT)
                state->projectiles[i].active = false;
        }
    }

    // 2. Mouvement des ennemis (simplifié)
    bool change_side = false;
    for (int i = 0; i < MAX_INVADERS; i++) {
        if (state->invaders[i].active) {
            state->invaders[i].pos.x += state->invader_dir * 0.1f;
            if (state->invaders[i].pos.x >= WORLD_WIDTH - 2 || state->invaders[i].pos.x <= 1)
                change_side = true;
        }
    }

    if (change_side) {
        state->invader_dir *= -1;
        for (int i = 0; i < MAX_INVADERS; i++) state->invaders[i].pos.y += 1;
    }

    // 3. Détection des collisions (Projectile <-> Ennemi)
    for (int p = 0; p < MAX_PROJECTILES; p++) {
        if (state->projectiles[p].active && state->projectiles[p].from_player) {
            for (int e = 0; e < MAX_INVADERS; e++) {
                if (state->invaders[e].active) {
                    // Collision simple par proximité
                    if ((int)state->projectiles[p].pos.x == (int)state->invaders[e].pos.x &&
                        (int)state->projectiles[p].pos.y == (int)state->invaders[e].pos.y) {
                        state->invaders[e].active = false;
                        state->projectiles[p].active = false;
                        state->player.score += 10;
                    }
                }
            }
        }
    }
}
