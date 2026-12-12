#ifndef BICICLETAS_H
#define BICICLETAS_H

#include <stdio.h>
#include <time.h>

/* Uma bicicleta da frota */
typedef struct {
    int id;         /* numero da bicicleta (> 0, unico na frota) */
    int tipo;       /* TIPO_BTT, TIPO_ESTRADA, TIPO_ELETRICA ou TIPO_INFANTIL (0 a 3) */
    char estado;    /* 'D' = disponivel, 'A' = alugada, 'M' = em manutencao */
    char motivo;    /* so em manutencao: 'a' = avaria, 'r' = revisao periodica, 'o' = outro;
                       '-' nos outros estados */
    time_t desde;   /* instante em que a bicicleta ficou no estado atual (>= 0; 0 = desde
                       sempre); um levantamento nunca pode comecar antes, o que evita
                       alugueres sobrepostos da mesma bicicleta */
} Bicicleta;

int contarPorEstado(Bicicleta frota[], int numBicicletas, char estado);
int contarPorTipoEstado(Bicicleta frota[], int numBicicletas, int tipo, char estado);
int procurarDisponivel(Bicicleta frota[], int numBicicletas, int tipo, time_t instante);
time_t primeiraDisponibilidade(Bicicleta frota[], int numBicicletas, int tipo);
int procurarBicicletaPorId(Bicicleta frota[], int numBicicletas, int id);
int maiorIdBicicleta(Bicicleta frota[], int numBicicletas);
int motivoValido(char estado, char motivo);
const char *descricaoEstadoBicicleta(char estado);
const char *descricaoMotivo(char motivo);

int gerirManutencao(Bicicleta frota[], int numBicicletas);

#endif
