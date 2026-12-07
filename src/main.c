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

    /* Funcionalidade 3: se houver dados da sessao anterior, usa-os.
       So os dois binarios juntos garantem um estado coerente; se faltar
       algum (ou estiver corrompido), faz-se a instalacao a partir dos .txt. */
    if (lerBicicletasBin(FICH_BICICLETAS_BIN, frota, &numBicicletas) &&
        lerTarifarioBin(FICH_TARIFARIO_BIN, tarifario)) {
        printf("Dados da sessao anterior carregados.\n");
    } else {
        printf("Primeira utilizacao: instalacao a partir dos ficheiros .txt\n");

        /* Instalacao: funcionalidades 1 e 2 */
        if (!lerBicicletasTxt(FICH_BICICLETAS_TXT, frota, &numBicicletas) ||
            !lerTarifarioTxt(FICH_TARIFARIO_TXT, tarifario)) {
            free(frota);
            return 1;
        }

        /* grava ja os binarios, para que a proxima sessao arranque por eles */
        if (!gravarBicicletasBin(FICH_BICICLETAS_BIN, frota, numBicicletas) ||
            !gravarTarifarioBin(FICH_TARIFARIO_BIN, tarifario)) {
            printf("Aviso: os dados nao ficaram gravados para a proxima sessao.\n");
        }
    }

    printf("\nFrota carregada: %d bicicletas\n", numBicicletas);
    printf("Disponiveis: %d | Alugadas: %d | Manutencao: %d\n\n",
           contarPorEstado(frota, numBicicletas, ESTADO_DISPONIVEL),
           contarPorEstado(frota, numBicicletas, ESTADO_ALUGADA),
           contarPorEstado(frota, numBicicletas, ESTADO_MANUTENCAO));
    mostrarTarifario(tarifario);

    /* Ao sair grava sempre o estado atual (parte obrigatoria da funcionalidade 17) */
    gravarBicicletasBin(FICH_BICICLETAS_BIN, frota, numBicicletas);

    free(frota);
    return 0;
}
