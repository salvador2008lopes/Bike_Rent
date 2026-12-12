#ifndef ESTATISTICAS_H
#define ESTATISTICAS_H

#include <stdio.h>
#include <time.h>
#include "alugueres.h"

int lerIntervaloDias(time_t *inicio, time_t *fim);

double totalFaturado(const ListaAlugueres *lista, time_t inicio, time_t fim, int *numAlugueres);
void escreverTotalFaturado(FILE *f, const ListaAlugueres *lista, time_t inicio, time_t fim);
int mostrarTotalFaturado(const ListaAlugueres *lista);

int contarAlugueresPorTipo(const ListaAlugueres *lista, time_t inicio, time_t fim, int contagens[]);
void escreverTipoMaisAlugado(FILE *f, const ListaAlugueres *lista, time_t inicio, time_t fim);
int mostrarTipoMaisAlugado(const ListaAlugueres *lista);

void escreverDuracaoMedia(FILE *f, const ListaAlugueres *lista);
int mostrarDuracaoMedia(const ListaAlugueres *lista);

#endif
