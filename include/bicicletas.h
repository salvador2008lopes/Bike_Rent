#ifndef BICICLETAS_H
#define BICICLETAS_H

/* Uma bicicleta da frota */
typedef struct {
    int id;       /* numero da bicicleta (> 0) */
    int tipo;     /* TIPO_BTT, TIPO_ESTRADA, TIPO_ELETRICA ou TIPO_INFANTIL (0 a 3) */
    char estado;  /* 'D' = disponivel, 'A' = alugada, 'M' = em manutencao */
} Bicicleta;

int contarPorEstado(Bicicleta frota[], int numBicicletas, char estado);
int contarPorTipoEstado(Bicicleta frota[], int numBicicletas, int tipo, char estado);
int procurarDisponivel(Bicicleta frota[], int numBicicletas, int tipo);
int procurarBicicletaPorId(Bicicleta frota[], int numBicicletas, int id);

#endif
