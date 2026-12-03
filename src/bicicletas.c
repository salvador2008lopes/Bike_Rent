#include "../include/bicicletas.h"

/* Conta quantas bicicletas da frota estao no estado indicado ('D', 'A' ou 'M') */
int contarPorEstado(Bicicleta frota[], int numBicicletas, char estado)
{
    int i = 0;
    int total = 0;

    /* percorre a frota e conta as que tem o estado pedido */
    for (i = 0; i < numBicicletas; i++) {
        if (frota[i].estado == estado) {
            total++;
        }
    }
    return total;
}
