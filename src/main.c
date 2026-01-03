#define _XOPEN_SOURCE 700

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#include "model.h"
#include "controller.h"
#include "view_ncurses.h"
#include "view_sdl.h"

static bool has_arg(int argc, char **argv, const char *opt) {
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], opt) == 0) return true;
    }
    return false;
}

static float timespec_diff_sec(struct timespec a, struct timespec b) {
    long sec  = b.tv_sec  - a.tv_sec;
    long nsec = b.tv_nsec - a.tv_nsec;
    return (float)sec + (float)nsec / 1e9f;
}

int main(int argc, char **argv) {
    bool use_sdl = has_arg(argc, argv, "--sdl");
    bool use_ncurses = !use_sdl;

    if (has_arg(argc, argv, "--ncurses")) {
        use_ncurses = true;
        use_sdl = false;
    }

    srand((unsigned)time(NULL));

    GameState state;
    model_init(&state);

    if (use_sdl) {
        if (!view_sdl_init()) {
            fprintf(stderr, "Erreur: initialisation SDL échouée. Retour au mode ncurses.\n");
            use_sdl = false;
            use_ncurses = true;
        }
    }
    if (use_ncurses) {
        view_ncurses_init();
    }

    struct timespec prev, now;
    clock_gettime(CLOCK_MONOTONIC, &prev);

    const struct timespec frame_ts = { .tv_sec = 0, .tv_nsec = 16 * 1000 * 1000 };

    while (state.status != GAME_OVER && state.status != GAME_VICTORY) {

        clock_gettime(CLOCK_MONOTONIC, &now);
        float dt = timespec_diff_sec(prev, now);
        prev = now;
        if (dt < 0.0f) dt = 0.0f;
        if (dt > 0.05f) dt = 0.05f;

        // ✅ ICI c'est controller_get_input
        GameCommand cmd = controller_get_input(use_sdl);

        // ✅ AJOUT : si PAUSE, n'importe quelle action (sauf QUIT) reprend
        if (state.status == GAME_PAUSED) {
            if (cmd != CMD_NONE && cmd != CMD_QUIT) {
                cmd = CMD_PAUSE;   // toggle pause => reprend
            }
        }

        model_handle_command(&state, cmd);
        model_update(&state, dt);

        if (use_sdl) view_sdl_render(&state);
        else         view_ncurses_render(&state);

        nanosleep(&frame_ts, NULL);
    }

    if (use_sdl) view_sdl_show_end(&state);
    else         view_ncurses_show_end(&state);

    if (use_sdl)     view_sdl_cleanup();
    if (use_ncurses) view_ncurses_cleanup();

    return 0;
}
