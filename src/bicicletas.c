#include <stddef.h>
#include "../include/constantes.h"
#include "../include/bicicletas.h"

/* Conta quantas bicicletas da frota estao no estado indicado ('D', 'A' ou 'M').
   Devolve 0 se a frota nao existir. */
int contarPorEstado(Bicicleta frota[], int numBicicletas, char estado)
{
    int i = 0;
    int total = 0;

    /* valida os parametros: sem frota nao ha nada para contar */
    if (frota == NULL || numBicicletas <= 0) {
        return 0;
    }

    /* percorre a frota e conta as que tem o estado pedido */
    for (i = 0; i < numBicicletas; i++) {
        /* esta bicicleta tem o estado pedido */
        if (frota[i].estado == estado) {
            total++;
        }
    }
    return total;
}

/* Conta quantas bicicletas de um tipo (0 a 3) estao no estado indicado.
   Devolve 0 se o tipo for invalido ou a frota nao existir. */
int contarPorTipoEstado(Bicicleta frota[], int numBicicletas, int tipo, char estado)
{
    int i = 0;
    int total = 0;

    /* valida os parametros: frota inexistente ou tipo fora dos limites */
    if (frota == NULL || numBicicletas <= 0 || tipo < 0 || tipo >= NUM_TIPOS) {
        return 0;
    }

    /* percorre a frota e conta as que tem o tipo e o estado pedidos */
    for (i = 0; i < numBicicletas; i++) {
        /* esta bicicleta tem o tipo e o estado pedidos */
        if (frota[i].tipo == tipo && frota[i].estado == estado) {
            total++;
        }
    }
    return total;
}

/* Procura a primeira bicicleta disponivel do tipo pedido.
   Devolve a sua posicao no vetor frota, ou NAO_ENCONTRADO se nao houver nenhuma. */
int procurarDisponivel(Bicicleta frota[], int numBicicletas, int tipo)
{
    int i = 0;

    /* valida os parametros: sem frota nao ha bicicletas para atribuir */
    if (frota == NULL || numBicicletas <= 0) {
        return NAO_ENCONTRADO;
    }

    /* percorre a frota ate encontrar uma bicicleta livre desse tipo */
    for (i = 0; i < numBicicletas; i++) {
        /* encontrou uma bicicleta livre do tipo pedido */
        if (frota[i].tipo == tipo && frota[i].estado == ESTADO_DISPONIVEL) {
            return i;
        }
    }
    return NAO_ENCONTRADO;
}

/* Procura a bicicleta com o numero (id) indicado.
   Devolve a sua posicao no vetor frota, ou NAO_ENCONTRADO se nao existir. */
int procurarBicicletaPorId(Bicicleta frota[], int numBicicletas, int id)
{
    int i = 0;

    /* valida os parametros: sem frota ou com id invalido nao ha nada a procurar */
    if (frota == NULL || numBicicletas <= 0 || id <= 0) {
        return NAO_ENCONTRADO;
    }

    /* percorre a frota ate encontrar o id pedido */
    for (i = 0; i < numBicicletas; i++) {
        /* e esta a bicicleta procurada */
        if (frota[i].id == id) {
            return i;
        }
    }
    return NAO_ENCONTRADO;
}
