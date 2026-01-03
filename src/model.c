#include <stdlib.h>
#include <math.h>
#include "model.h"

static int count_alive_invaders(const GameState *s) {
    int alive = 0;
    for (int i = 0; i < MAX_INVADERS; i++) {
        if (s->invaders[i].active) alive++;
    }
    return alive;
}

static void deactivate_all_projectiles(GameState *s) {
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        s->projectiles[i].active = false;
    }
}

static void spawn_wave(GameState *s) {
    // Grille 11 x 5 = 55 invaders
    for (int i = 0; i < MAX_INVADERS; i++) {
        s->invaders[i].pos.x = (i % 11) * 5 + 10;
        s->invaders[i].pos.y = (i / 11) * 2 + 2;
        s->invaders[i].active = true;
    }
    s->invader_dir = 1;
    deactivate_all_projectiles(s);
}

void model_init(GameState *state) {
    // Joueur
    state->player.pos.x = WORLD_WIDTH / 2.0f;
    state->player.pos.y = WORLD_HEIGHT - 2.0f;
    state->player.lives = 3;
    state->player.score = 0;

    // Etat global
    state->level = 1;
    state->status = GAME_RUNNING;

    spawn_wave(state);
}

void model_handle_command(GameState *state, GameCommand cmd) {
    if (!state) return;

    switch (cmd) {
        case CMD_LEFT:
            if (state->status == GAME_RUNNING) {
                if (state->player.pos.x > 0) state->player.pos.x -= 1.0f;
            }
            break;

        case CMD_RIGHT:
            if (state->status == GAME_RUNNING) {
                if (state->player.pos.x < WORLD_WIDTH - 1) state->player.pos.x += 1.0f;
            }
            break;

        case CMD_SHOOT:
            if (state->status == GAME_RUNNING) {
                // un tir joueur
                for (int i = 0; i < MAX_PROJECTILES; i++) {
                    if (!state->projectiles[i].active) {
                        state->projectiles[i].pos.x = state->player.pos.x;
                        state->projectiles[i].pos.y = state->player.pos.y - 1.0f;
                        state->projectiles[i].speed_y = -20.0f; // unités/sec
                        state->projectiles[i].active = true;
                        state->projectiles[i].from_player = true;
                        break;
                    }
                }
            }
            break;

        case CMD_PAUSE:
            if (state->status == GAME_RUNNING) state->status = GAME_PAUSED;
            else if (state->status == GAME_PAUSED) state->status = GAME_RUNNING;
            break;

        case CMD_QUIT:
            state->status = GAME_OVER;
            break;

        default:
            break;
    }
}


void model_update(GameState *state, float dt) {
    if (!state) return;

    // Ne pas mettre à jour si le jeu est en pause
    if (state->status == GAME_PAUSED) return;

    // clamp dt (sécurité)
    if (dt < 0.0f) dt = 0.0f;
    if (dt > 0.05f) dt = 0.05f;

    // ---- 1) Déplacement des envahisseurs + accélération
    int alive = count_alive_invaders(state);
    if (alive <= 0) {
        state->status = GAME_VICTORY;
        return;
    }

    // Accélération : plus il reste peu d'ennemis, plus ça va vite
    float ratio = 1.0f - ((float)alive / (float)MAX_INVADERS); // 0 -> 1
    float inv_speed = 6.0f + 12.0f * ratio + 1.5f * (float)(state->level - 1); // unités/sec

    bool touch_edge = false;
    for (int i = 0; i < MAX_INVADERS; i++) {
        if (!state->invaders[i].active) continue;

        state->invaders[i].pos.x += (float)state->invader_dir * inv_speed * dt;

        if (state->invaders[i].pos.x >= (WORLD_WIDTH - 2) || state->invaders[i].pos.x <= 1) {
            touch_edge = true;
        }

        // Défaite si un ennemi atteint la ligne du joueur
        if ((int)state->invaders[i].pos.y >= (int)state->player.pos.y) {
            state->status = GAME_OVER;
            return;
        }
    }

    if (touch_edge) {
        state->invader_dir *= -1;
        for (int i = 0; i < MAX_INVADERS; i++) {
            if (state->invaders[i].active) state->invaders[i].pos.y += 1.0f;
        }
    }

    // ---- 2) Tirs ennemis (probabilité dépend un peu du niveau)
    int shoot_chance = 4 + state->level; // %
    if ((rand() % 100) < shoot_chance) {
        int i = rand() % MAX_INVADERS;
        if (state->invaders[i].active) {
            bool can_shoot = true;
            // pas d'ennemi vivant sous lui sur la même colonne
            for (int j = 0; j < MAX_INVADERS; j++) {
                if (!state->invaders[j].active || j == i) continue;
                if ((int)state->invaders[j].pos.x == (int)state->invaders[i].pos.x &&
                    state->invaders[j].pos.y > state->invaders[i].pos.y) {
                    can_shoot = false;
                    break;
                }
            }

            if (can_shoot) {
                for (int k = 0; k < MAX_PROJECTILES; k++) {
                    if (!state->projectiles[k].active) {
                        state->projectiles[k].pos.x = state->invaders[i].pos.x;
                        state->projectiles[k].pos.y = state->invaders[i].pos.y + 1.0f;
                        state->projectiles[k].speed_y = +14.0f + 2.0f * (float)(state->level - 1);
                        state->projectiles[k].active = true;
                        state->projectiles[k].from_player = false;
                        break;
                    }
                }
            }
        }
    }

    // ---- 3) Projectiles : mouvement + collisions
    for (int p = 0; p < MAX_PROJECTILES; p++) {
        if (!state->projectiles[p].active) continue;

        state->projectiles[p].pos.y += state->projectiles[p].speed_y * dt;

        // sort écran
        if (state->projectiles[p].pos.y < 0 || state->projectiles[p].pos.y > WORLD_HEIGHT) {
            state->projectiles[p].active = false;
            continue;
        }

        // collision projectile joueur -> ennemi
        if (state->projectiles[p].from_player) {
            for (int i = 0; i < MAX_INVADERS; i++) {
                if (!state->invaders[i].active) continue;

                if ((int)state->projectiles[p].pos.x == (int)state->invaders[i].pos.x &&
                    (int)state->projectiles[p].pos.y == (int)state->invaders[i].pos.y) {
                    state->invaders[i].active = false;
                    state->projectiles[p].active = false;
                    state->player.score += 10;
                    break;
                }
            }
        } else {
            // collision projectile ennemi -> joueur
            if ((int)state->projectiles[p].pos.x == (int)state->player.pos.x &&
                (int)state->projectiles[p].pos.y == (int)state->player.pos.y) {
                state->projectiles[p].active = false;
                state->player.lives -= 1;
                if (state->player.lives <= 0) {
                    state->status = GAME_OVER;
                    return;
                }
            }
        }
    }

    // victoire si plus d'ennemis
    if (count_alive_invaders(state) == 0) {
        state->status = GAME_VICTORY;
        return;
    }
}
