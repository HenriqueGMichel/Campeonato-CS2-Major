#include <stdio.h>
#include "estruturas.h"
#include "arquivos.h"
#include "times.h"
#include "jogadores.h"
#include "estatisticas.h"

int main(void) {
    carregarDados();

    int opcao;

    do {
        printf("\n==============================\n");
        printf("        CAMPEONATO CS2        \n");
        printf("==============================\n");
        printf("1. Visualizar matriz dos 32 times\n");
        printf("2. Substituir um time\n");
        printf("3. Cadastrar jogador\n");
        printf("4. Listar elenco de um time\n");
        printf("5. Editar jogador\n");
        printf("6. Excluir jogador\n");
        printf("7. Calcular media de idade de um time\n");
        printf("0. Sair e salvar\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                exibirMatrizTimes();
                break;
            case 2:
                substituirTime();
                break;
            case 3:
                cadastrarJogador();
                break;
            case 4:
                listarElenco();
                break;
            case 5:
                editarJogador();
                break;
            case 6:
                excluirJogador();
                break;
            case 7:
                calcularMediaIdadeTime();
                break;
            case 0:
                salvarDados();
                printf("Dados salvos. Ate mais!\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 0);

    return 0;
}
