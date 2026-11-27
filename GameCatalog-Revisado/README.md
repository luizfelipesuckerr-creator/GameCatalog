# GameCatalog

Projeto prático de Linguagem de Programação: um catálogo de jogos digitais em C, executado no terminal e com persistência em arquivo texto.

## Identificação

- **Luiz Felipe Sucker Rodrigues** - ADS Manhã
- **João Rodrigo Marini** - ADS Manhã

## Tema escolhido

O tema escolhido foi **Catálogo de Jogos Digitais**. Cada jogo possui código, título, desenvolvedora, preço e horas jogadas. O tema permite aplicar campos inteiros, texto e ponto flutuante, além de gerar estatísticas relacionadas à base cadastrada.

## Funcionalidades

1. Cadastrar jogo com código único.
2. Listar todos os jogos cadastrados.
3. Buscar um jogo pelo código.
4. Exibir relatório com quantidade de jogos, média de preços, total de horas e jogo mais jogado.
5. Salvar em `dados.txt` e encerrar.

## Arquitetura e desenvolvimento

O projeto foi organizado em três arquivos principais, como solicitado no enunciado:

- `jogo.h`: interface do módulo; define constantes, as estruturas `Jogo` e `Catalogo` e os protótipos.
- `jogo.c`: implementação das rotinas de entrada, cadastro, listagem, busca, relatório, leitura, gravação e liberação de memória.
- `main.c`: ponto de entrada, menu de console e chamada das operações do módulo.

O TAD adotado é o `Catalogo`. Ele contém um vetor de até 100 ponteiros para `Jogo`. Na inicialização, todas as posições recebem `NULL`. Um jogo é criado apenas quando há cadastro ou carregamento válido: o programa reserva uma `struct Jogo` com `malloc`, guarda seu endereço em uma posição livre do vetor e incrementa a quantidade. Ao encerrar, percorre o vetor, usa `free` nas posições não nulas e volta a apontá-las para `NULL`.

Os dados são persistidos em texto no formato:

```text
codigo|titulo|desenvolvedora|preco|horasJogadas
```

Na abertura, o programa tenta ler `dados.txt` com `fopen` no modo `r`. Se o arquivo ainda não existir, começa vazio sem erro. Ao escolher **Salvar e sair**, grava os registros com `fprintf` e fecha o arquivo com `fclose`.

### Divisão de tarefas

A divisão detalhada das tarefas não está registrada nos arquivos recebidos. Para não atribuir trabalho sem evidência, esta documentação não afirma quem programou cada parte. Antes da entrega, a dupla pode acrescentar aqui uma divisão que ambos confirmem.

## Compilação e execução

### Pelo CLion

1. Abra esta pasta como projeto.
2. Aguarde o CMake carregar.
3. Selecione a configuração `GameCatalog`.
4. Clique em **Run**.

O arquivo `dados.txt` será criado na pasta de execução ao escolher a opção 5.

### Pelo terminal com GCC

Na pasta do projeto, execute:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic main.c jogo.c -o GameCatalog
./GameCatalog
```

No Windows, se necessário, execute `GameCatalog.exe` no lugar de `./GameCatalog`.

## Cuidados adotados

- Validação de opção, códigos, preço e horas jogadas.
- Rejeição de código duplicado.
- Verificação de retorno de `malloc`, `fopen`, leitura e gravação.
- Fechamento de todo arquivo aberto.
- Liberação da memória alocada antes do encerramento.
- Uso de avisos do compilador para encontrar construções suspeitas.

## Uso responsável de IA

ChatGPT e Claude foram usados como apoio para esclarecer conceitos, revisar organização e sugerir melhorias. A dupla deve ler, testar e conseguir explicar o código submetido, assumindo responsabilidade pelo entendimento e pela versão final entregue.

## Referências consultadas

- Enunciado da atividade fornecido pelo professor.
- [Documentação do GCC sobre avisos de compilação](https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html).
- [Tutorial oficial do CMake](https://cmake.org/cmake/help/latest/guide/tutorial/index.html).
- [Documentação do GitHub sobre README](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/about-readmes).
