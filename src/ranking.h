#ifndef RANKING_H
#define RANKING_H

#define RANKING_MAX 50
#define NOME_MAX 16

typedef struct {
    char nome[NOME_MAX];
    int tamanho;
    int movimentos;
} Registro;

typedef struct {
    Registro itens[RANKING_MAX];
    int quantidade;
} Ranking;

void ranking_carregar(Ranking *ranking, const char *caminho);
int ranking_salvar(const Ranking *ranking, const char *caminho);
void ranking_adicionar(Ranking *ranking, const char *nome, int tamanho, int movimentos);
int ranking_buscar(const Ranking *ranking, const char *nome);

#endif