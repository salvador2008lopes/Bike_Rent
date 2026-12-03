#ifndef FICHEIROS_H
#define FICHEIROS_H

#include "bicicletas.h"
#include "tarifario.h"

int lerBicicletasTxt(const char *nomeFicheiro, Bicicleta frota[], int *numBicicletas);
int lerTarifarioTxt(const char *nomeFicheiro, Tarifa tarifario[]);

#endif
