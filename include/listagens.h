#ifndef LISTAGENS_H
#define LISTAGENS_H

#include <stdio.h>
#include "bicicletas.h"

void escreverCabecalhoBicicletas(FILE *f);
void escreverBicicleta(FILE *f, const Bicicleta *b);
int listarBicicletas(Bicicleta frota[], int numBicicletas);

#endif
