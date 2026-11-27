
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

#include "jogo.h"

static int lerOpcao(int *opcao) {
    char entrada[50];
    char *fim;

    printf("\nEscolha uma opcao: ");

    if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
        return 0;
    }

    errno = 0;
    long valor = strtol(entrada, &fim, 10);

    while (*fim == ' ' || *fim == '\t' ||
           *fim == '\n' || *fim == '\r') {
        fim++;
    }

    if (entrada[0] == '\n' || entrada[0] == '\0' ||
        *fim != '\0' || errno != 0 ||
        valor < 1 || valor > 5) {
        printf("Opcao invalida. Escolha de 1 a 5.\n");
        return -1;
    }

    *opcao = (int)valor;
    return 1;
}

int main(void) {
    Catalogo catalogo;

    if (!inicializarCatalogo(&catalogo)) {
        printf("Erro: nao foi possivel inicializar o catalogo.\n");
        return EXIT_FAILURE;
    }

    if (!carregarDados(&catalogo)) {
        printf("Nao foi possivel carregar todos os dados.\n");
        liberarCatalogo(&catalogo);
        return EXIT_FAILURE;
    }

    printf("========================================\n");
    printf("             GAME CATALOG\n");
    printf("========================================\n");
    printf("Jogos carregados: %d\n", catalogo.quantidade);

    int executando = 1;

    while (executando) {
        printf("\n=============== MENU ===================\n");
        printf("1 - Cadastrar jogo\n");
        printf("2 - Listar todos os jogos\n");
        printf("3 - Buscar jogo por codigo\n");
        printf("4 - Relatorios e estatisticas\n");
        printf("5 - Salvar e sair\n");
        printf("========================================\n");

        int opcao;
        int resultado = lerOpcao(&opcao);

        if (resultado == 0) {
            printf("\nEntrada encerrada. Tentando salvar os dados...\n");

            if (salvarDados(&catalogo)) {
                executando = 0;
            } else {
                printf("Nao foi possivel salvar. Tente novamente.\n");
            }

            continue;
        }

        if (resultado < 0) {
            continue;
        }

        switch (opcao) {
            case 1:
                cadastrarJogo(&catalogo);
                break;

            case 2:
                listarJogos(&catalogo);
                break;

            case 3:
                buscarJogo(&catalogo);
                break;

            case 4:
                gerarRelatorios(&catalogo);
                break;

            case 5:
                if (salvarDados(&catalogo)) {
                    printf("Encerrando o GameCatalog...\n");
                    executando = 0;
                } else {
                    printf("O programa continuara aberto "
                           "para voce tentar salvar novamente.\n");
                }
                break;

            default:
                printf("Opcao invalida.\n");
                break;
        }
    }

    liberarCatalogo(&catalogo);

    printf("Memoria liberada. Ate mais!\n");

    return EXIT_SUCCESS;
}
