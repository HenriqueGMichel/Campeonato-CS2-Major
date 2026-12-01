#include <stdio.h>
#include "estruturas.h"
#include "times.h"
#include "estatisticas.h"

void calcularMediaIdadeTime(void) {
    exibirMatrizTimes();

    int idTime;
    printf("\nDigite o ID do time para calcular a media de idade (0 para cancelar): ");
    scanf("%d", &idTime);

    if (idTime == 0) {
        return;
    }

    if (idTime < 1 || idTime > MAX_TIMES) {
        printf("ID invalido!\n");
        return;
    }

    int somaIdades = 0;
    int contador = 0;

    for (int i = 0; i < totalJogadores; i++) {
        if (jogadores[i].id_time == idTime) {
            somaIdades = somaIdades + jogadores[i].idade;
            contador++;
        }
    }

    printf("\n--- ESTATISTICAS DO TIME: %s ---\n", times[idTime - 1].nome);

    if (contador > 0) {
        float media = (float)somaIdades / contador;
        printf("Total de jogadores no elenco: %d\n", contador);
        printf("Media de idade do time: %.1f anos\n", media);
    } else {
        printf("Nenhum jogador cadastrado neste time para calcular a media.\n");
    }
}
