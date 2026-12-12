#ifndef ESTATISTICAS_H
#define ESTATISTICAS_H

#include <time.h>
#include "alugueres.h"

int lerIntervaloDias(time_t *inicio, time_t *fim);
double totalFaturado(const ListaAlugueres *lista, time_t inicio, time_t fim, int *numAlugueres);
int mostrarTotalFaturado(const ListaAlugueres *lista);

#endif
