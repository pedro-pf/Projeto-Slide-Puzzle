#include "game.h"
#include "ranking.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define EMBARALHAMENTO_PADRAO 100
#define ARQUIVO_RANKING "ranking.bin"

Game *game_create(int tamanho)
{
    if (tamanho < 2)
        return NULL;

    Game *game = malloc(sizeof(Game));

    if (game == NULL)
        return NULL;

    game->board = board_create(tamanho);

    if (game->board == NULL) {
        free(game);
        return NULL;
    }

    game->tamanho = tamanho;
    game->movimentos = 0;
    game->venceu = 0;
    game->iniciado = 0;

    strcpy(game->nome, "Jogador");
    ranking_carregar(&game->ranking, ARQUIVO_RANKING);

    board_initialize(game->board);

    return game;
}

void game_destroy(Game *game)
{
    if (game == NULL)
        return;

    board_destroy(game->board);
    free(game);
}

void game_start(Game *game)
{
    if (game == NULL)
        return;

    board_initialize(game->board);
    board_shuffle(game->board, EMBARALHAMENTO_PADRAO);

    game->movimentos = 0;
    game->venceu = 0;
    game->iniciado = 1;
}

void game_restart(Game *game)
{
    game_start(game);
}

int game_move(Game *game, int linha, int coluna)
{
    if (game == NULL || game->iniciado == 0 || game->venceu == 1)
        return 0;

    int moveu = board_move(game->board, linha, coluna);

    if (moveu) {
        game->movimentos++;

        if (board_is_solved(game->board)) {
            game->venceu = 1;

            ranking_adicionar(&game->ranking, game->nome,
                              game->tamanho, game->movimentos);
            ranking_salvar(&game->ranking, ARQUIVO_RANKING);
        }
    }

    return moveu;
}

static int game_find_empty(Game *game)
{
    int quantidade_celulas = game->board->tamanho * game->board->tamanho;

    for (int i = 0; i < quantidade_celulas; i++) {
        if (game->board->tabuleiro[i] == 0)
            return i;
    }

    return -1;
}

int game_move_direction(Game *game, int direcao)
{
    if (game == NULL || game->iniciado == 0 || game->venceu == 1)
        return 0;

    int tamanho = game->board->tamanho;
    int indice_vazio = game_find_empty(game);

    if (indice_vazio == -1)
        return 0;

    int linha_vazio = indice_vazio / tamanho;
    int coluna_vazio = indice_vazio % tamanho;

    int linha_peca = linha_vazio;
    int coluna_peca = coluna_vazio;

    switch (direcao) {
        case 0:
            linha_peca--;
            break;

        case 1:
            linha_peca++;
            break;

        case 2:
            coluna_peca--;
            break;

        case 3:
            coluna_peca++;
            break;

        default:
            return 0;
    }

    return game_move(game, linha_peca, coluna_peca);
}

int game_is_won(Game *game)
{
    if (game == NULL)
        return 0;
    return game->venceu;
}

int game_is_started(Game *game)
{
    if (game == NULL)
        return 0;

    return game->iniciado;
}

int game_get_moves(Game *game)
{
    if (game == NULL)
        return 0;

    return game->movimentos;
}

int game_get_size(Game *game)
{
    if (game == NULL)
        return 0;

    return game->tamanho;
}

int game_set_size(Game *game, int tamanho)
{
    if (game == NULL || tamanho < 2)
        return 0;

    Board *novo_board = board_create(tamanho);

    if (novo_board == NULL)
        return 0;

    board_initialize(novo_board);

    Board *board_anterior = game->board;

    game->board = novo_board;
    game->tamanho = tamanho;
    game->movimentos = 0;
    game->venceu = 0;
    game->iniciado = 0;

    board_destroy(board_anterior);

    return 1;
}

Board *game_get_board(Game *game)
{
    if (game == NULL)
        return NULL;

    return game->board;
}

void game_set_name(Game *game, const char *nome)
{
    if (game == NULL || nome == NULL)
        return;

    strncpy(game->nome, nome, NOME_MAX - 1);
    game->nome[NOME_MAX - 1] = '\0';
}

const char *game_get_name(Game *game)
{
    if (game == NULL)
        return "";

    return game->nome;
}

const Ranking *game_get_ranking(Game *game)
{
    if (game == NULL)
        return NULL;

    return &game->ranking;
}

int game_search_player(Game *game, const char *nome)
{
    if (game == NULL)
        return -1;

    return ranking_buscar(&game->ranking, nome);
}

int game_save(Game *game, const char *caminho)
{
    if (game == NULL || game->iniciado == 0)
        return 0;

    FILE *arquivo = fopen(caminho, "wb");

    if (arquivo == NULL)
        return 0;

    int quantidade = game->tamanho * game->tamanho;

    fwrite(&game->tamanho, sizeof(int), 1, arquivo);
    fwrite(&game->movimentos, sizeof(int), 1, arquivo);
    fwrite(&game->venceu, sizeof(int), 1, arquivo);
    fwrite(game->board->tabuleiro, sizeof(int), quantidade, arquivo);

    fclose(arquivo);

    return 1;
}

int game_load(Game *game, const char *caminho)
{
    if (game == NULL)
        return 0;

    FILE *arquivo = fopen(caminho, "rb");

    if (arquivo == NULL)
        return 0;

    int tamanho, movimentos, venceu;

    if (fread(&tamanho, sizeof(int), 1, arquivo) != 1 ||
        fread(&movimentos, sizeof(int), 1, arquivo) != 1 ||
        fread(&venceu, sizeof(int), 1, arquivo) != 1 ||
        tamanho < 2 || tamanho > 10) {
        fclose(arquivo);
        return 0;
    }

    int quantidade = tamanho * tamanho;
    int *lido = malloc(quantidade * sizeof(int));

    if (lido == NULL) {
        fclose(arquivo);
        return 0;
    }

    int ok = (int)fread(lido, sizeof(int), quantidade, arquivo) == quantidade;

    fclose(arquivo);

    /* valida: precisa ser uma permutação de 0..quantidade-1 */
    if (ok) {
        int *visto = calloc(quantidade, sizeof(int));

        if (visto == NULL) {
            ok = 0;
        } else {
            for (int i = 0; i < quantidade && ok; i++) {
                if (lido[i] < 0 || lido[i] >= quantidade || visto[lido[i]])
                    ok = 0;
                else
                    visto[lido[i]] = 1;
            }
            free(visto);
        }
    }

    if (ok && game_set_size(game, tamanho)) {
        memcpy(game->board->tabuleiro, lido, quantidade * sizeof(int));
        game->movimentos = movimentos;
        game->venceu = venceu;
        game->iniciado = 1;
    } else {
        ok = 0;
    }

    free(lido);

    return ok;
}