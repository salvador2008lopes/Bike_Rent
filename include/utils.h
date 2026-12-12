#ifndef UTILS_H
#define UTILS_H

#include <time.h>

int tipoParaIndice(const char *nome);
const char *nomeTipo(int tipo);
int estadoValido(char estado);

int lerInteiro(const char *pergunta, int min, int max);
void formatarData(time_t instante, char texto[], int tamanho);
int lerDataHora(const char *pergunta, time_t minimo, time_t *resultado);

#endif
