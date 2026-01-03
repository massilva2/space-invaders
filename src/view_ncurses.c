#include <ncurses.h>
#include "model.h"      // Assure-toi que le nom correspond à ton fichier .h
#include "view_ncurses.h"

void view_ncurses_init() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    nodelay(stdscr, TRUE);
}

void view_ncurses_render(GameState *state) {
    erase(); // Nettoie l'écran avant de redessiner

    if (state->status == GAME_PAUSED) {
        // Afficher "PAUSE" au centre de l'écran
        mvprintw(WORLD_HEIGHT / 2, WORLD_WIDTH / 2 - 5, "PAUSE");
        mvprintw(WORLD_HEIGHT / 2 + 1, WORLD_WIDTH / 2 - 14, "Appuyez sur P pour reprendre.");
        refresh(); // Appliquer les changements à l'écran
        getch(); // Attendre que l'utilisateur appuie sur une touche pour reprendre
        return; // Sortir de la fonction sans redessiner le reste du jeu
    } else {
        // 1. Dessiner le VAISSEAU (Player)
        mvaddch((int)state->player.pos.y, (int)state->player.pos.x, 'A');

        // 2. Dessiner les ENNEMIS (Invaders)
        for (int i = 0; i < MAX_INVADERS; i++) {
            if (state->invaders[i].active) {
                mvaddch((int)state->invaders[i].pos.y, (int)state->invaders[i].pos.x, '@');
            }
        }

        // 3. Dessiner les PROJECTILES
        for (int i = 0; i < MAX_PROJECTILES; i++) {
            if (state->projectiles[i].active) {
                mvaddch((int)state->projectiles[i].pos.y, (int)state->projectiles[i].pos.x, '|');
            }
        }

        // 4. Afficher le Score et les Vies
        mvprintw(0, 0, "Score: %d | Vies: %d", state->player.score, state->player.lives);
    }

    refresh(); // Appliquer les changements à l'écran
}



void view_ncurses_cleanup() {
    endwin();
}

void view_ncurses_show_end(GameState *state) {
    clear();
    int count = 0;
    for (int i = 0; i < MAX_INVADERS; i++) {
        if (state->invaders[i].active) count++;
    }
    // On n'affiche "YOU WIN" que si TOUS les ennemis sont morts
    if (count == 0 && state->player.lives > 0) {
        mvprintw(WORLD_HEIGHT / 2, WORLD_WIDTH / 2 - 4, "Vous avez gagné!");
    } else {
        mvprintw(WORLD_HEIGHT / 2, WORLD_WIDTH / 2 - 5, "Jeu terminé");
    }
    // mvprintw(WORLD_HEIGHT / 2,
    //          WORLD_WIDTH / 2 - 6,
    //          state->player.lives <= 0 ? "Jeu terminé" : "Vous avez gagné!");

    mvprintw(WORLD_HEIGHT / 2 + 2,
             WORLD_WIDTH / 2 - 10,
             "Score final: %d", state->player.score);

    mvprintw(WORLD_HEIGHT / 2 + 4,
             WORLD_WIDTH / 2 - 12,
             "Appuyez sur n'importe quelle touche...");
    refresh();

    nodelay(stdscr, FALSE);
    getch();
}
