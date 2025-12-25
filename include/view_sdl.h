
/* Massilv : jai changé ca :
 Vue SDL : init / input / rendu / cleanup
   - Ne contient PAS de logique de jeu
   - Lit uniquement GameState pour afficher
*/
#ifndef VIEW_SDL_H
#define VIEW_SDL_H

#include "model.h"
#include "controller.h"
#include <stdbool.h>

bool view_sdl_init(void);
GameCommand view_sdl_poll_input(void);
void view_sdl_render(GameState *state);
void view_sdl_show_end(GameState *state);
void view_sdl_cleanup(void);

#endif

