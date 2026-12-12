#include <stdio.h>
#include <string.h>
#include <time.h>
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
        /* o nome coincide com o tipo i */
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

/* Pede um numero inteiro ao utilizador ate ele escrever um valor entre min e max.
   Le a linha inteira com fgets, para que texto invalido (ex.: "abc") nao fique
   no buffer do teclado. Se a entrada terminar (EOF), devolve min. */
int lerInteiro(const char *pergunta, int min, int max)
{
    char linha[TAM_LINHA] = "";
    int valor = 0;
    char resto = ' ';   /* serve para detetar lixo depois do numero (ex.: "3x") */

    /* repete ate o valor ser valido */
    while (1) {
        printf("%s", pergunta);

        /* fim da entrada: nao ha mais nada para ler */
        if (fgets(linha, TAM_LINHA, stdin) == NULL) {
            return min;
        }

        /* aceita so um numero inteiro, sem mais nada na linha, dentro dos limites */
        if (sscanf(linha, "%d %c", &valor, &resto) == 1 && valor >= min && valor <= max) {
            return valor;
        }
        printf("Valor invalido. Introduza um numero entre %d e %d.\n", min, max);
    }
}

/* Escreve em texto a data/hora de um instante, no formato FORMATO_DATA.
   Se o instante for invalido, escreve "--". */
void formatarData(time_t instante, char texto[], int tamanho)
{
    struct tm *data = localtime(&instante);

    /* localtime falha para instantes invalidos */
    if (data == NULL || strftime(texto, tamanho, FORMATO_DATA, data) == 0) {
        snprintf(texto, tamanho, "--");
    }
}

/* Pede uma data/hora no formato dd/mm/aaaa hh:mm.
   Uma linha vazia (so Enter) significa "agora".
   So aceita datas que existam (ex.: rejeita 31/02 ou 25:00) e que nao sejam
   anteriores ao minuto de 'minimo'.
   Devolve 1 e guarda o instante em *resultado; devolve 0 se a entrada terminar (EOF). */
int lerDataHora(const char *pergunta, time_t minimo, time_t *resultado)
{
    char linha[TAM_LINHA] = "";
    char resto = ' ';          /* serve para detetar lixo depois da data */
    struct tm data = {0};      /* data escrita pelo utilizador, campo a campo */
    struct tm pedida = {0};    /* copia dos campos, para comparar depois do mktime */
    time_t instante = 0;
    time_t inicioMinuto = minimo - (minimo % SEGUNDOS_POR_MINUTO);   /* minimo sem os segundos */

    /* valida o parametro onde se guarda o resultado */
    if (resultado == NULL) {
        return 0;
    }

    /* repete ate a data ser valida */
    while (1) {
        printf("%s", pergunta);

        /* fim da entrada: nao ha mais nada para ler */
        if (fgets(linha, TAM_LINHA, stdin) == NULL) {
            return 0;
        }

        /* linha vazia: usa a data/hora atual */
        if (linha[0] == '\n' || linha[0] == '\r') {
            *resultado = time(NULL);
            return 1;
        }

        /* tem de ter exatamente os 5 numeros, sem mais nada */
        if (sscanf(linha, "%d/%d/%d %d:%d %c", &data.tm_mday, &data.tm_mon, &data.tm_year,
                   &data.tm_hour, &data.tm_min, &resto) != CAMPOS_DATA) {
            printf("Formato invalido. Use dd/mm/aaaa hh:mm (ou Enter para agora).\n");
            continue;
        }

        /* converte para o formato da struct tm (mes 0 a 11, ano desde 1900) */
        data.tm_mon -= MES_BASE_TM;
        data.tm_year -= ANO_BASE_TM;
        data.tm_sec = 0;
        data.tm_isdst = -1;   /* deixa o sistema decidir se e hora de verao */
        pedida = data;

        instante = mktime(&data);
        /* o mktime "corrige" datas impossiveis (ex.: 31/02 passa a 03/03);
           se algum campo mudou, a data escrita nao existia */
        if (instante == (time_t) -1 || data.tm_mday != pedida.tm_mday ||
            data.tm_mon != pedida.tm_mon || data.tm_year != pedida.tm_year ||
            data.tm_hour != pedida.tm_hour || data.tm_min != pedida.tm_min) {
            printf("Essa data/hora nao existe.\n");
            continue;
        }

        /* nao pode ser anterior ao minimo pedido */
        if (instante < inicioMinuto) {
            printf("A data/hora nao pode ser anterior ao inicio do aluguer.\n");
            continue;
        }

        *resultado = instante;
        return 1;
    }
}
