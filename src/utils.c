#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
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

    /* sem nome nao ha tipo */
    if (nome == NULL) {
        return TIPO_INVALIDO;
    }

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

/* Devolve 1 se o estado de um aluguer for 'C', 'T' ou 'X', 0 caso contrario */
int estadoAluguerValido(char estado)
{
    return estado == ALUGUER_EM_CURSO || estado == ALUGUER_TERMINADO || estado == ALUGUER_CANCELADO;
}

/* Le uma linha do teclado para 'linha' (com fgets).
   Se a linha escrita for maior do que o vetor, descarta o resto, para que
   nao seja lido como se fosse a resposta seguinte.
   Devolve 1 se leu uma linha, 0 se a entrada terminou (EOF). */
int lerLinha(char linha[], int tamanho)
{
    int c = 0;

    /* valida os parametros */
    if (linha == NULL || tamanho <= 0) {
        return 0;
    }

    /* fim da entrada: nao ha mais nada para ler */
    if (fgets(linha, tamanho, stdin) == NULL) {
        return 0;
    }

    /* sem '\n' no fim, a linha nao coube toda: descarta o resto ate ao fim da linha */
    if (strchr(linha, '\n') == NULL) {
        /* le e deita fora caracteres ate ao fim da linha (ou da entrada) */
        do {
            c = getchar();
        } while (c != '\n' && c != EOF);
    }
    return 1;
}

/* Pede um numero inteiro ao utilizador ate ele escrever um valor entre min e max.
   Le a linha inteira (lerLinha), para que texto invalido (ex.: "abc") nao fique
   no buffer do teclado, e converte-a com strtol, que (ao contrario do sscanf com %d)
   deteta numeros grandes demais (errno = ERANGE).
   Se a entrada terminar (EOF), devolve min. */
int lerInteiro(const char *pergunta, int min, int max)
{
    char linha[TAM_LINHA] = "";
    char *fim = NULL;   /* onde o strtol parou de ler o numero */
    long valor = 0;

    /* valida os parametros */
    if (pergunta == NULL || min > max) {
        return min;
    }

    /* repete ate o valor ser valido */
    while (1) {
        printf("%s", pergunta);

        /* fim da entrada: nao ha mais nada para ler */
        if (!lerLinha(linha, TAM_LINHA)) {
            return min;
        }

        errno = 0;
        valor = strtol(linha, &fim, BASE_DECIMAL);
        /* depois do numero so pode haver espacos (ou o '\n'). Se o strtol nao leu nenhum
           numero (fim == linha, ex.: so Enter), nao avanca, para a linha ser recusada */
        while (fim != linha && isspace((unsigned char) *fim)) {
            fim++;
        }

        /* tem de ter lido um numero, sem mais nada, sem exceder o long, dentro dos limites */
        if (fim != linha && *fim == '\0' && errno != ERANGE && valor >= min && valor <= max) {
            return (int) valor;
        }
        printf("Valor invalido. Introduza um numero entre %d e %d.\n", min, max);
    }
}

/* Escreve em texto a data/hora de um instante, no formato FORMATO_DATA.
   Se o instante for invalido, escreve "--". */
void formatarData(time_t instante, char texto[], int tamanho)
{
    struct tm *data = NULL;

    /* sem onde escrever nao ha nada a fazer */
    if (texto == NULL || tamanho <= 0) {
        return;
    }

    data = localtime(&instante);
    /* localtime falha para instantes invalidos */
    if (data == NULL || strftime(texto, tamanho, FORMATO_DATA, data) == 0) {
        snprintf(texto, tamanho, "--");
    }
}

/* Pede uma resposta de uma so letra ate o utilizador escrever uma das letras
   de 'validas' (maiusculas e minusculas sao aceites).
   Devolve a letra escolhida (em minuscula) ou SEM_RESPOSTA se a entrada terminar. */
char lerLetra(const char *pergunta, const char *validas)
{
    char linha[TAM_LINHA] = "";
    char letra = ' ';
    char resto = ' ';   /* serve para detetar mais texto depois da letra (ex.: "sim") */

    /* valida os parametros */
    if (pergunta == NULL || validas == NULL) {
        return SEM_RESPOSTA;
    }

    /* repete ate a resposta ser valida */
    while (1) {
        printf("%s", pergunta);

        /* fim da entrada: nao ha mais nada para ler */
        if (!lerLinha(linha, TAM_LINHA)) {
            return SEM_RESPOSTA;
        }

        /* aceita so uma letra, sem mais nada na linha, que esteja entre as validas */
        if (sscanf(linha, " %c %c", &letra, &resto) == 1) {
            letra = (char) tolower((unsigned char) letra);
            /* a letra e uma das opcoes aceites */
            if (strchr(validas, letra) != NULL) {
                return letra;
            }
        }
        printf("Resposta invalida. Opcoes: %s\n", validas);
    }
}

/* Converte uma data/hora escrita pelo utilizador (dia, mes 1 a 12, ano, hora, minuto)
   no instante correspondente (time_t), na hora local.
   Devolve 1 se a data/hora existe; 0 se nao existe (ex.: 31/02, 25:00, ou a hora
   que nao existe na mudanca para a hora de verao). */
static int criarInstante(int dia, int mes, int ano, int hora, int minuto, time_t *resultado)
{
    struct tm data = {0};      /* campos usados pelo mktime */
    time_t instante = 0;

    /* valida o parametro onde se guarda o resultado */
    if (resultado == NULL) {
        return 0;
    }

    /* converte para o formato da struct tm (mes 0 a 11, ano desde 1900) */
    data.tm_mday = dia;
    data.tm_mon = mes - MES_BASE_TM;
    data.tm_year = ano - ANO_BASE_TM;
    data.tm_hour = hora;
    data.tm_min = minuto;
    data.tm_sec = 0;
    data.tm_isdst = -1;   /* deixa o sistema decidir se e hora de verao */

    instante = mktime(&data);
    /* o mktime "corrige" datas impossiveis (ex.: 31/02 passa a 03/03);
       se algum campo mudou, a data escrita nao existia */
    if (instante == (time_t) -1 || data.tm_mday != dia || data.tm_mon != mes - MES_BASE_TM ||
        data.tm_year != ano - ANO_BASE_TM || data.tm_hour != hora || data.tm_min != minuto) {
        return 0;
    }

    *resultado = instante;
    return 1;
}

/* Pede uma data/hora no formato dd/mm/aaaa hh:mm.
   Uma linha vazia (so Enter) significa "agora".
   So aceita datas que existam (ex.: rejeita 31/02 ou 25:00) e que estejam entre
   'minimo' e 'maximo' (os dois incluidos; minimo = 0 significa sem minimo).
   O 'maximo' e normalmente o instante atual; o Enter (agora) nunca e recusado por ele,
   porque entre a pergunta e a resposta passam alguns segundos.
   Como o utilizador so escreve ate ao minuto, uma data no mesmo minuto de 'minimo'
   e aceite e passa a ser exatamente 'minimo'.
   Devolve 1 e guarda o instante em *resultado; devolve 0 se a entrada terminar (EOF). */
int lerDataHora(const char *pergunta, time_t minimo, time_t maximo, time_t *resultado)
{
    char linha[TAM_LINHA] = "";
    char resto = ' ';          /* serve para detetar lixo depois da data */
    char texto[TAM_DATA] = "";
    int dia = 0, mes = 0, ano = 0, hora = 0, minuto = 0;   /* campos escritos pelo utilizador */
    time_t instante = 0;
    int agora = 0;             /* 1 se o utilizador carregou so em Enter */
    time_t inicioMinuto = minimo - (minimo % SEGUNDOS_POR_MINUTO);   /* minimo sem os segundos */

    /* valida os parametros: onde guardar o resultado */
    if (pergunta == NULL || resultado == NULL) {
        return 0;
    }
    /* intervalo impossivel (so acontece se o relogio do computador tiver andado para tras) */
    if (maximo < minimo) {
        formatarData(minimo, texto, TAM_DATA);
        printf("Erro: nao e possivel indicar uma data a partir de %s "
               "(verifique a data/hora do computador).\n", texto);
        return 0;
    }

    /* repete ate a data ser valida */
    while (1) {
        printf("%s", pergunta);

        /* fim da entrada: nao ha mais nada para ler */
        if (!lerLinha(linha, TAM_LINHA)) {
            return 0;
        }

        agora = (linha[0] == '\n' || linha[0] == '\r');

        /* linha vazia: usa a data/hora atual */
        if (agora) {
            instante = time(NULL);
        }
        /* tem de ter exatamente os 5 numeros, sem mais nada */
        else if (sscanf(linha, "%d/%d/%d %d:%d %c", &dia, &mes, &ano, &hora, &minuto,
                        &resto) != CAMPOS_DATA) {
            printf("Formato invalido. Use dd/mm/aaaa hh:mm (ou Enter para agora).\n");
            continue;
        }
        /* os numeros estao bem escritos, mas a data/hora tem de existir */
        else if (!criarInstante(dia, mes, ano, hora, minuto, &instante)) {
            printf("Essa data/hora nao existe.\n");
            continue;
        }

        /* nao pode ser anterior ao minuto do minimo */
        if (instante < inicioMinuto) {
            formatarData(minimo, texto, TAM_DATA);
            printf("A data/hora nao pode ser anterior a %s.\n", texto);
            continue;
        }
        /* nao pode ser posterior ao maximo (ex.: uma data no futuro) */
        if (!agora && instante > maximo) {
            formatarData(maximo, texto, TAM_DATA);
            printf("A data/hora nao pode ser posterior a %s.\n", texto);
            continue;
        }

        /* no mesmo minuto do minimo, mas uns segundos antes: fica igual ao minimo */
        if (instante < minimo) {
            instante = minimo;
        }

        *resultado = instante;
        return 1;
    }
}

/* Escreve em texto o dia de um instante, no formato FORMATO_DIA (dd/mm/aaaa).
   Se o instante for invalido, escreve "--". */
void formatarDia(time_t instante, char texto[], int tamanho)
{
    struct tm *data = NULL;

    /* sem onde escrever nao ha nada a fazer */
    if (texto == NULL || tamanho <= 0) {
        return;
    }

    data = localtime(&instante);
    /* localtime falha para instantes invalidos */
    if (data == NULL || strftime(texto, tamanho, FORMATO_DIA, data) == 0) {
        snprintf(texto, tamanho, "--");
    }
}

/* Recebe o instante do inicio de um dia (00:00) e devolve o inicio do dia seguinte.
   Usa o mktime (dia + 1) em vez de somar 24 h, porque nos dias de mudanca da hora
   de verao um dia tem 23 ou 25 horas. */
time_t inicioDiaSeguinte(time_t inicioDia)
{
    struct tm *data = localtime(&inicioDia);
    struct tm seguinte = {0};

    /* instante invalido: nao ha dia seguinte */
    if (data == NULL) {
        return (time_t) -1;
    }

    seguinte = *data;
    seguinte.tm_mday++;        /* o mktime acerta o mes e o ano (ex.: 32/01 passa a 01/02) */
    seguinte.tm_hour = 0;
    seguinte.tm_min = 0;
    seguinte.tm_sec = 0;
    seguinte.tm_isdst = -1;
    return mktime(&seguinte);
}

/* Pede um dia no formato dd/mm/aaaa (Enter = hoje).
   Guarda em *resultado o instante do inicio desse dia (00:00).
   Devolve 1 se leu um dia valido; 0 se a entrada terminar (EOF). */
int lerDia(const char *pergunta, time_t *resultado)
{
    char linha[TAM_LINHA] = "";
    char resto = ' ';          /* serve para detetar lixo depois da data */
    int dia = 0, mes = 0, ano = 0;
    time_t agora = 0;
    struct tm *hoje = NULL;

    /* valida os parametros */
    if (pergunta == NULL || resultado == NULL) {
        return 0;
    }

    /* repete ate o dia ser valido */
    while (1) {
        printf("%s", pergunta);

        /* fim da entrada: nao ha mais nada para ler */
        if (!lerLinha(linha, TAM_LINHA)) {
            return 0;
        }

        /* linha vazia: usa o dia de hoje */
        if (linha[0] == '\n' || linha[0] == '\r') {
            agora = time(NULL);
            hoje = localtime(&agora);
            /* nao deve falhar para o instante atual */
            if (hoje == NULL) {
                return 0;
            }
            dia = hoje->tm_mday;
            mes = hoje->tm_mon + MES_BASE_TM;
            ano = hoje->tm_year + ANO_BASE_TM;
        }
        /* tem de ter exatamente os 3 numeros, sem mais nada */
        else if (sscanf(linha, "%d/%d/%d %c", &dia, &mes, &ano, &resto) != CAMPOS_DIA) {
            printf("Formato invalido. Use dd/mm/aaaa (ou Enter para hoje).\n");
            continue;
        }

        /* o dia tem de existir (o inicio do dia e as 00:00) */
        if (!criarInstante(dia, mes, ano, 0, 0, resultado)) {
            printf("Esse dia nao existe.\n");
            continue;
        }
        return 1;
    }
}

/* Pede o nome de um ficheiro de texto ate ser valido:
   - tira os espacos no inicio e no fim;
   - nao pode ficar vazio nem ter CARACTERES_PROIBIDOS (assim o ficheiro fica sempre
     na pasta do programa e o nome serve em Windows e em Mac);
   - se nao acabar em ".txt", acrescenta-o (assim nunca se escreve por cima de um
     ficheiro do programa, como o codigo-fonte ou os .bin);
   - o nome final tem de caber em 'tamanho' caracteres (com o '\0').
   Devolve 1 e guarda o nome em 'nome'; devolve 0 se a entrada terminar (EOF). */
int lerNomeFicheiro(const char *pergunta, char nome[], int tamanho)
{
    char linha[TAM_LINHA] = "";
    int inicio = 0;       /* posicao do primeiro caracter que nao e espaco */
    int fim = 0;          /* posicao a seguir ao ultimo caracter que nao e espaco */
    int comprimento = 0;
    int extensao = (int) strlen(EXTENSAO_TXT);
    int temExtensao = 0;  /* 1 se o nome ja acaba em ".txt" (maiusculas ou minusculas) */
    int i = 0;

    /* valida os parametros */
    if (pergunta == NULL || nome == NULL || tamanho <= extensao + 1) {
        return 0;
    }

    /* repete ate o nome ser valido */
    while (1) {
        printf("%s", pergunta);

        /* fim da entrada: nao ha mais nada para ler */
        if (!lerLinha(linha, TAM_LINHA)) {
            return 0;
        }

        /* tira os espacos (e o '\n') do inicio e do fim da linha */
        inicio = 0;
        fim = (int) strlen(linha);
        /* avanca o inicio enquanto houver espacos */
        while (inicio < fim && isspace((unsigned char) linha[inicio])) {
            inicio++;
        }
        /* recua o fim enquanto houver espacos ou mudancas de linha */
        while (fim > inicio && isspace((unsigned char) linha[fim - 1])) {
            fim--;
        }
        linha[fim] = '\0';
        comprimento = fim - inicio;

        /* o nome nao pode ficar vazio */
        if (comprimento == 0) {
            printf("O nome nao pode ficar vazio.\n");
            continue;
        }

        /* nao pode ter caracteres proibidos */
        if (strpbrk(&linha[inicio], CARACTERES_PROIBIDOS) != NULL) {
            printf("O nome nao pode ter nenhum destes caracteres: %s\n", CARACTERES_PROIBIDOS);
            continue;
        }

        /* verifica se ja acaba em ".txt", sem distinguir maiusculas de minusculas */
        temExtensao = 0;
        /* so pode ter a extensao se for mais comprido do que ela */
        if (comprimento > extensao) {
            temExtensao = 1;
            /* compara letra a letra as ultimas letras com ".txt" */
            for (i = 0; i < extensao; i++) {
                /* esta letra nao coincide */
                if (tolower((unsigned char) linha[fim - extensao + i]) != EXTENSAO_TXT[i]) {
                    temExtensao = 0;
                }
            }
        }

        /* o nome final (com a extensao, se for acrescentada) tem de caber */
        if (comprimento + (temExtensao ? 0 : extensao) >= tamanho) {
            printf("O nome e demasiado comprido (maximo %d caracteres).\n",
                   tamanho - 1 - extensao);
            continue;
        }

        strcpy(nome, &linha[inicio]);
        /* acrescenta ".txt" se o utilizador nao o escreveu */
        if (!temExtensao) {
            strcat(nome, EXTENSAO_TXT);
        }
        return 1;
    }
}
