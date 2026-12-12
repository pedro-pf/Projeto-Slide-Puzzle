#ifndef DRAW_H
#define DRAW_H

#include "raylib.h"
#include "board.h"

<<<<<<< HEAD
=======
extern Sound som;

>>>>>>> 9f0d20d (Efeitos sonoros adicionados)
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