#ifndef DRAW_H
#define DRAW_H

#include "raylib.h"
#include "board.h"

extern Sound som;

void draw_background(Texture2D mesa, Color cor_fundo);
#include "game.c"
#include "game.h"
#include "board.c"

void draw_puzzle(
    Texture2D imagem,
    const Board *tabuleiro,
    Rectangle area
);



#endif