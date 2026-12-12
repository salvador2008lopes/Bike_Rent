#include <stdio.h>
#include <time.h>
#include "../include/constantes.h"
#include "../include/estatisticas.h"
#include "../include/utils.h"

/* Pede um intervalo de dias (data inicial e data final, as duas incluidas).
   A data final nao pode ser anterior a inicial.
   Guarda em *inicio as 00:00 do dia inicial e em *fim as 00:00 do dia a seguir
   ao dia final (o intervalo e [inicio, fim), por isso todo o dia final conta).
   Devolve 1 se leu um intervalo valido; 0 se a entrada terminar. */
int lerIntervaloDias(time_t *inicio, time_t *fim)
{
    time_t diaFinal = 0;   /* 00:00 do dia final */

    /* valida os parametros */
    if (inicio == NULL || fim == NULL) {
        return 0;
    }

    /* a entrada terminou antes de indicar a data inicial */
    if (!lerDia("\nData inicial (dd/mm/aaaa, Enter = hoje): ", inicio)) {
        return 0;
    }

    /* repete ate a data final nao ser anterior a inicial */
    while (1) {
        /* a entrada terminou antes de indicar a data final */
        if (!lerDia("Data final   (dd/mm/aaaa, Enter = hoje): ", &diaFinal)) {
            return 0;
        }
        /* intervalo valido */
        if (diaFinal >= *inicio) {
            break;
        }
        printf("A data final nao pode ser anterior a data inicial.\n");
    }

    *fim = inicioDiaSeguinte(diaFinal);
    return 1;
}

/* Soma o valor dos alugueres terminados cuja devolucao foi no intervalo [inicio, fim).
   Conta pela data de devolucao porque e nesse momento que o cliente paga.
   Os alugueres em curso (ainda nao pagos) e os cancelados nao contam.
   Se numAlugueres nao for NULL, guarda la quantos alugueres foram somados.
   Devolve o total em euros. */
double totalFaturado(const ListaAlugueres *lista, time_t inicio, time_t fim, int *numAlugueres)
{
    double total = 0.0;   /* double: a soma de muitos valores perde menos precisao */
    int conta = 0;
    int i = 0;

    /* sem lista nao ha nada faturado */
    if (lista != NULL) {
        /* percorre os alugueres e soma os terminados dentro do intervalo */
        for (i = 0; i < lista->num; i++) {
            /* terminado e com a devolucao dentro do intervalo */
            if (lista->v[i].estado == ALUGUER_TERMINADO &&
                lista->v[i].fim >= inicio && lista->v[i].fim < fim) {
                total += lista->v[i].valor;
                conta++;
            }
        }
    }

    /* devolve tambem o numero de alugueres, se foi pedido */
    if (numAlugueres != NULL) {
        *numAlugueres = conta;
    }
    return total;
}

/* Funcionalidade 13: calcula e mostra o valor total faturado entre duas datas
   (as duas incluidas).
   Devolve 1 se mostrou o total, 0 se a entrada terminou antes. */
int mostrarTotalFaturado(const ListaAlugueres *lista)
{
    time_t inicio = 0;
    time_t fim = 0;
    char textoInicio[TAM_DATA] = "";
    char textoFim[TAM_DATA] = "";
    int numAlugueres = 0;
    double total = 0.0;

    /* valida o parametro recebido */
    if (lista == NULL) {
        return 0;
    }

    /* a entrada terminou antes de indicar as datas */
    if (!lerIntervaloDias(&inicio, &fim)) {
        return 0;
    }

    total = totalFaturado(lista, inicio, fim, &numAlugueres);

    formatarDia(inicio, textoInicio, TAM_DATA);
    /* fim e a meia-noite do dia seguinte: um segundo antes ainda e o dia final */
    formatarDia(fim - 1, textoFim, TAM_DATA);

    printf("\n===== Total faturado de %s a %s =====\n", textoInicio, textoFim);
    printf("Alugueres terminados (pagos): %d\n", numAlugueres);
    printf("Total faturado:               %.2f EUR\n", total);
    return 1;
}
