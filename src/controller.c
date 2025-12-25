#include "controller.h"
#include <ncurses.h>

GameCommand controller_get_input(bool is_sdl) {
    if (is_sdl) {
        // TODO: Partie de Massilva avec SDL_PollEvent
        return CMD_NONE;
    } else {
        // Partie d'Imane avec ncurses
        int ch = getch();
        switch (ch) {
            case KEY_LEFT:  return CMD_LEFT;
            case KEY_RIGHT: return CMD_RIGHT;
            case ' ':       return CMD_SHOOT;
            case 'q':       return CMD_QUIT;
            default:        return CMD_NONE;
        }
    }
}
