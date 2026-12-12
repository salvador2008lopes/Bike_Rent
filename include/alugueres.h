#ifndef ALUGUERES_H
#define ALUGUERES_H

#include <time.h>
#include "bicicletas.h"
#include "tarifario.h"

/* Um aluguer (levantamento e, mais tarde, devolucao de uma bicicleta) */
typedef struct {
    int numero;       /* numero do aluguer, sequencial a comecar em 1 */
    int idBicicleta;  /* id da bicicleta alugada (> 0) */
    int tipo;         /* tipo da bicicleta (0 a 3), guardado para as estatisticas */
    time_t inicio;    /* data/hora do levantamento */
    time_t fim;       /* data/hora da devolucao; 0 enquanto esta em curso */
    float valor;      /* valor pago em euros; 0 enquanto esta em curso */
    char estado;      /* 'C' = em curso, 'T' = terminado, 'X' = cancelado */
} Aluguer;

/* Vetor dinamico de alugueres: cresce com realloc quando fica cheio */
typedef struct {
    Aluguer *v;      /* vetor com os alugueres (NULL se ainda nao houver nenhum) */
    int num;         /* numero de alugueres guardados */
    int capacidade;  /* numero de posicoes reservadas em v (>= num) */
} ListaAlugueres;

void iniciarListaAlugueres(ListaAlugueres *lista);
void libertarListaAlugueres(ListaAlugueres *lista);
int adicionarAluguer(ListaAlugueres *lista, Aluguer novo);

int registarLevantamento(Bicicleta frota[], int numBicicletas, Tarifa tarifario[],
                         ListaAlugueres *lista);
void mostrarTalaoLevantamento(const Aluguer *aluguer, Tarifa tarifario[]);

int criarAlugueresEmFalta(Bicicleta frota[], int numBicicletas, ListaAlugueres *lista);
int anularAlugueresInconsistentes(Bicicleta frota[], int numBicicletas, ListaAlugueres *lista);
int procurarAluguerEmCurso(const ListaAlugueres *lista, int idBicicleta);
int horasFaturadas(time_t inicio, time_t fim);
float calcularValor(Tarifa tarifa, int horas);
int registarDevolucao(Bicicleta frota[], int numBicicletas, Tarifa tarifario[],
                      ListaAlugueres *lista);
void mostrarTalaoDevolucao(const Aluguer *aluguer, Tarifa tarifario[]);

int procurarAluguerPorNumero(const ListaAlugueres *lista, int numero);
const char *descricaoEstadoAluguer(char estado);
void mostrarAluguer(const Aluguer *aluguer, Tarifa tarifario[]);
int consultarAluguer(const ListaAlugueres *lista, Tarifa tarifario[]);
int cancelarAluguer(Bicicleta frota[], int numBicicletas, ListaAlugueres *lista, Tarifa tarifario[]);

#endif
