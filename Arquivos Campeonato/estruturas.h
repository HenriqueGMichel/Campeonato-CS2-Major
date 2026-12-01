#ifndef ESTRUTURAS_H
#define ESTRUTURAS_H

#define MAX_TIMES 32
#define MAX_JOGADORES 200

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

extern Time times[MAX_TIMES];
extern Jogador jogadores[MAX_JOGADORES];
extern int totalJogadores;

#endif
