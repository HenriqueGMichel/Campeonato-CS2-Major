#include <stdio.h>
#include <string.h>
#include "estruturas.h"
#include "arquivos.h"

Time times[MAX_TIMES];
Jogador jogadores[MAX_JOGADORES];
int totalJogadores = 0;

void carregarTimes(void) {
    FILE *arquivo = fopen("times.txt", "r");

    if (arquivo == NULL) {
        for (int i = 0; i < MAX_TIMES; i++) {
            times[i].id = i + 1;
            sprintf(times[i].nome, "Time %d", i + 1);
            sprintf(times[i].tag, "T%d", i + 1);
            strcpy(times[i].pais, "Brasil");
        }
        return;
    }

    char linha[200];
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        int id = 0;
        char nome[50] = "";
        char tag[10] = "";
        char pais[30] = "";

        linha[strcspn(linha, "\r\n")] = '\0';

        if (sscanf(linha, "%d;%49[^;];%9[^;];%29[^\n]", &id, nome, tag, pais) == 4) {
            if (id >= 1 && id <= MAX_TIMES) {
                times[id - 1].id = id;
                strcpy(times[id - 1].nome, nome);
                strcpy(times[id - 1].tag, tag);
                strcpy(times[id - 1].pais, pais);
            }
        }
    }

    fclose(arquivo);
}

void carregarJogadores(void) {
    FILE *arquivo = fopen("jogadores.txt", "r");
    if (arquivo == NULL) {
        return;
    }

    char linha[200];
    totalJogadores = 0;

    while (fgets(linha, sizeof(linha), arquivo) != NULL && totalJogadores < MAX_JOGADORES) {
        int id = 0;
        int idade = 0;
        int idTime = 0;
        char nick[50] = "";
        char funcao[30] = "";

        linha[strcspn(linha, "\r\n")] = '\0';

        if (sscanf(linha, "%d;%49[^;];%d;%29[^;];%d", &id, nick, &idade, funcao, &idTime) == 5) {
            if (idTime >= 1 && idTime <= MAX_TIMES) {
                jogadores[totalJogadores].id = id;
                strcpy(jogadores[totalJogadores].nick, nick);
                jogadores[totalJogadores].idade = idade;
                strcpy(jogadores[totalJogadores].funcao, funcao);
                jogadores[totalJogadores].id_time = idTime;
                totalJogadores++;
            }
        }
    }

    fclose(arquivo);
}

void carregarDados(void) {
    carregarTimes();
    carregarJogadores();
}

void salvarDados(void) {
    FILE *arquivo = fopen("times.txt", "w");
    if (arquivo != NULL) {
        for (int i = 0; i < MAX_TIMES; i++) {
            fprintf(arquivo, "%d;%s;%s;%s\n",
                    times[i].id,
                    times[i].nome,
                    times[i].tag,
                    times[i].pais);
        }
        fclose(arquivo);
    }

    arquivo = fopen("jogadores.txt", "w");
    if (arquivo != NULL) {
        for (int i = 0; i < totalJogadores; i++) {
            fprintf(arquivo, "%d;%s;%d;%s;%d\n",
                    jogadores[i].id,
                    jogadores[i].nick,
                    jogadores[i].idade,
                    jogadores[i].funcao,
                    jogadores[i].id_time);
        }
        fclose(arquivo);
    }
}
