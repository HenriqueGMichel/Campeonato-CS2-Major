#include <stdio.h>
#include "estruturas.h"
#include "arquivos.h"
#include "times.h"

void exibirMatrizTimes(void) {
    printf("\n=== TIMES DO CAMPEONATO CS2 ===\n");

    for (int linha = 0; linha < 8; linha++) {
        for (int coluna = 0; coluna < 4; coluna++) {
            int i = linha * 4 + coluna;
            printf("[%02d] %-5s - %-18s", times[i].id, times[i].tag, times[i].nome);
            if (coluna < 3) {
                printf(" | ");
            }
        }
        printf("\n");
    }
}

void substituirTime(void) {
    exibirMatrizTimes();

    int id;
    printf("\nDigite o ID do time que deseja substituir (1 a 32, ou 0 para cancelar): ");
    scanf("%d", &id);

    if (id == 0) {
        return;
    }

    if (id < 1 || id > MAX_TIMES) {
        printf("ID invalido!\n");
        return;
    }

    printf("\nSubstituindo o time [%02d] atual (%s - %s)\n",
           id, times[id - 1].tag, times[id - 1].nome);

    printf("Novo Nome do time: ");
    scanf(" %49[^\n]", times[id - 1].nome);

    printf("Nova TAG do time: ");
    scanf(" %9s", times[id - 1].tag);

    printf("Novo Pais do time: ");
    scanf(" %29[^\n]", times[id - 1].pais);

    salvarDados();
    printf("Time substituido com sucesso!\n");
}
