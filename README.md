# Campeonato CS2

## Integrantes
- Henrique Gutknecht Michek
- Leonardo de Souza Bittencourt

## Descrição do sistema
Sistema em linguagem C para gerenciamento de times e elencos do campeonato **Campeonato CS2**, baseado nos 32 times e 160 jogadores titulares do PGL Major Singapore 2026. O programa funciona no terminal por meio de um menu interativo, carrega os dados automaticamente a partir de arquivos de texto ao iniciar, permite visualizar os times, substituir equipes, cadastrar, listar, editar e excluir jogadores, calcular a média de idade de um elenco e salvar todas as alterações em disco.

## Como compilar e executar
Ambiente utilizado: **Visual Studio Code** com compilador **GCC (MinGW)** no Windows (compatível também com Linux/macOS).

1. Abra a pasta do projeto no VS Code (onde estão `main.c`, `times.txt` e `jogadores.txt`).
2. Abra o terminal integrado (`Ctrl + '`).
3. Compile todos os módulos `.c` juntos:
   ```powershell
   gcc -Wall -Wextra -std=c11 main.c arquivos.c times.c jogadores.c estatisticas.c -o campeonato_cs2.exe
   ```
4. Execute o programa:
   ```powershell
   .\campeonato_cs2.exe
   ```

*(No Linux/macOS, compile com `gcc -Wall -Wextra -std=c11 main.c arquivos.c times.c jogadores.c estatisticas.c -o campeonato_cs2` e execute com `./campeonato_cs2`.)*

## Módulos do projeto
| Arquivo | Responsabilidade |
|---|---|
| `main.c` | Menu principal, leitura da opção escolhida e fluxo do programa |
| `estruturas.h` | Constantes (`MAX_TIMES`, `MAX_JOGADORES`), structs `Time` e `Jogador` e declarações `extern` |
| `arquivos.h` / `arquivos.c` | Leitura e gravação dos arquivos `times.txt` e `jogadores.txt` |
| `times.h` / `times.c` | Exibição da matriz 8×4 dos 32 times e substituição de equipes |
| `jogadores.h` / `jogadores.c` | Cadastro, listagem de elenco por time, edição e exclusão de jogadores |
| `estatisticas.h` / `estatisticas.c` | Cálculo da média de idade do elenco de um time |

## Principais structs utilizadas
Definidas em `estruturas.h`:

```c
typedef struct {
    int id;
    char nome[50];
    char tag[10];
    char pais[30];
} Time;

typedef struct {
    int id;
    char nick[50];
    int idade;
    char funcao[30];
    int id_time;
} Jogador;
```

- **`Time`**: armazena cada uma das 32 vagas do campeonato (`id` de 1 a 32, `nome`, `tag` e `pais`).
- **`Jogador`**: armazena os dados de cada jogador (`id`, `nick`, `idade`, `funcao`) e `id_time`, que vincula o jogador ao seu time.

## Principais funções
- `main()`: carrega os dados iniciais e controla o menu com `do-while` e `switch`.
- `carregarTimes()`, `carregarJogadores()`, `carregarDados()` e `salvarDados()`: fazem a leitura inicial e a gravação dos arquivos de texto.
- `exibirMatrizTimes()` e `substituirTime()`: exibem os 32 times em 8 linhas por 4 colunas e permitem alterar nome, tag e país de um time.
- `cadastrarJogador()`, `listarElenco()`, `editarJogador()` e `excluirJogador()`: gerenciam o ciclo completo dos jogadores vinculados aos times.
- `calcularMediaIdadeTime()`: calcula e exibe a média de idade de um elenco selecionado.

## Arquivos utilizados para armazenamento
Os dados ficam em arquivos de texto no mesmo diretório do executável, com campos separados por ponto e vírgula (`;`):

- **`times.txt`**: formato `id;nome;tag;pais` (32 linhas, uma por time).
- **`jogadores.txt`**: formato `id;nick;idade;funcao;id_time` (160 linhas iniciais, 5 jogadores por time).

## Regras de negócio implementadas
- **Vínculo relacional (`id_time`)**: todo jogador pertence a um time válido entre `1` e `32`, e a listagem de elenco filtra apenas os jogadores daquele time.
- **Cálculo de média de idade (`calcularMediaIdadeTime`)**: percorre os jogadores cadastrados, soma as idades dos atletas do time escolhido e calcula a média aritmética do elenco.
- **Geração de ID único no cadastro**: percorre os jogadores cadastrados para encontrar o maior ID atual e soma `1`, evitando IDs duplicados após exclusões.

## Principais decisões tomadas durante o desenvolvimento
- **Modularização em `.h` e `.c` com include guards**: separação das responsabilidades por tema para deixar o `main.c` enxuto e facilitar a leitura e manutenção.
- **Uso da biblioteca padrão básica (`stdio.h` e `string.h`)**: operações diretas com `fopen`, `fgets`, `sscanf`, `fprintf`, `strcpy` e `scanf` para manter o código simples e fácil de compreender.
- **Persistência automática**: toda operação de cadastro, edição, exclusão ou substituição chama `salvarDados()` imediatamente para manter os arquivos `.txt` sempre atualizados.
- **Dados reais sem acentuação nos `.txt`**: preenchimento com os times e jogadores do PGL Major Singapore 2026 sem acentos para evitar caracteres corrompidos no terminal do Windows.

## Registro do uso de ferramentas de IA
- **Ferramenta utilizada**: Gemini (Google).
- **Para que foi usada**: levantamento dos 32 times e 160 jogadores titulares do PGL Major Singapore 2026 para preencher `times.txt` e `jogadores.txt`, apoio na divisão do código em módulos `.h`/`.c` e revisão da estrutura do `README.md`.
- **O que foi adaptado pelo grupo**: simplificação das funções para recursos básicos da linguagem C, remoção de funções extras fora do escopo definido pelo grupo, testes de compilação e execução no VS Code e revisão do código para apresentação.
