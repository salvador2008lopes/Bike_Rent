#include <string.h>
#include "../include/constantes.h"
#include "../include/utils.h"

/* Devolve o nome de um tipo de bicicleta a partir do seu indice (0 a 3).
   Se o indice for invalido devolve "?". */
const char *nomeTipo(int tipo)
{
    static const char *nomes[NUM_TIPOS] = {"BTT", "ESTRADA", "ELETRICA", "INFANTIL"};

    /* indice fora dos limites do vetor */
    if (tipo < 0 || tipo >= NUM_TIPOS) {
        return "?";
    }
    return nomes[tipo];
}

/* Converte o nome de um tipo (ex.: "BTT") no seu indice.
   Devolve TIPO_INVALIDO se o nome nao existir. */
int tipoParaIndice(const char *nome)
{
    int i = 0;

    /* procura o nome entre os tipos conhecidos */
    for (i = 0; i < NUM_TIPOS; i++) {
        if (strcmp(nome, nomeTipo(i)) == 0) {
            return i;
        }
    }
    return TIPO_INVALIDO;
}

/* Devolve 1 se o estado for 'D', 'A' ou 'M', 0 caso contrario */
int estadoValido(char estado)
{
    return estado == ESTADO_DISPONIVEL || estado == ESTADO_ALUGADA || estado == ESTADO_MANUTENCAO;
}
