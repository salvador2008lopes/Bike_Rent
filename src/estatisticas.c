#include <stdio.h>
#include <time.h>
#include "../include/constantes.h"
#include "../include/estatisticas.h"
#include "../include/utils.h"
#include "../include/ficheiros.h"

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

/* Escreve em f o titulo de um relatorio sobre um intervalo [inicio, fim) de dias,
   com as datas inicial e final (a final e o dia anterior a 'fim'). */
static void escreverTituloIntervalo(FILE *f, const char *titulo, time_t inicio, time_t fim)
{
    char textoInicio[TAM_DATA] = "";
    char textoFim[TAM_DATA] = "";

    /* sem destino ou sem titulo nao ha nada para escrever */
    if (f == NULL || titulo == NULL) {
        return;
    }

    formatarDia(inicio, textoInicio, TAM_DATA);
    /* fim e a meia-noite do dia seguinte: um segundo antes ainda e o dia final */
    formatarDia(fim - 1, textoFim, TAM_DATA);
    fprintf(f, "\n===== %s de %s a %s =====\n", titulo, textoInicio, textoFim);
}

/* Escreve em f o total faturado no intervalo [inicio, fim). */
void escreverTotalFaturado(FILE *f, const ListaAlugueres *lista, time_t inicio, time_t fim)
{
    int numAlugueres = 0;
    double total = 0.0;

    /* sem destino ou sem lista nao ha nada para escrever */
    if (f == NULL || lista == NULL) {
        return;
    }

    total = totalFaturado(lista, inicio, fim, &numAlugueres);
    escreverTituloIntervalo(f, "Total faturado", inicio, fim);
    fprintf(f, "Alugueres terminados (pagos): %d\n", numAlugueres);
    fprintf(f, "Total faturado:               %.2f EUR\n", total);
}

/* Funcionalidade 13: pede duas datas (as duas incluidas), mostra o valor total
   faturado entre elas e oferece gravar o resultado num ficheiro (funcionalidade 16).
   Devolve 1 se mostrou o total, 0 se a entrada terminou antes. */
int mostrarTotalFaturado(const ListaAlugueres *lista)
{
    time_t inicio = 0;
    time_t fim = 0;
    char nome[TAM_NOME_FICHEIRO] = "";
    FILE *f = NULL;

    /* valida o parametro recebido */
    if (lista == NULL) {
        return 0;
    }

    /* a entrada terminou antes de indicar as datas */
    if (!lerIntervaloDias(&inicio, &fim)) {
        return 0;
    }

    escreverTotalFaturado(stdout, lista, inicio, fim);

    f = abrirFicheiroListagem(nome, TAM_NOME_FICHEIRO);
    /* o utilizador quis gravar e o ficheiro foi criado */
    if (f != NULL) {
        escreverTotalFaturado(f, lista, inicio, fim);
        fecharFicheiroListagem(f, nome);
    }
    return 1;
}

/* ===================== Tipo mais alugado (funcionalidade 14) ===================== */

/* Conta, por tipo, os alugueres com levantamento (inicio) no intervalo [inicio, fim).
   Contam os terminados e os em curso (a bicicleta foi alugada); os cancelados nao,
   porque foram registados por engano.
   Guarda as contagens em contagens[0..NUM_TIPOS-1] e devolve o total. */
int contarAlugueresPorTipo(const ListaAlugueres *lista, time_t inicio, time_t fim, int contagens[])
{
    int i = 0;
    int total = 0;

    /* sem vetor para as contagens nao ha onde guardar o resultado */
    if (contagens == NULL) {
        return 0;
    }

    /* comeca com todas as contagens a 0 */
    for (i = 0; i < NUM_TIPOS; i++) {
        contagens[i] = 0;
    }

    /* sem lista nao ha alugueres para contar */
    if (lista == NULL) {
        return 0;
    }

    /* percorre os alugueres e conta os que comecaram no intervalo */
    for (i = 0; i < lista->num; i++) {
        /* nao cancelado, com tipo valido e com inicio dentro do intervalo */
        if (lista->v[i].estado != ALUGUER_CANCELADO &&
            lista->v[i].tipo >= 0 && lista->v[i].tipo < NUM_TIPOS &&
            lista->v[i].inicio >= inicio && lista->v[i].inicio < fim) {
            contagens[lista->v[i].tipo]++;
            total++;
        }
    }
    return total;
}

/* Escreve em f quantos alugueres teve cada tipo no intervalo [inicio, fim)
   e qual foi o tipo mais alugado. Se houver empate, escreve todos os tipos empatados. */
void escreverTipoMaisAlugado(FILE *f, const ListaAlugueres *lista, time_t inicio, time_t fim)
{
    int contagens[NUM_TIPOS] = {0};
    int total = 0;
    int maximo = 0;      /* maior numero de alugueres de um tipo */
    int empatados = 0;   /* quantos tipos tem esse maximo */
    int escritos = 0;    /* quantos tipos empatados ja foram escritos */
    int i = 0;

    /* sem destino nao ha onde escrever */
    if (f == NULL) {
        return;
    }

    total = contarAlugueresPorTipo(lista, inicio, fim, contagens);
    escreverTituloIntervalo(f, "Alugueres por tipo", inicio, fim);

    /* procura o maior numero de alugueres e quantos tipos o tem */
    for (i = 0; i < NUM_TIPOS; i++) {
        /* novo maximo: so este tipo o tem, por agora */
        if (contagens[i] > maximo) {
            maximo = contagens[i];
            empatados = 1;
        } else if (contagens[i] == maximo && maximo > 0) {
            empatados++;
        }
    }

    fprintf(f, "%-10s %10s\n", "Tipo", "Alugueres");
    /* uma linha por tipo, com o numero de alugueres */
    for (i = 0; i < NUM_TIPOS; i++) {
        fprintf(f, "%-10s %10d\n", nomeTipo(i), contagens[i]);
    }
    fprintf(f, "%-10s %10d\n", "Total", total);

    /* sem alugueres no intervalo nao ha tipo mais alugado */
    if (total == 0) {
        fprintf(f, "Nenhum aluguer nesse intervalo: nao ha tipo mais alugado.\n");
        return;
    }

    /* um so tipo com o maximo, ou varios empatados */
    if (empatados == 1) {
        fprintf(f, "Tipo mais alugado: ");
    } else {
        fprintf(f, "Tipos mais alugados (empate): ");
    }
    /* escreve o(s) tipo(s) com o maximo, separados por virgulas */
    for (i = 0; i < NUM_TIPOS; i++) {
        /* este tipo tem o maximo */
        if (contagens[i] == maximo) {
            fprintf(f, "%s%s", escritos > 0 ? ", " : "", nomeTipo(i));
            escritos++;
        }
    }
    fprintf(f, " (%d aluguer(es)%s)\n", maximo, empatados > 1 ? " cada" : "");
}

/* Funcionalidade 14: pede um intervalo de datas (as duas incluidas), mostra qual o tipo
   de bicicleta mais alugado nesse intervalo e oferece gravar (funcionalidade 16).
   Devolve 1 se mostrou o resultado, 0 se a entrada terminou antes. */
int mostrarTipoMaisAlugado(const ListaAlugueres *lista)
{
    time_t inicio = 0;
    time_t fim = 0;
    char nome[TAM_NOME_FICHEIRO] = "";
    FILE *f = NULL;

    /* valida o parametro recebido */
    if (lista == NULL) {
        return 0;
    }

    /* a entrada terminou antes de indicar as datas */
    if (!lerIntervaloDias(&inicio, &fim)) {
        return 0;
    }

    escreverTipoMaisAlugado(stdout, lista, inicio, fim);

    f = abrirFicheiroListagem(nome, TAM_NOME_FICHEIRO);
    /* o utilizador quis gravar e o ficheiro foi criado */
    if (f != NULL) {
        escreverTipoMaisAlugado(f, lista, inicio, fim);
        fecharFicheiroListagem(f, nome);
    }
    return 1;
}

/* ===================== Duracao media (funcionalidade 15) ===================== */

/* Escreve em f a duracao media, em minutos, dos alugueres ja terminados:
   uma linha por tipo de bicicleta e uma linha geral (todos os tipos).
   A duracao de um aluguer e o tempo real entre o levantamento e a devolucao
   (nao as horas faturadas). Os alugueres em curso e os cancelados nao contam. */
void escreverDuracaoMedia(FILE *f, const ListaAlugueres *lista)
{
    double somaMinutos[NUM_TIPOS] = {0.0};   /* soma das duracoes de cada tipo */
    int conta[NUM_TIPOS] = {0};              /* alugueres terminados de cada tipo */
    double somaGeral = 0.0;
    int contaGeral = 0;
    double minutos = 0.0;
    int tipo = TIPO_INVALIDO;
    int i = 0;

    /* sem destino ou sem lista nao ha nada para escrever */
    if (f == NULL || lista == NULL) {
        return;
    }

    /* soma as duracoes dos alugueres terminados, por tipo e no geral */
    for (i = 0; i < lista->num; i++) {
        tipo = lista->v[i].tipo;
        /* so contam os terminados, com tipo valido */
        if (lista->v[i].estado == ALUGUER_TERMINADO && tipo >= 0 && tipo < NUM_TIPOS) {
            minutos = difftime(lista->v[i].fim, lista->v[i].inicio) / SEGUNDOS_POR_MINUTO;
            somaMinutos[tipo] += minutos;
            conta[tipo]++;
            somaGeral += minutos;
            contaGeral++;
        }
    }

    fprintf(f, "\n===== Duracao media dos alugueres terminados =====\n");
    fprintf(f, "%-10s %12s %22s\n", "Tipo", "Terminados", "Duracao media (min)");
    /* uma linha por tipo; sem alugueres terminados nao ha media */
    for (i = 0; i < NUM_TIPOS; i++) {
        /* so ha media se houver pelo menos um aluguer terminado deste tipo */
        if (conta[i] > 0) {
            fprintf(f, "%-10s %12d %22.1f\n", nomeTipo(i), conta[i], somaMinutos[i] / conta[i]);
        } else {
            fprintf(f, "%-10s %12d %22s\n", nomeTipo(i), conta[i], "-");
        }
    }

    /* linha geral: media de todos os alugueres terminados */
    if (contaGeral > 0) {
        fprintf(f, "%-10s %12d %22.1f\n", "Geral", contaGeral, somaGeral / contaGeral);
    } else {
        fprintf(f, "%-10s %12d %22s\n", "Geral", contaGeral, "-");
        fprintf(f, "Ainda nao ha alugueres terminados.\n");
    }
}

/* Funcionalidade 15: mostra a duracao media, em minutos, dos alugueres ja terminados
   (geral e por tipo) e oferece gravar o resultado (funcionalidade 16).
   Devolve 1 se mostrou o resultado, 0 se a lista nao existir. */
int mostrarDuracaoMedia(const ListaAlugueres *lista)
{
    char nome[TAM_NOME_FICHEIRO] = "";
    FILE *f = NULL;

    /* valida o parametro recebido */
    if (lista == NULL) {
        return 0;
    }

    escreverDuracaoMedia(stdout, lista);

    f = abrirFicheiroListagem(nome, TAM_NOME_FICHEIRO);
    /* o utilizador quis gravar e o ficheiro foi criado */
    if (f != NULL) {
        escreverDuracaoMedia(f, lista);
        fecharFicheiroListagem(f, nome);
    }
    return 1;
}
