#include <stdio.h>
#include "estruturas.h"
#include "arquivos.h"
#include "times.h"
#include "jogadores.h"

void cadastrarJogador(void) {
    exibirMatrizTimes();

    int idTime;
    printf("\nDigite o ID do time do novo jogador (1 a 32, ou 0 para cancelar): ");
    scanf("%d", &idTime);

    if (idTime == 0) {
        return;
    }

    if (idTime < 1 || idTime > MAX_TIMES || totalJogadores >= MAX_JOGADORES) {
        printf("Dados invalidos ou limite de jogadores atingido!\n");
        return;
    }

    int maiorId = 0;
    for (int i = 0; i < totalJogadores; i++) {
        if (jogadores[i].id > maiorId) {
            maiorId = jogadores[i].id;
        }
    }

    int pos = totalJogadores;
    jogadores[pos].id = maiorId + 1;
    jogadores[pos].id_time = idTime;

    printf("Nick do jogador: ");
    scanf(" %49[^\n]", jogadores[pos].nick);

    printf("Idade: ");
    scanf("%d", &jogadores[pos].idade);

    printf("Funcao (ex: IGL, AWPer, Rifler, Entry, Lurker, Support): ");
    scanf(" %29[^\n]", jogadores[pos].funcao);

    totalJogadores++;
    salvarDados();
    printf("Jogador cadastrado com sucesso! (ID %d)\n", jogadores[pos].id);
}

void listarElenco(void) {
    exibirMatrizTimes();

    int idTime;
    printf("\nDigite o ID do time para ver o elenco (0 para cancelar): ");
    scanf("%d", &idTime);

    if (idTime == 0) {
        return;
    }

    if (idTime < 1 || idTime > MAX_TIMES) {
        printf("ID invalido!\n");
        return;
    }

    printf("\n--- Elenco de [%s] %s (%s) ---\n",
           times[idTime - 1].tag,
           times[idTime - 1].nome,
           times[idTime - 1].pais);

    int achou = 0;
    for (int i = 0; i < totalJogadores; i++) {
        if (jogadores[i].id_time == idTime) {
            printf("ID %d - %s (%d anos) - %s\n",
                   jogadores[i].id,
                   jogadores[i].nick,
                   jogadores[i].idade,
                   jogadores[i].funcao);
            achou = 1;
        }
    }

    if (achou == 0) {
        printf(" (nenhum jogador cadastrado neste time)\n");
    }
}

void editarJogador(void) {
    int idBusca;
    printf("\nDigite o ID do jogador que deseja editar (0 para cancelar): ");
    scanf("%d", &idBusca);

    if (idBusca == 0) {
        return;
    }

    int indice = -1;
    for (int i = 0; i < totalJogadores; i++) {
        if (jogadores[i].id == idBusca) {
            indice = i;
            break;
        }
    }

    if (indice == -1) {
        printf("Jogador com ID %d nao encontrado!\n", idBusca);
        return;
    }

    printf("\nEditando jogador ID %d (%s | %d anos | %s)\n",
           jogadores[indice].id,
           jogadores[indice].nick,
           jogadores[indice].idade,
           jogadores[indice].funcao);

    printf("Novo Nick: ");
    scanf(" %49[^\n]", jogadores[indice].nick);

    printf("Nova Idade: ");
    scanf("%d", &jogadores[indice].idade);

    printf("Nova Funcao: ");
    scanf(" %29[^\n]", jogadores[indice].funcao);

    int novoTime;
    printf("Novo ID do Time (1 a 32): ");
    scanf("%d", &novoTime);

    if (novoTime >= 1 && novoTime <= MAX_TIMES) {
        jogadores[indice].id_time = novoTime;
    }

    salvarDados();
    printf("Jogador atualizado com sucesso!\n");
}

void excluirJogador(void) {
    int idBusca;
    printf("\nDigite o ID do jogador que deseja excluir (0 para cancelar): ");
    scanf("%d", &idBusca);

    if (idBusca == 0) {
        return;
    }

    int indice = -1;
    for (int i = 0; i < totalJogadores; i++) {
        if (jogadores[i].id == idBusca) {
            indice = i;
            break;
        }
    }

    if (indice == -1) {
        printf("Jogador com ID %d nao encontrado!\n", idBusca);
        return;
    }

    for (int i = indice; i < totalJogadores - 1; i++) {
        jogadores[i] = jogadores[i + 1];
    }
    totalJogadores--;

    salvarDados();
    printf("Jogador excluido com sucesso!\n");
}
