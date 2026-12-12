#include <stdio.h>
#include <string.h>
#include "ranking.h"

void ranking_carregar(Ranking *ranking, const char *caminho)
{
    ranking->quantidade = 0;

    FILE *arquivo = fopen(caminho, "rb");

    if (arquivo == NULL)
        return;

    int quantidade = 0;

    if (fread(&quantidade, sizeof(int), 1, arquivo) != 1 ||
        quantidade < 0 || quantidade > RANKING_MAX) {
        fclose(arquivo);
        return;
    }

    int lidos = (int)fread(ranking->itens, sizeof(Registro), quantidade, arquivo);

    ranking->quantidade = lidos;

    fclose(arquivo);
}

int ranking_salvar(const Ranking *ranking, const char *caminho)
{
    FILE *arquivo = fopen(caminho, "wb");

    if (arquivo == NULL)
        return 0;

    fwrite(&ranking->quantidade, sizeof(int), 1, arquivo);
    fwrite(ranking->itens, sizeof(Registro), ranking->quantidade, arquivo);

    fclose(arquivo);

    return 1;
}

static int registro_vem_antes(const Registro *a, const Registro *b)
{
    if (a->tamanho != b->tamanho)
        return a->tamanho < b->tamanho;

    return a->movimentos < b->movimentos;
}

void ranking_adicionar(Ranking *ranking, const char *nome, int tamanho, int movimentos)
{
    Registro novo;

    strncpy(novo.nome, nome, NOME_MAX - 1);
    novo.nome[NOME_MAX - 1] = '\0';
    novo.tamanho = tamanho;
    novo.movimentos = movimentos;

    int posicao;

    if (ranking->quantidade < RANKING_MAX) {
        posicao = ranking->quantidade;
        ranking->quantidade++;
    } else {
        /* cheio: só entra se for melhor que o último */
        if (!registro_vem_antes(&novo, &ranking->itens[RANKING_MAX - 1]))
            return;

        posicao = RANKING_MAX - 1;
    }

    ranking->itens[posicao] = novo;

    while (posicao > 0 &&
           registro_vem_antes(&ranking->itens[posicao], &ranking->itens[posicao - 1])) {
        Registro temporario = ranking->itens[posicao];
        ranking->itens[posicao] = ranking->itens[posicao - 1];
        ranking->itens[posicao - 1] = temporario;
        posicao--;
    }
}

int ranking_buscar(const Ranking *ranking, const char *nome)
{
    for (int i = 0; i < ranking->quantidade; i++) {
        if (strcmp(ranking->itens[i].nome, nome) == 0)
            return i;
    }

    return -1;
}