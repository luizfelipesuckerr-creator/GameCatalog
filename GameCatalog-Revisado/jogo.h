
#ifndef JOGO_H
#define JOGO_H

#define TAM_TEXTO 100
#define CAPACIDADE_MAXIMA 100

typedef struct {
    int codigo;
    char titulo[TAM_TEXTO];
    char desenvolvedora[TAM_TEXTO];
    float preco;
    float horasJogadas;
} Jogo;

typedef struct {
    /* Cada posicao aponta para um jogo alocado ou vale NULL. */
    Jogo *itens[CAPACIDADE_MAXIMA];
    int quantidade;
} Catalogo;

int inicializarCatalogo(Catalogo *catalogo);
void liberarCatalogo(Catalogo *catalogo);

int cadastrarJogo(Catalogo *catalogo);
void listarJogos(const Catalogo *catalogo);
void buscarJogo(const Catalogo *catalogo);
void gerarRelatorios(const Catalogo *catalogo);

int carregarDados(Catalogo *catalogo);
int salvarDados(const Catalogo *catalogo);

#endif
