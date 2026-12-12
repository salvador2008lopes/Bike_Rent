#ifndef UTILS_H
#define UTILS_H

#include <time.h>

int tipoParaIndice(const char *nome);
const char *nomeTipo(int tipo);
int estadoValido(char estado);
int estadoAluguerValido(char estado);

int lerLinha(char linha[], int tamanho);
int lerInteiro(const char *pergunta, int min, int max);
void formatarData(time_t instante, char texto[], int tamanho);
void formatarDia(time_t instante, char texto[], int tamanho);
time_t inicioDiaSeguinte(time_t inicioDia);
int lerDia(const char *pergunta, time_t *resultado);
char lerLetra(const char *pergunta, const char *validas);
int lerNomeFicheiro(const char *pergunta, char nome[], int tamanho);
int lerDataHora(const char *pergunta, time_t minimo, time_t maximo, time_t *resultado);

#endif
