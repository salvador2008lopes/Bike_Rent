#ifndef FICHEIROS_H
#define FICHEIROS_H

#include <stdio.h>

#include "bicicletas.h"
#include "tarifario.h"
#include "alugueres.h"

int lerBicicletasTxt(const char *nomeFicheiro, Bicicleta frota[], int *numBicicletas);
int lerTarifarioTxt(const char *nomeFicheiro, Tarifa tarifario[]);

int gravarBicicletasBin(const char *nomeFicheiro, Bicicleta frota[], int numBicicletas);
int lerBicicletasBin(const char *nomeFicheiro, Bicicleta frota[], int *numBicicletas);
int gravarTarifarioBin(const char *nomeFicheiro, Tarifa tarifario[]);
int lerTarifarioBin(const char *nomeFicheiro, Tarifa tarifario[]);
int gravarAlugueresBin(const char *nomeFicheiro, const ListaAlugueres *lista);
int lerAlugueresBin(const char *nomeFicheiro, ListaAlugueres *lista);

int gravarDados(Bicicleta frota[], int numBicicletas, Tarifa tarifario[],
                const ListaAlugueres *lista);

FILE *abrirFicheiroListagem(char nome[], int tamanho);
int fecharFicheiroListagem(FILE *f, const char *nome);

#endif
