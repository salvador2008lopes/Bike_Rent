#include <stdio.h>
#include "../include/constantes.h"
#include "../include/ficheiros.h"
#include "../include/utils.h"

/* Funcionalidade 1: le a frota inicial do ficheiro de texto para o vetor frota.
   Formato de cada linha: <id>\t<tipo>\t<estado>
   So carrega ate CAPACIDADE_MAX bicicletas; as restantes sao ignoradas com aviso.
   Devolve 1 se correu bem, 0 se nao foi possivel abrir o ficheiro. */
int lerBicicletasTxt(const char *nomeFicheiro, Bicicleta frota[], int *numBicicletas)
{
    FILE *f = NULL;
    char linha[TAM_LINHA] = "";
    char nome[TAM_TIPO] = "";
    int id = 0;
    char estado = ' ';
    int tipo = TIPO_INVALIDO;
    int numLinha = 0;
    int ignoradas = 0;    /* bicicletas validas que nao couberam (excedem CAPACIDADE_MAX) */

    *numBicicletas = 0;

    f = fopen(nomeFicheiro, "r");
    /* ficheiro nao existe ou nao pode ser aberto */
    if (f == NULL) {
        printf("Erro: nao foi possivel abrir %s\n", nomeFicheiro);
        return 0;
    }

    /* le o ficheiro linha a linha */
    while (fgets(linha, TAM_LINHA, f) != NULL) {
        numLinha++;

        /* ignora o cabecalho (<id> <tipo> <estado>) e linhas vazias ou mal formadas */
        if (linha[0] == '<' || sscanf(linha, "%d %9s %c", &id, nome, &estado) != 3) {
            continue;
        }

        tipo = tipoParaIndice(nome);
        /* valida os 3 campos da linha */
        if (id <= 0 || tipo == TIPO_INVALIDO || !estadoValido(estado)) {
            printf("Aviso: linha %d invalida, foi ignorada.\n", numLinha);
            continue;
        }

        /* frota cheia: conta a bicicleta como ignorada */
        if (*numBicicletas >= CAPACIDADE_MAX) {
            ignoradas++;
            continue;
        }

        frota[*numBicicletas].id = id;
        frota[*numBicicletas].tipo = tipo;
        frota[*numBicicletas].estado = estado;
        (*numBicicletas)++;
    }

    fclose(f);

    /* avisa o utilizador se houve bicicletas a mais */
    if (ignoradas > 0) {
        printf("Aviso: a capacidade maxima e %d bicicletas. %d bicicletas foram ignoradas.\n",
               CAPACIDADE_MAX, ignoradas);
    }
    return 1;
}

/* Funcionalidade 2: le o tarifario do ficheiro de texto.
   Formato de cada linha: <tipo>\t<precoHora>\t<precoDia>
   O preco de cada tipo fica na posicao tarifario[indice do tipo].
   Devolve 1 se todos os tipos ficaram com preco, 0 caso contrario. */
int lerTarifarioTxt(const char *nomeFicheiro, Tarifa tarifario[])
{
    FILE *f = NULL;
    char linha[TAM_LINHA] = "";
    char nome[TAM_TIPO] = "";
    float precoHora = 0.0f;
    float precoDia = 0.0f;
    int tipo = TIPO_INVALIDO;
    int numLinha = 0;
    int i = 0;

    /* comeca com todos os precos a 0 (= tipo sem preco) */
    for (i = 0; i < NUM_TIPOS; i++) {
        tarifario[i].precoHora = 0.0f;
        tarifario[i].precoDia = 0.0f;
    }

    f = fopen(nomeFicheiro, "r");
    /* ficheiro nao existe ou nao pode ser aberto */
    if (f == NULL) {
        printf("Erro: nao foi possivel abrir %s\n", nomeFicheiro);
        return 0;
    }

    /* le o ficheiro linha a linha */
    while (fgets(linha, TAM_LINHA, f) != NULL) {
        numLinha++;

        /* ignora o cabecalho e linhas vazias ou mal formadas */
        if (linha[0] == '<' || sscanf(linha, "%9s %f %f", nome, &precoHora, &precoDia) != 3) {
            continue;
        }

        tipo = tipoParaIndice(nome);
        /* valida o tipo e os precos */
        if (tipo == TIPO_INVALIDO || precoHora <= 0 || precoDia <= 0) {
            printf("Aviso: linha %d do tarifario invalida, foi ignorada.\n", numLinha);
            continue;
        }

        tarifario[tipo].precoHora = precoHora;
        tarifario[tipo].precoDia = precoDia;
    }

    fclose(f);

    /* confirma que todos os tipos ficaram com preco */
    for (i = 0; i < NUM_TIPOS; i++) {
        if (tarifario[i].precoHora <= 0) {
            printf("Erro: o tipo %s nao tem preco no tarifario.\n", nomeTipo(i));
            return 0;
        }
    }
    return 1;
}
