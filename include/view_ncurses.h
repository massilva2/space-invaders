#ifndef VIEW_NCURSES_H
#define VIEW_NCURSES_H

#include "model.h"

void view_ncurses_init();
void view_ncurses_render(GameState *state);
void view_ncurses_show_end(GameState *state);
void view_ncurses_cleanup();

#endif
