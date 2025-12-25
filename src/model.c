#include <stdlib.h> // Pour rand()
#include "model.h"
// Initialisation des données
void model_init(GameState *state) {
    // Joueur
    state->player.pos.x = WORLD_WIDTH / 2;
    state->player.pos.y = WORLD_HEIGHT - 2;
    state->player.lives = 3;
    state->player.score = 0;

    // Direction des envahisseurs et état du jeu
    state->invader_dir = 1;
    state->is_running = true;

    // Placer les envahisseurs en grille
    for (int i = 0; i < MAX_INVADERS; i++) {
        state->invaders[i].pos.x = (i % 11) * 5 + 10;
        state->invaders[i].pos.y = (i / 11) * 2 + 2;
        state->invaders[i].active = true;
    }

    // Projectiles inactifs
    for (int i = 0; i < MAX_PROJECTILES; i++)
        state->projectiles[i].active = false;
}

// Gestion des commandes du joueur
void model_handle_command(GameState *state, GameCommand cmd) {
    switch (cmd) {
        case CMD_LEFT:
            if (state->player.pos.x > 0) state->player.pos.x--;
            break;
        case CMD_RIGHT:
            if (state->player.pos.x < WORLD_WIDTH - 1) state->player.pos.x++;
            break;
        case CMD_SHOOT:
            for (int i = 0; i < MAX_PROJECTILES; i++) {
                if (!state->projectiles[i].active) {
                    state->projectiles[i].pos = state->player.pos;
                    state->projectiles[i].speed_y = -0.5f; // vers le haut
                    state->projectiles[i].active = true;
                    state->projectiles[i].from_player = true;
                    break;
                }
            }
            break;
        case CMD_QUIT:
            state->is_running = false;
            break;
        default: break;
    }
}

void model_update(GameState *state) {
    if (!state->is_running) return;
    // --- 1. MOUVEMENT DES ENNEMIS ---
    bool touch_edge = false;
    for (int i = 0; i < MAX_INVADERS; i++) {
        if (state->invaders[i].active) {
            // Déplacement horizontal
            state->invaders[i].pos.x += state->invader_dir * 0.2f;

            // Vérifier si un ennemi touche le bord
            if (state->invaders[i].pos.x >= WORLD_WIDTH - 2 || state->invaders[i].pos.x <= 1) {
                touch_edge = true;
            }

            // CONDITION DE DÉFAITE : Si un ennemi atteint le joueur (Invasion)
            if ((int)state->invaders[i].pos.y >= (int)state->player.pos.y) {
                state->player.lives = 0;
                state->is_running = false;
            }
        }
    }

    // Si un bord est touché, on descend et on change de direction
    if (touch_edge) {
        state->invader_dir *= -1;
        for (int i = 0; i < MAX_INVADERS; i++) {
            if (state->invaders[i].active) {
                state->invaders[i].pos.y += 1.0f;
            }
        }
    }

    if (rand() % 100 < 20) { 
    
    // 2. Choisir un ennemi au hasard
    int i = rand() % MAX_INVADERS;
    if (state->invaders[i].active) {
        bool can_shoot = true;
        
        // 3. VÉRIFICATION : Est-ce qu'il y a un autre ennemi devant lui ?
        // On cherche si un ennemi vivant a le même X mais un Y plus grand (plus bas)
        for (int j = 0; j < MAX_INVADERS; j++) {
            if (state->invaders[j].active && i != j) {
                if ((int)state->invaders[j].pos.x == (int)state->invaders[i].pos.x &&
                    state->invaders[j].pos.y > state->invaders[i].pos.y) {
                    can_shoot = false; // Quelqu'un bloque le tir
                    break;
                }
            }
        }

        // 4. Si l'ennemi est libre, il tire
        if (can_shoot) {
            for (int k = 0; k < MAX_PROJECTILES; k++) {
                if (!state->projectiles[k].active) {
                    state->projectiles[k].pos.x = state->invaders[i].pos.x;
                    state->projectiles[k].pos.y = state->invaders[i].pos.y + 1;
                    state->projectiles[k].active = true;
                    state->projectiles[k].from_player = false; // Tir ENNEMI
                    break;
                }
            }
        }
    }
    }

    // --- 3. MOUVEMENT ET COLLISIONS DES PROJECTILES ---
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (state->projectiles[i].active) {
            // Déplacement
            if (state->projectiles[i].from_player) {
                state->projectiles[i].pos.y -= 1.0f; // Monte
            } else {
                state->projectiles[i].pos.y += 0.5f; // Descend
            }

            // Sortie d'écran
            if (state->projectiles[i].pos.y < 0 || state->projectiles[i].pos.y > WORLD_HEIGHT) {
                state->projectiles[i].active = false;
                continue;
            }

            // A. COLLISION : TIR JOUEUR -> ENNEMI
            if (state->projectiles[i].from_player) {
                for (int j = 0; j < MAX_INVADERS; j++) {
                    if (state->invaders[j].active) {
                        if ((int)state->projectiles[i].pos.x == (int)state->invaders[j].pos.x &&
                            (int)state->projectiles[i].pos.y == (int)state->invaders[j].pos.y) {
                            state->invaders[j].active = false;
                            state->projectiles[i].active = false;
                            state->player.score += 10;
                            break;
                        }
                    }
                }
            } 
            // B. COLLISION : TIR ENNEMI -> JOUEUR (Diminue les vies)
            else {
                if ((int)state->projectiles[i].pos.x == (int)state->player.pos.x &&
                    (int)state->projectiles[i].pos.y == (int)state->player.pos.y) {
                    state->projectiles[i].active = false;
                    state->player.lives--; // RÉDUCTION DES VIES
                    if (state->player.lives <= 0) {
                        state->is_running = false;
                    }
                }
            }
        }
    }

    // --- 4. VÉRIFICATION VICTOIRE (Plus d'ennemis) ---
    int count = 0;
    for (int i = 0; i < MAX_INVADERS; i++) {
        if (state->invaders[i].active) count++;
    }
    if (count == 0) state->is_running = false;
}
