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
#define FICH_ALUGUERES_BIN  "dados/alugueres.bin"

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

/* ---- Motivos de manutencao (funcionalidade 9) ---- */
#define MOTIVO_AVARIA 'a'
#define MOTIVO_REVISAO 'r'      /* revisao periodica */
#define MOTIVO_OUTRO 'o'
#define MOTIVO_NENHUM '-'       /* bicicleta que nao esta em manutencao */
#define MOTIVOS_VALIDOS "aro"   /* letras aceites ao marcar uma manutencao */

/* ---- Estados de um aluguer ---- */
#define ALUGUER_EM_CURSO 'C'
#define ALUGUER_TERMINADO 'T'
#define ALUGUER_CANCELADO 'X'

/* ---- Alugueres ---- */
#define PRIMEIRO_ALUGUER 1   /* numero dado ao primeiro aluguer */
#define BLOCO_ALUGUERES 10   /* quantas posicoes o vetor de alugueres cresce de cada vez */
#define NAO_ENCONTRADO -1    /* indice devolvido quando uma procura falha */
#define FALHA_MEMORIA -1     /* devolvido por criarAlugueresEmFalta quando falta memoria */
#define SEM_DISPONIBILIDADE ((time_t) -1)   /* nao ha nenhuma bicicleta disponivel desse tipo */

/* ---- Tempo e regra de precos ---- */
#define SEGUNDOS_POR_MINUTO 60
#define MINUTOS_POR_HORA 60
#define SEGUNDOS_POR_HORA 3600
#define HORAS_POR_DIA 24
#define HORAS_MINIMAS 1          /* qualquer aluguer paga pelo menos 1 hora */
#define HORAS_MIN_DESCONTO 4     /* a partir de 4 h (e abaixo do LIMIAR_DIARIO) ha desconto */
#define PERCENTAGEM_TOTAL 100.0f /* 100 %, para converter o desconto em fracao */
#define CENTIMOS_POR_EURO 100    /* para arredondar os valores ao centimo */
#define MEIO_CENTIMO 0.5         /* somado antes de cortar as casas decimais (arredonda) */

/* ---- Conversao de datas (struct tm) ---- */
#define ANO_BASE_TM 1900   /* tm_year conta os anos a partir de 1900 */
#define MES_BASE_TM 1      /* tm_mon vai de 0 a 11; o utilizador escreve 1 a 12 */
#define CAMPOS_DATA 5      /* dia, mes, ano, hora e minuto */
#define CAMPOS_DIA 3       /* dia, mes e ano */
#define BASE_DECIMAL 10    /* base usada pelo strtol para ler numeros escritos pelo utilizador */

/* ---- Opcoes do menu principal ---- */
#define OPCAO_SAIR 0
#define OPCAO_LEVANTAMENTO 1
#define OPCAO_DEVOLUCAO 2
#define OPCAO_CONSULTA 3
#define OPCAO_CANCELAMENTO 4
#define OPCAO_MANUTENCAO 5
#define OPCAO_LISTAR_BICICLETAS 6
#define OPCAO_ALUGUERES_DIA 7
#define OPCAO_ALUGUERES_EM_CURSO 8
#define OPCAO_TOTAL_FATURADO 9
#define OPCAO_TIPO_MAIS_ALUGADO 10
#define OPCAO_DURACAO_MEDIA 11
#define OPCAO_GRAVAR 12
#define OPCAO_MAX OPCAO_GRAVAR   /* maior opcao valida (aumenta com novas funcionalidades) */

/* ---- Submenus ---- */
#define OPCAO_VOLTAR 0          /* 0 = voltar ao menu anterior sem fazer nada */
#define OPCAO_MARCAR_MANUT 1    /* submenu de manutencao: marcar */
#define OPCAO_REVERTER_MANUT 2  /* submenu de manutencao: reverter */

/* ---- Respostas por letra ---- */
#define RESPOSTA_SIM 's'
#define RESPOSTA_NAO 'n'
#define RESPOSTAS_SIM_NAO "sn"
#define PAGINA_SEGUINTE 's'
#define PAGINA_ANTERIOR 'a'
#define PAGINA_SAIR 'v'
#define SEM_RESPOSTA '\0'       /* devolvido por lerLetra quando a entrada termina */

/* ---- Listagens ---- */
#define LINHAS_POR_PAGINA 10    /* bicicletas mostradas em cada pagina (funcionalidade 10) */

/* ---- Gravacao de listagens em ficheiros de texto (funcionalidade 16) ---- */
#define TAM_NOME_FICHEIRO 64    /* nome escolhido pelo utilizador, ja com ".txt", + '\0' */
#define EXTENSAO_TXT ".txt"     /* extensao acrescentada ao nome se o utilizador nao a escrever */
#define CARACTERES_PROIBIDOS "/\\:*?\"<>|"   /* nao aceites no nome (pastas e caracteres
                                                   invalidos no Windows/Mac) */

/* ---- Leitura dos ficheiros de instalacao (.txt) ---- */
#define INICIO_CABECALHO '<'   /* a linha de cabecalho comeca por '<' (ex.: <id> <tipo> <estado>) */
#define CAMPOS_BICICLETA 3     /* id, tipo e estado */
#define CAMPOS_TARIFA 3        /* tipo, preco por hora e preco por dia */

/* ---- Tamanhos de strings ---- */
#define TAM_TIPO 10      /* maior nome de tipo e "ELETRICA"/"INFANTIL" (8) + '\0' */
#define TAM_LINHA 100    /* tamanho maximo de uma linha lida dos ficheiros .txt */
#define TAM_OPCOES 10   /* letras aceites numa pergunta (ex.: "sav") + '\0' */
#define TAM_CAMPO 32    /* texto de um campo numerico de uma tabela (duracao, valor) */
#define TAM_DATA 20      /* "dd/mm/aaaa hh:mm" (16) + '\0', com folga */
#define FORMATO_DATA "%d/%m/%Y %H:%M"   /* formato das datas mostradas (strftime) */
#define FORMATO_DIA "%d/%m/%Y"          /* formato dos dias mostrados (strftime) */

#endif
