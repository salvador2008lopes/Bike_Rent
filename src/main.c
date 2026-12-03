#include <stdio.h>
#include <stdlib.h>
#include "../include/constantes.h"
#include "../include/bicicletas.h"
#include "../include/tarifario.h"
#include "../include/ficheiros.h"

int main(void)
{
    Bicicleta *frota = NULL;          /* vetor dinamico com a frota (ate CAPACIDADE_MAX) */
    int numBicicletas = 0;            /* numero de bicicletas carregadas */
    Tarifa tarifario[NUM_TIPOS];      /* precos, indexados pelo tipo */

    frota = (Bicicleta *) malloc(CAPACIDADE_MAX * sizeof(Bicicleta));
    /* sem memoria nao da para continuar */
    if (frota == NULL) {
        printf("Erro: memoria insuficiente.\n");
        return 1;
    }

    /* Instalacao: funcionalidades 1 e 2 */
    if (!lerBicicletasTxt(FICH_BICICLETAS_TXT, frota, &numBicicletas) ||
        !lerTarifarioTxt(FICH_TARIFARIO_TXT, tarifario)) {
        free(frota);
        return 1;
    }

    printf("\nFrota carregada: %d bicicletas\n", numBicicletas);
    printf("Disponiveis: %d | Alugadas: %d | Manutencao: %d\n\n",
           contarPorEstado(frota, numBicicletas, ESTADO_DISPONIVEL),
           contarPorEstado(frota, numBicicletas, ESTADO_ALUGADA),
           contarPorEstado(frota, numBicicletas, ESTADO_MANUTENCAO));
    mostrarTarifario(tarifario);

    free(frota);
    return 0;
}
