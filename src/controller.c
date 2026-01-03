#include "controller.h"
#include "view_ncurses.h"
#include "view_sdl.h"

#include <ncurses.h>   // pour getch(), KEY_LEFT, KEY_RIGHT

GameCommand controller_get_input(bool is_sdl) {
    if (is_sdl) {
        return view_sdl_poll_input();
    } else {
        // Partie ncurses (input terminal)
        int ch = getch();
        switch (ch) {
            case KEY_LEFT:  return CMD_LEFT;
            case KEY_RIGHT: return CMD_RIGHT;
            case 'P':       
            case 'p':       return CMD_PAUSE;
            case ' ':       return CMD_SHOOT;
            case 'q':
            case 'Q':       return CMD_QUIT;
            default:        return CMD_NONE;
        }
    }
}

