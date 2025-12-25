#include <stdio.h>
#include <string.h>
#include <unistd.h> // Pour usleep
#include "model.h"
#include "view_ncurses.h"
#include "controller.h"

int main(int argc, char *argv[]) {
    bool use_sdl = false;
    if(argc < 1) return 0;
    if (strcmp(argv[1], "--sdl") == 0) {
        use_sdl = true;
    } else if (strcmp(argv[1], "--ncurses") == 0) {
        use_sdl = false;
    }
    GameState game;
    model_init(&game);
    // Initialisation
    if (!use_sdl) {
        view_ncurses_init();
    }else{
       printf("Mode SDL demandé (non implémenté pour l'instant).\n");
       return 0; 
    }

    // Boucle de jeu (Game Loop)
    while (game.is_running) {
        // 1. Entrées
        GameCommand cmd = controller_get_input(use_sdl);
        if (cmd == CMD_QUIT) {
        game.is_running = false;
        // On peut mettre un flag spécial ou juste quitter direct
        view_ncurses_cleanup();
        return 0; // On sort du programme immédiatement sans montrer l'écran de fin
        }
        model_handle_command(&game, cmd);

        // 2. Logique (delta_time simplifié à 0.05s)
        model_update(&game);

        // 3. Affichage
        if (!use_sdl) {
            view_ncurses_render(&game);
        }

        usleep(50000); // 50ms pour environ 20 FPS
    }

    // Nettoyage
    if (!use_sdl) {
        view_ncurses_show_end(&game);
        view_ncurses_cleanup();
    }
   
    printf("Partie terminée ! Score final : %d\n", game.player.score);
    return 0;
}
