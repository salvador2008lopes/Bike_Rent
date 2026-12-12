#ifndef LISTAGENS_H
#define LISTAGENS_H

#include <stdio.h>
#include "bicicletas.h"
#include "alugueres.h"

void escreverCabecalhoBicicletas(FILE *f);
void escreverBicicleta(FILE *f, const Bicicleta *b);
int listarBicicletas(Bicicleta frota[], int numBicicletas);

void escreverCabecalhoAlugueres(FILE *f);
void escreverAluguer(FILE *f, const Aluguer *a, time_t agora);
int listarAlugueresDia(const ListaAlugueres *lista);
int listarAlugueresEmCurso(const ListaAlugueres *lista);

#endif
