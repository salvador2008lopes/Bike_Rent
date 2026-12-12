#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "../include/constantes.h"
#include "../include/ficheiros.h"
#include "../include/utils.h"

/* Devolve 1 se a linha so tiver espacos (ou estiver vazia), 0 caso contrario */
static int linhaEmBranco(const char *linha)
{
    int i = 0;

    /* percorre a linha ate encontrar um caracter que nao seja espaco */
    for (i = 0; linha[i] != '\0'; i++) {
        /* encontrou texto: a linha nao esta em branco */
        if (!isspace((unsigned char) linha[i])) {
            return 0;
        }
    }
    return 1;
}

/* Le uma linha de um ficheiro de texto para 'linha' (com fgets).
   Se a linha do ficheiro for maior do que o vetor, descarta o resto ate ao fim da
   linha e devolve -1 (linha demasiado comprida), para o resto nao ser lido como se
   fosse outra linha. Devolve 1 se leu uma linha inteira e 0 no fim do ficheiro. */
static int lerLinhaFicheiro(FILE *f, char linha[], int tamanho)
{
    int c = 0;

    /* fim do ficheiro: nao ha mais linhas */
    if (fgets(linha, tamanho, f) == NULL) {
        return 0;
    }

    /* sem '\n' e sem ter chegado ao fim do ficheiro: a linha nao coube toda */
    if (strchr(linha, '\n') == NULL && !feof(f)) {
        /* le e deita fora o resto da linha */
        do {
            c = fgetc(f);
        } while (c != '\n' && c != EOF);
        return -1;
    }
    return 1;
}

/* Funcionalidade 1: le a frota inicial do ficheiro de texto para o vetor frota.
   Formato de cada linha: <id>\t<tipo>\t<estado>
   So carrega ate CAPACIDADE_MAX bicicletas; as restantes sao ignoradas com aviso.
   Linhas invalidas e numeros de bicicleta repetidos sao ignorados com aviso.
   Devolve 1 se correu bem; 0 se nao foi possivel abrir o ficheiro ou se
   nao ficou nenhuma bicicleta valida. */
int lerBicicletasTxt(const char *nomeFicheiro, Bicicleta frota[], int *numBicicletas)
{
    FILE *f = NULL;
    char linha[TAM_LINHA] = "";
    char nome[TAM_TIPO] = "";
    int id = 0;
    char estado = ' ';
    char resto = ' ';     /* serve para detetar texto a mais depois dos 3 campos */
    int tipo = TIPO_INVALIDO;
    int numLinha = 0;
    int lida = 0;         /* resultado de lerLinhaFicheiro (1 = linha, -1 = comprida demais) */
    int ignoradas = 0;    /* bicicletas validas que nao couberam (excedem CAPACIDADE_MAX) */
    time_t agora = time(NULL);   /* instante da instalacao */

    /* valida os parametros recebidos */
    if (nomeFicheiro == NULL || frota == NULL || numBicicletas == NULL) {
        return 0;
    }
    *numBicicletas = 0;

    f = fopen(nomeFicheiro, "r");
    /* ficheiro nao existe ou nao pode ser aberto */
    if (f == NULL) {
        printf("Erro: nao foi possivel abrir %s\n", nomeFicheiro);
        return 0;
    }

    /* le o ficheiro linha a linha */
    while ((lida = lerLinhaFicheiro(f, linha, TAM_LINHA)) != 0) {
        numLinha++;

        /* ignora o cabecalho (<id> <tipo> <estado>) e as linhas em branco */
        if (lida == 1 && (linha[0] == INICIO_CABECALHO || linhaEmBranco(linha))) {
            continue;
        }

        /* linha comprida demais, ou sem exatamente os 3 campos (o %9s nao deixa passar
           do tamanho de nome, TAM_TIPO - 1; o ultimo %c apanha texto a mais no fim) */
        if (lida < 0 || sscanf(linha, "%d %9s %c %c", &id, nome, &estado, &resto) != CAMPOS_BICICLETA) {
            printf("Aviso: linha %d mal formada, foi ignorada.\n", numLinha);
            continue;
        }

        tipo = tipoParaIndice(nome);
        /* valida os 3 campos da linha */
        if (id <= 0 || tipo == TIPO_INVALIDO || !estadoValido(estado)) {
            printf("Aviso: linha %d invalida, foi ignorada.\n", numLinha);
            continue;
        }

        /* cada bicicleta e identificada pelo seu numero: nao pode haver repetidos */
        if (procurarBicicletaPorId(frota, *numBicicletas, id) != NAO_ENCONTRADO) {
            printf("Aviso: linha %d repete a bicicleta %d, foi ignorada.\n", numLinha, id);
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
        /* o ficheiro nao diz porque uma bicicleta esta em manutencao: fica 'outro' */
        frota[*numBicicletas].motivo = (estado == ESTADO_MANUTENCAO) ? MOTIVO_OUTRO : MOTIVO_NENHUM;
        /* nao se sabe desde quando as bicicletas disponiveis (ou em manutencao) estao
           assim: fica 0 = "desde sempre", o que permite registar levantamentos com data
           anterior a instalacao. As alugadas ficam alugadas desde a instalacao, que e
           o inicio do aluguer criado para elas (criarAlugueresEmFalta). */
        frota[*numBicicletas].desde = (estado == ESTADO_ALUGADA) ? agora : 0;
        (*numBicicletas)++;
    }

    fclose(f);

    /* avisa o utilizador se houve bicicletas a mais */
    if (ignoradas > 0) {
        printf("Aviso: a capacidade maxima e %d bicicletas. %d bicicletas foram ignoradas.\n",
               CAPACIDADE_MAX, ignoradas);
    }

    /* sem nenhuma bicicleta valida a loja nao pode funcionar */
    if (*numBicicletas == 0) {
        printf("Erro: %s nao tem nenhuma bicicleta valida.\n", nomeFicheiro);
        return 0;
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
    char resto = ' ';     /* serve para detetar texto a mais depois dos 3 campos */
    int tipo = TIPO_INVALIDO;
    int numLinha = 0;
    int lida = 0;         /* resultado de lerLinhaFicheiro (1 = linha, -1 = comprida demais) */
    int i = 0;

    /* valida os parametros recebidos */
    if (nomeFicheiro == NULL || tarifario == NULL) {
        return 0;
    }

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
    while ((lida = lerLinhaFicheiro(f, linha, TAM_LINHA)) != 0) {
        numLinha++;

        /* ignora o cabecalho (<tipo> <precoHora> <precoDia>) e as linhas em branco */
        if (lida == 1 && (linha[0] == INICIO_CABECALHO || linhaEmBranco(linha))) {
            continue;
        }

        /* linha comprida demais, ou sem exatamente os 3 campos (ex.: preco escrito com
           virgula); o %c apanha texto a mais no fim da linha */
        if (lida < 0 ||
            sscanf(linha, "%9s %f %f %c", nome, &precoHora, &precoDia, &resto) != CAMPOS_TARIFA) {
            printf("Aviso: linha %d do tarifario mal formada, foi ignorada.\n", numLinha);
            continue;
        }

        tipo = tipoParaIndice(nome);
        /* valida o tipo e os precos */
        if (tipo == TIPO_INVALIDO || precoHora <= 0 || precoDia <= 0) {
            printf("Aviso: linha %d do tarifario invalida, foi ignorada.\n", numLinha);
            continue;
        }

        /* o tipo ja tinha preco numa linha anterior: fica o primeiro */
        if (tarifario[tipo].precoHora > 0) {
            printf("Aviso: linha %d repete o tipo %s no tarifario, foi ignorada.\n",
                   numLinha, nomeTipo(tipo));
            continue;
        }

        tarifario[tipo].precoHora = precoHora;
        tarifario[tipo].precoDia = precoDia;
    }

    fclose(f);

    /* confirma que todos os tipos ficaram com preco */
    for (i = 0; i < NUM_TIPOS; i++) {
        /* este tipo ficou sem preco (nao apareceu no ficheiro) */
        if (tarifario[i].precoHora <= 0) {
            printf("Erro: o tipo %s nao tem preco no tarifario.\n", nomeTipo(i));
            return 0;
        }
    }
    return 1;
}

/* ===================== Ficheiros binarios (funcionalidade 3) ===================== */

/* Grava a frota num ficheiro binario.
   Formato: primeiro o numero de bicicletas (int), depois o vetor de Bicicleta.
   Devolve 1 se correu bem, 0 se houve erro. */
int gravarBicicletasBin(const char *nomeFicheiro, Bicicleta frota[], int numBicicletas)
{
    FILE *f = NULL;
    int ok = 1;

    /* valida os parametros recebidos */
    if (nomeFicheiro == NULL || frota == NULL || numBicicletas < 0 || numBicicletas > CAPACIDADE_MAX) {
        return 0;
    }

    f = fopen(nomeFicheiro, "wb");
    /* nao foi possivel criar o ficheiro */
    if (f == NULL) {
        printf("Erro: nao foi possivel gravar %s\n", nomeFicheiro);
        return 0;
    }

    /* fwrite devolve o numero de elementos escritos: se for menor, houve erro */
    if (fwrite(&numBicicletas, sizeof(int), 1, f) != 1 ||
        fwrite(frota, sizeof(Bicicleta), numBicicletas, f) != (size_t) numBicicletas) {
        printf("Erro: falha ao escrever em %s\n", nomeFicheiro);
        ok = 0;
    }

    fclose(f);
    return ok;
}

/* Le a frota gravada na sessao anterior.
   Devolve 1 se correu bem; 0 se o ficheiro nao existe ou esta corrompido. */
int lerBicicletasBin(const char *nomeFicheiro, Bicicleta frota[], int *numBicicletas)
{
    FILE *f = NULL;
    int num = 0;
    int ok = 1;
    int i = 0;

    /* valida os parametros recebidos */
    if (nomeFicheiro == NULL || frota == NULL || numBicicletas == NULL) {
        return 0;
    }
    *numBicicletas = 0;

    f = fopen(nomeFicheiro, "rb");
    /* ficheiro nao existe: e a primeira utilizacao (nao e erro) */
    if (f == NULL) {
        return 0;
    }

    /* le o numero de bicicletas e valida-o antes de ler o vetor */
    if (fread(&num, sizeof(int), 1, f) != 1 || num < 0 || num > CAPACIDADE_MAX) {
        ok = 0;
    }
    /* le exatamente num bicicletas */
    else if (fread(frota, sizeof(Bicicleta), num, f) != (size_t) num) {
        ok = 0;
    }

    fclose(f);

    /* valida cada bicicleta lida: um campo fora dos valores validos (ou um numero
       repetido) indica ficheiro corrompido, e mais tarde podia dar acessos fora
       dos vetores (ex.: tarifario[tipo]) */
    for (i = 0; ok && i < num; i++) {
        /* campos fora dos limites ou id ja usado por uma bicicleta anterior */
        if (frota[i].id <= 0 || frota[i].tipo < 0 || frota[i].tipo >= NUM_TIPOS ||
            !estadoValido(frota[i].estado) || !motivoValido(frota[i].estado, frota[i].motivo) ||
            frota[i].desde < 0 ||
            procurarBicicletaPorId(frota, i, frota[i].id) != NAO_ENCONTRADO) {
            ok = 0;
        }
    }

    /* ficheiro existe mas o conteudo nao e valido */
    if (!ok) {
        printf("Aviso: %s esta corrompido.\n", nomeFicheiro);
        return 0;
    }

    *numBicicletas = num;
    return 1;
}

/* Grava o tarifario (NUM_TIPOS posicoes) num ficheiro binario.
   Devolve 1 se correu bem, 0 se houve erro. */
int gravarTarifarioBin(const char *nomeFicheiro, Tarifa tarifario[])
{
    FILE *f = NULL;
    int ok = 1;

    /* valida os parametros recebidos */
    if (nomeFicheiro == NULL || tarifario == NULL) {
        return 0;
    }

    f = fopen(nomeFicheiro, "wb");
    /* nao foi possivel criar o ficheiro */
    if (f == NULL) {
        printf("Erro: nao foi possivel gravar %s\n", nomeFicheiro);
        return 0;
    }

    /* o tarifario tem sempre NUM_TIPOS posicoes, nao e preciso gravar o tamanho */
    if (fwrite(tarifario, sizeof(Tarifa), NUM_TIPOS, f) != NUM_TIPOS) {
        printf("Erro: falha ao escrever em %s\n", nomeFicheiro);
        ok = 0;
    }

    fclose(f);
    return ok;
}

/* Le o tarifario gravado na sessao anterior.
   Devolve 1 se correu bem; 0 se o ficheiro nao existe ou esta corrompido. */
int lerTarifarioBin(const char *nomeFicheiro, Tarifa tarifario[])
{
    FILE *f = NULL;
    int ok = 1;
    int i = 0;

    /* valida os parametros recebidos */
    if (nomeFicheiro == NULL || tarifario == NULL) {
        return 0;
    }

    f = fopen(nomeFicheiro, "rb");
    /* ficheiro nao existe: e a primeira utilizacao (nao e erro) */
    if (f == NULL) {
        return 0;
    }

    /* tem de conseguir ler os NUM_TIPOS precos */
    if (fread(tarifario, sizeof(Tarifa), NUM_TIPOS, f) != NUM_TIPOS) {
        ok = 0;
    }
    fclose(f);

    /* confirma que todos os precos lidos sao validos (> 0) */
    for (i = 0; ok && i < NUM_TIPOS; i++) {
        /* um preco nao positivo indica ficheiro corrompido */
        if (tarifario[i].precoHora <= 0 || tarifario[i].precoDia <= 0) {
            ok = 0;
        }
    }

    /* ficheiro existe mas o conteudo nao e valido */
    if (!ok) {
        printf("Aviso: %s esta corrompido.\n", nomeFicheiro);
        return 0;
    }
    return 1;
}

/* Grava todos os alugueres (em curso, terminados e cancelados) num ficheiro binario.
   Formato: primeiro o numero de alugueres (int), depois o vetor de Aluguer.
   Devolve 1 se correu bem, 0 se houve erro. */
int gravarAlugueresBin(const char *nomeFicheiro, const ListaAlugueres *lista)
{
    FILE *f = NULL;
    int ok = 1;

    /* sem lista nao ha nada para gravar */
    if (nomeFicheiro == NULL || lista == NULL) {
        return 0;
    }

    f = fopen(nomeFicheiro, "wb");
    /* nao foi possivel criar o ficheiro */
    if (f == NULL) {
        printf("Erro: nao foi possivel gravar %s\n", nomeFicheiro);
        return 0;
    }

    /* com 0 alugueres so se escreve o contador (lista->v pode ser NULL) */
    if (fwrite(&lista->num, sizeof(int), 1, f) != 1 ||
        (lista->num > 0 &&
         fwrite(lista->v, sizeof(Aluguer), lista->num, f) != (size_t) lista->num)) {
        printf("Erro: falha ao escrever em %s\n", nomeFicheiro);
        ok = 0;
    }

    fclose(f);
    return ok;
}

/* Le os alugueres gravados na sessao anterior para a lista (que deve estar vazia).
   Reserva memoria dinamica para exatamente o numero de alugueres do ficheiro.
   Devolve 1 se correu bem; 0 se o ficheiro nao existe, esta corrompido
   ou nao ha memoria (nestes casos a lista fica vazia). */
int lerAlugueresBin(const char *nomeFicheiro, ListaAlugueres *lista)
{
    FILE *f = NULL;
    int num = 0;
    int ok = 1;
    int i = 0;
    Aluguer *a = NULL;   /* aluguer a validar */

    /* sem lista nao ha onde guardar os alugueres lidos */
    if (nomeFicheiro == NULL || lista == NULL) {
        return 0;
    }

    iniciarListaAlugueres(lista);

    f = fopen(nomeFicheiro, "rb");
    /* ficheiro nao existe: ainda nao houve alugueres gravados (nao e erro) */
    if (f == NULL) {
        return 0;
    }

    /* le o numero de alugueres e valida-o antes de reservar memoria */
    if (fread(&num, sizeof(int), 1, f) != 1 || num < 0) {
        ok = 0;
    }
    /* so e preciso reservar memoria se houver alugueres */
    else if (num > 0) {
        lista->v = (Aluguer *) malloc(num * sizeof(Aluguer));
        /* sem memoria ou ficheiro mais curto do que o anunciado */
        if (lista->v == NULL || fread(lista->v, sizeof(Aluguer), num, f) != (size_t) num) {
            ok = 0;
        }
    }

    fclose(f);

    /* valida cada aluguer lido: campos fora dos valores validos indicam ficheiro corrompido */
    for (i = 0; ok && i < num; i++) {
        a = &lista->v[i];
        /* numero, bicicleta, tipo ou estado invalidos, ou numeros fora de ordem */
        if (a->numero < PRIMEIRO_ALUGUER || a->idBicicleta <= 0 ||
            a->tipo < 0 || a->tipo >= NUM_TIPOS || !estadoAluguerValido(a->estado) ||
            (i > 0 && a->numero <= lista->v[i - 1].numero)) {
            ok = 0;
        }
    }

    /* ficheiro existe mas nao foi possivel carrega-lo */
    if (!ok) {
        printf("Aviso: %s esta corrompido; os alugueres anteriores nao foram carregados.\n",
               nomeFicheiro);
        libertarListaAlugueres(lista);
        return 0;
    }

    lista->num = num;
    lista->capacidade = num;
    return 1;
}

/* ===================== Gravar todos os dados (funcionalidade 17) ===================== */

/* Grava a frota, o tarifario e os alugueres nos tres ficheiros binarios.
   Tenta gravar os tres mesmo que um falhe (para perder o minimo possivel).
   Devolve 1 se os tres ficaram gravados, 0 se algum falhou. */
int gravarDados(Bicicleta frota[], int numBicicletas, Tarifa tarifario[],
                const ListaAlugueres *lista)
{
    int ok = 1;

    /* cada gravacao e feita sempre; o resultado de cada uma so baixa o ok */
    if (!gravarBicicletasBin(FICH_BICICLETAS_BIN, frota, numBicicletas)) {
        ok = 0;
    }
    /* o tarifario nao muda durante a utilizacao, mas grava-se na mesma para o caso
       de o ficheiro ter sido apagado ou estragado entretanto */
    if (!gravarTarifarioBin(FICH_TARIFARIO_BIN, tarifario)) {
        ok = 0;
    }
    /* os alugueres (em curso, terminados e cancelados) */
    if (!gravarAlugueresBin(FICH_ALUGUERES_BIN, lista)) {
        ok = 0;
    }
    return ok;
}

/* ===================== Gravar listagens em .txt (funcionalidade 16) ===================== */

/* Depois de uma listagem ser mostrada, pergunta se o utilizador a quer gravar.
   Se sim, pede o nome do ficheiro (ver lerNomeFicheiro); se o ficheiro ja existir,
   pede confirmacao antes de o substituir. Abre o ficheiro para escrita e escreve
   uma linha a dizer quando foi gravado.
   Devolve o ficheiro aberto (o nome fica em 'nome'), ou NULL se o utilizador nao
   quiser gravar ou se nao for possivel criar o ficheiro. */
FILE *abrirFicheiroListagem(char nome[], int tamanho)
{
    FILE *f = NULL;
    char agora[TAM_DATA] = "";

    /* valida os parametros */
    if (nome == NULL || tamanho <= 0) {
        return NULL;
    }

    /* o utilizador nao quer gravar (ou a entrada terminou) */
    if (lerLetra("\nGravar esta listagem num ficheiro de texto? (s/n): ",
                 RESPOSTAS_SIM_NAO) != RESPOSTA_SIM) {
        return NULL;
    }

    /* repete ate ter um nome que possa ser usado */
    while (1) {
        /* a entrada terminou antes de indicar o nome */
        if (!lerNomeFicheiro("Nome do ficheiro (ex.: listagem.txt): ", nome, tamanho)) {
            return NULL;
        }

        f = fopen(nome, "r");
        /* o ficheiro ainda nao existe: pode ser criado */
        if (f == NULL) {
            break;
        }
        fclose(f);
        f = NULL;

        printf("O ficheiro %s ja existe.\n", nome);
        /* ja existe: so se escreve por cima se o utilizador confirmar */
        if (lerLetra("Substituir? (s/n): ", RESPOSTAS_SIM_NAO) == RESPOSTA_SIM) {
            break;
        }
    }

    f = fopen(nome, "w");
    /* nao foi possivel criar o ficheiro (ex.: sem permissao na pasta) */
    if (f == NULL) {
        printf("Erro: nao foi possivel criar o ficheiro %s.\n", nome);
        return NULL;
    }

    formatarData(time(NULL), agora, TAM_DATA);
    fprintf(f, "BikeRent - listagem gravada em %s\n", agora);
    return f;
}

/* Fecha um ficheiro de listagem e confirma que tudo foi escrito.
   Devolve 1 se a listagem ficou gravada, 0 se houve algum erro. */
int fecharFicheiroListagem(FILE *f, const char *nome)
{
    int ok = 1;

    /* sem ficheiro nao ha nada para fechar */
    if (f == NULL) {
        return 0;
    }

    /* ferror indica se alguma escrita falhou */
    if (ferror(f)) {
        ok = 0;
    }
    /* o fclose tambem pode falhar (e nele que o resto dos dados e escrito no disco) */
    if (fclose(f) != 0) {
        ok = 0;
    }

    /* informa o utilizador do resultado */
    if (ok) {
        printf("Listagem gravada em %s\n", nome != NULL ? nome : "(ficheiro)");
    } else {
        printf("Erro: a listagem nao ficou gravada corretamente em %s\n",
               nome != NULL ? nome : "(ficheiro)");
    }
    return ok;
}
