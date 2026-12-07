#ifndef CONSTANTES_H
#define CONSTANTES_H

/* ---- Parametros do grupo (NN = 84) ---- */
#define NN 84
#define CAPACIDADE_MAX 70           /* 30 + (NN % 5) * 10 : numero maximo de bicicletas */
#define LIMIAR_DIARIO 6             /* 6 + (NN % 3) : horas a partir das quais se cobra ao dia */
#define DESCONTO_LONGA_DURACAO 5    /* 5 + (NN % 4) * 5 : desconto em % */

/* ---- Ficheiros de instalacao ---- */
#define FICH_BICICLETAS_TXT "dados/Bicicletas_instalacao.txt"
#define FICH_TARIFARIO_TXT  "dados/Tarifario_instalacao.txt"

/* ---- Ficheiros binarios (persistencia entre sessoes) ---- */
#define FICH_BICICLETAS_BIN "dados/bicicletas.bin"
#define FICH_TARIFARIO_BIN  "dados/tarifario.bin"

/* ---- Tipos de bicicleta (indices usados no campo tipo) ---- */
#define NUM_TIPOS 4
#define TIPO_BTT 0
#define TIPO_ESTRADA 1
#define TIPO_ELETRICA 2
#define TIPO_INFANTIL 3
#define TIPO_INVALIDO -1

/* ---- Estados de uma bicicleta ---- */
#define ESTADO_DISPONIVEL 'D'
#define ESTADO_ALUGADA 'A'
#define ESTADO_MANUTENCAO 'M'

/* ---- Tamanhos de strings ---- */
#define TAM_TIPO 10      /* maior nome de tipo e "ELETRICA"/"INFANTIL" (8) + '\0' */
#define TAM_LINHA 100    /* tamanho maximo de uma linha lida dos ficheiros .txt */

#endif
