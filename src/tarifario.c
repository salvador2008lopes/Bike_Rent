#include <stdio.h>
#include "../include/constantes.h"
#include "../include/tarifario.h"
#include "../include/utils.h"

/* Mostra o preco por hora e por dia de cada tipo de bicicleta */
void mostrarTarifario(Tarifa tarifario[])
{
    int i = 0;

    printf("%-10s %10s %10s\n", "Tipo", "Preco/h", "Preco/dia");
    /* uma linha por tipo */
    for (i = 0; i < NUM_TIPOS; i++) {
        printf("%-10s %10.2f %10.2f\n", nomeTipo(i), tarifario[i].precoHora, tarifario[i].precoDia);
    }
}
