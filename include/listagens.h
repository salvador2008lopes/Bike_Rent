#ifndef LISTAGENS_H
#define LISTAGENS_H

#include <stdio.h>
#include <time.h>
#include "bicicletas.h"
#include "alugueres.h"

void escreverCabecalhoBicicletas(FILE *f);
void escreverBicicleta(FILE *f, const Bicicleta *b);
void escreverListaBicicletas(FILE *f, Bicicleta frota[], int numBicicletas);
int listarBicicletas(Bicicleta frota[], int numBicicletas);

void escreverCabecalhoAlugueres(FILE *f);
void escreverAluguer(FILE *f, const Aluguer *a, time_t agora);
int escreverAlugueresDia(FILE *f, const ListaAlugueres *lista, time_t inicioDia, time_t fimDia,
                         time_t agora);
int listarAlugueresDia(const ListaAlugueres *lista);
int escreverAlugueresEmCurso(FILE *f, const ListaAlugueres *lista, time_t agora);
int listarAlugueresEmCurso(const ListaAlugueres *lista);

#endif
