#ifndef INPUT_H
#define INPUT_H

#include "raylib.h"
#include "game.h"

void input_update(Game *game, Rectangle area_tabuleiro);
int input_is_typing_name(void);
int input_show_ranking(void);

#endif