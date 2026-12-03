#ifndef TARIFARIO_H
#define TARIFARIO_H

/* Precos de um tipo de bicicleta (a posicao no vetor e o indice do tipo) */
typedef struct {
    float precoHora;  /* preco por hora em euros (> 0) */
    float precoDia;   /* preco por dia em euros (> 0) */
} Tarifa;

void mostrarTarifario(Tarifa tarifario[]);

#endif
