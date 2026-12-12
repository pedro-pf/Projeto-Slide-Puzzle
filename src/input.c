#include <stddef.h>
#include <string.h>
#include "raylib.h"
#include "input.h"
#include "draw.h"

#define ARQUIVO_SAVE "save.bin"

static int digitando_nome = 0;
static int mostrando_ranking = 0;


extern Sound som;


int input_is_typing_name(void)
{
    return digitando_nome;
}

int input_show_ranking(void)
{
    return mostrando_ranking;
}

static void input_nome(Game *game)
{
    char nome[NOME_MAX];

    strcpy(nome, game_get_name(game));
    int tamanho = (int)strlen(nome);

    int caractere = GetCharPressed();

    while (caractere > 0) {
        if (caractere >= 32 && caractere <= 125 && tamanho < NOME_MAX - 1) {
            nome[tamanho] = (char)caractere;
            tamanho++;
            nome[tamanho] = '\0';
        }

        caractere = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && tamanho > 0)
        nome[tamanho - 1] = '\0';

    game_set_name(game, nome);

    if (IsKeyPressed(KEY_ENTER) && nome[0] != '\0')
        digitando_nome = 0;
}

static void input_mouse(Game *game, Rectangle area)
{
    if (!IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        return;

    Vector2 mouse = GetMousePosition();

    if (!CheckCollisionPointRec(mouse, area))
        return;

    int lado = game_get_size(game);

    int coluna = (int)((mouse.x - area.x) / (area.width / lado));
    int linha = (int)((mouse.y - area.y) / (area.height / lado));

    game_move(game, linha, coluna);
}

static void input_trocar_tamanho(Game *game, int tamanho)
{
    if (game_set_size(game, tamanho))
        game_start(game);
}

void input_update(Game *game, Rectangle area_tabuleiro)
{
    if (game == NULL)
        return;



    if (IsKeyPressed(KEY_UP)){
    if (IsKeyPressed(KEY_UP)){


    if (IsKeyPressed(KEY_UP)){


    if (digitando_nome) {
        input_nome(game);
        return;
    }

    if (IsKeyPressed(KEY_UP))

    if (IsKeyPressed(KEY_UP)){

        game_move_direction(game, 0);
        PlaySound(som);
    }
    if (IsKeyPressed(KEY_DOWN)){
        game_move_direction(game, 1);
        PlaySound(som);
    }
    if (IsKeyPressed(KEY_LEFT)){
        game_move_direction(game, 2);
        PlaySound(som);
    }
    if (IsKeyPressed(KEY_RIGHT)){
        game_move_direction(game, 3);

        PlaySound(som);
    }

    input_mouse(game, area_tabuleiro);

        PlaySound(som);

    input_mouse(game, area_tabuleiro);

        PlaySound(som);
    }

    input_mouse(game, area_tabuleiro);


        PlaySound(som);
    }


    input_mouse(game, area_tabuleiro);

    if (IsKeyPressed(KEY_R))
        game_restart(game);


    if (IsKeyPressed(KEY_R)) 
            game_restart(game);

    if (IsKeyPressed(KEY_THREE))
        input_trocar_tamanho(game, 3);

    if (IsKeyPressed(KEY_FOUR))
        input_trocar_tamanho(game, 4);

    if (IsKeyPressed(KEY_FIVE))
        input_trocar_tamanho(game, 5);

    if (IsKeyPressed(KEY_S))
        game_save(game, ARQUIVO_SAVE);

    if (IsKeyPressed(KEY_L))
        game_load(game, ARQUIVO_SAVE);

    if (IsKeyPressed(KEY_N)) {
        while (GetCharPressed() > 0)
            ;                          /* descarta o "n" que acabou de ser digitado */

        game_set_name(game, "");
        digitando_nome = 1;
    }

    if (IsKeyPressed(KEY_TAB))
        mostrando_ranking = !mostrando_ranking;

    if (IsKeyPressed(KEY_F11))
        ToggleFullscreen();
}
}