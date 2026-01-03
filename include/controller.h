#ifndef CONTROLLER_H
#define CONTROLLER_H
#include <stdbool.h>

// Commandes abstraites du jeu
typedef enum {
    CMD_NONE,
    CMD_LEFT,
    CMD_RIGHT,
    CMD_SHOOT,
    CMD_PAUSE,
    CMD_QUIT
} GameCommand;
GameCommand controller_get_input(bool is_sdl);

#endif
