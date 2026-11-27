
#include "jogo.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define ARQUIVO_DADOS "dados.txt"
#define TAM_LINHA 512

static int lerLinha(const char *mensagem, char *destino, size_t tamanho) {
    printf("%s", mensagem);

    if (fgets(destino, (int)tamanho, stdin) == NULL) {
        return 0;
    }

    size_t comprimento = strlen(destino);

    if (comprimento > 0 && destino[comprimento - 1] == '\n') {
        destino[comprimento - 1] = '\0';
    } else {
        int caractere;
        while ((caractere = getchar()) != '\n' &&
               caractere != EOF) {
        }
    }

    return 1;
}

static int lerInteiro(const char *mensagem, int *valor) {
    char linha[100];
    char *fim;

    while (1) {
        if (!lerLinha(mensagem, linha, sizeof(linha))) {
            return 0;
        }

        errno = 0;
        long numero = strtol(linha, &fim, 10);

        while (*fim == ' ' || *fim == '\t') {
            fim++;
        }

        if (linha[0] != '\0' && *fim == '\0' &&
            errno == 0 && numero >= 0 && numero <= 2147483647L) {
            *valor = (int)numero;
            return 1;
        }

        printf("Valor invalido. Digite um numero inteiro valido.\n");
    }
}

static int lerFloat(const char *mensagem, float *valor) {
    char linha[100];
    char *fim;

    while (1) {
        if (!lerLinha(mensagem, linha, sizeof(linha))) {
            return 0;
        }

        /* Aceita virgula ou ponto como separador decimal. */
        for (size_t i = 0; linha[i] != '\0'; i++) {
            if (linha[i] == ',') {
                linha[i] = '.';
            }
        }

        errno = 0;
        float numero = strtof(linha, &fim);

        while (*fim == ' ' || *fim == '\t') {
            fim++;
        }

        if (linha[0] != '\0' && *fim == '\0' &&
            errno == 0 && numero >= 0.0f &&
            numero <= 100000000.0f) {
            *valor = numero;
            return 1;
        }

        printf("Valor invalido. Digite um numero nao negativo.\n");
    }
}

static int codigoExiste(const Catalogo *catalogo, int codigo) {
    for (int i = 0; i < CAPACIDADE_MAXIMA; i++) {
        if (catalogo->itens[i] != NULL &&
            catalogo->itens[i]->codigo == codigo) {
            return 1;
        }
    }

    return 0;
}

static int adicionarRegistro(Catalogo *catalogo, const Jogo *origem) {
    if (catalogo->quantidade >= CAPACIDADE_MAXIMA) {
        printf("Erro: o catalogo atingiu o limite de %d jogos.\n",
               CAPACIDADE_MAXIMA);
        return 0;
    }

    Jogo *novo = malloc(sizeof(Jogo));

    if (novo == NULL) {
        printf("Erro: memoria insuficiente para cadastrar o jogo.\n");
        return 0;
    }

    *novo = *origem;
    for (int i = 0; i < CAPACIDADE_MAXIMA; i++) {
        if (catalogo->itens[i] == NULL) {
            catalogo->itens[i] = novo;
            catalogo->quantidade++;
            return 1;
        }
    }

    /* A quantidade e o vetor devem estar consistentes; esta linha e defesa. */
    free(novo);
    return 0;
}

int inicializarCatalogo(Catalogo *catalogo) {
    for (int i = 0; i < CAPACIDADE_MAXIMA; i++) {
        catalogo->itens[i] = NULL;
    }

    catalogo->quantidade = 0;
    return 1;
}

void liberarCatalogo(Catalogo *catalogo) {
    for (int i = 0; i < CAPACIDADE_MAXIMA; i++) {
        if (catalogo->itens[i] != NULL) {
            free(catalogo->itens[i]);
            catalogo->itens[i] = NULL;
        }
    }

    catalogo->quantidade = 0;
}

int cadastrarJogo(Catalogo *catalogo) {
    Jogo novo;

    printf("\n========== CADASTRAR JOGO ==========\n");

    if (!lerInteiro("Codigo: ", &novo.codigo)) {
        return 0;
    }

    if (novo.codigo <= 0) {
        printf("O codigo deve ser maior que zero.\n");
        return 0;
    }

    if (codigoExiste(catalogo, novo.codigo)) {
        printf("Ja existe um jogo com esse codigo.\n");
        return 0;
    }

    if (!lerLinha("Titulo: ", novo.titulo, sizeof(novo.titulo)) ||
        !lerLinha("Desenvolvedora: ", novo.desenvolvedora,
                  sizeof(novo.desenvolvedora))) {
        return 0;
    }

    if (novo.titulo[0] == '\0' ||
        novo.desenvolvedora[0] == '\0' ||
        strchr(novo.titulo, '|') != NULL ||
        strchr(novo.desenvolvedora, '|') != NULL) {
        printf("Titulo e desenvolvedora sao obrigatorios. "
               "Nao utilize o caractere |.\n");
        return 0;
    }

    if (!lerFloat("Preco (ex.: 99.90): ", &novo.preco) ||
        !lerFloat("Horas jogadas: ", &novo.horasJogadas)) {
        return 0;
    }

    if (adicionarRegistro(catalogo, &novo)) {
        printf("\nJogo cadastrado com sucesso!\n");
        return 1;
    }

    return 0;
}

void listarJogos(const Catalogo *catalogo) {
    printf("\n========== CATALOGO DE JOGOS ==========\n");

    if (catalogo->quantidade == 0) {
        printf("Nenhum jogo cadastrado.\n");
        return;
    }

    for (int i = 0; i < CAPACIDADE_MAXIMA; i++) {
        const Jogo *jogo = catalogo->itens[i];

        if (jogo == NULL) {
            continue;
        }

        printf("\nCodigo: %d\n", jogo->codigo);
        printf("Titulo: %s\n", jogo->titulo);
        printf("Desenvolvedora: %s\n", jogo->desenvolvedora);
        printf("Preco: R$ %.2f\n", jogo->preco);
        printf("Horas jogadas: %.2f\n", jogo->horasJogadas);
        printf("---------------------------------------\n");
    }

    printf("Total de jogos: %d\n", catalogo->quantidade);
}

void buscarJogo(const Catalogo *catalogo) {
    int codigo;

    printf("\n========== BUSCAR JOGO ==========\n");

    if (!lerInteiro("Digite o codigo do jogo: ", &codigo)) {
        return;
    }

    for (int i = 0; i < CAPACIDADE_MAXIMA; i++) {
        const Jogo *jogo = catalogo->itens[i];

        if (jogo != NULL && jogo->codigo == codigo) {
            printf("\nJogo encontrado!\n");
            printf("Codigo: %d\n", jogo->codigo);
            printf("Titulo: %s\n", jogo->titulo);
            printf("Desenvolvedora: %s\n", jogo->desenvolvedora);
            printf("Preco: R$ %.2f\n", jogo->preco);
            printf("Horas jogadas: %.2f\n", jogo->horasJogadas);
            return;
        }
    }

    printf("Nenhum jogo encontrado com o codigo %d.\n", codigo);
}

void gerarRelatorios(const Catalogo *catalogo) {
    printf("\n========== RELATORIOS ==========\n");

    if (catalogo->quantidade == 0) {
        printf("Cadastre jogos para gerar os relatorios.\n");
        return;
    }

    float somaPrecos = 0.0f;
    float somaHoras = 0.0f;
    const Jogo *maisJogado = NULL;

    for (int i = 0; i < CAPACIDADE_MAXIMA; i++) {
        const Jogo *jogo = catalogo->itens[i];

        if (jogo == NULL) {
            continue;
        }

        somaPrecos += jogo->preco;
        somaHoras += jogo->horasJogadas;

        if (maisJogado == NULL ||
            jogo->horasJogadas > maisJogado->horasJogadas) {
            maisJogado = jogo;
        }
    }

    printf("Quantidade de jogos: %d\n", catalogo->quantidade);
    printf("Media de precos: R$ %.2f\n",
           somaPrecos / catalogo->quantidade);
    printf("Total de horas jogadas: %.2f\n", somaHoras);
    printf("Jogo mais jogado: %s (%.2f horas)\n",
           maisJogado->titulo, maisJogado->horasJogadas);
}

int carregarDados(Catalogo *catalogo) {
    FILE *arquivo = fopen(ARQUIVO_DADOS, "r");

    if (arquivo == NULL) {
        /* Na primeira execucao, o arquivo ainda pode nao existir. */
        return 1;
    }

    char linha[TAM_LINHA];
    int linhaNumero = 0;
    int sucesso = 1;

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        linhaNumero++;

        Jogo jogo;

        if (sscanf(linha, "%d|%99[^|]|%99[^|]|%f|%f",
                   &jogo.codigo,
                   jogo.titulo,
                   jogo.desenvolvedora,
                   &jogo.preco,
                   &jogo.horasJogadas) != 5) {
            printf("Aviso: registro invalido na linha %d.\n",
                   linhaNumero);
            continue;
        }

        if (jogo.codigo <= 0 ||
            jogo.preco < 0.0f ||
            jogo.horasJogadas < 0.0f ||
            codigoExiste(catalogo, jogo.codigo)) {
            printf("Aviso: registro invalido ou codigo duplicado "
                   "na linha %d.\n", linhaNumero);
            continue;
        }

        if (!adicionarRegistro(catalogo, &jogo)) {
            sucesso = 0;
            break;
        }
    }

    if (ferror(arquivo)) {
        printf("Erro ao ler o arquivo de dados.\n");
        sucesso = 0;
    }

    fclose(arquivo);
    return sucesso;
}

int salvarDados(const Catalogo *catalogo) {
    FILE *arquivo = fopen(ARQUIVO_DADOS, "w");

    if (arquivo == NULL) {
        printf("Erro: nao foi possivel abrir %s para gravacao.\n",
               ARQUIVO_DADOS);
        return 0;
    }

    int sucesso = 1;

    for (int i = 0; i < CAPACIDADE_MAXIMA; i++) {
        const Jogo *jogo = catalogo->itens[i];

        if (jogo == NULL) {
            continue;
        }

        if (fprintf(arquivo, "%d|%s|%s|%.2f|%.2f\n",
                    jogo->codigo,
                    jogo->titulo,
                    jogo->desenvolvedora,
                    jogo->preco,
                    jogo->horasJogadas) < 0) {
            sucesso = 0;
            break;
        }
    }

    if (fclose(arquivo) != 0) {
        sucesso = 0;
    }

    if (!sucesso) {
        printf("Erro ao gravar os dados.\n");
        return 0;
    }

    printf("Dados salvos em %s.\n", ARQUIVO_DADOS);
    return 1;
}
