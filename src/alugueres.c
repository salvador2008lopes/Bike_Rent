#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../include/constantes.h"
#include "../include/alugueres.h"
#include "../include/utils.h"

/* Deixa a lista vazia, sem memoria reservada */
void iniciarListaAlugueres(ListaAlugueres *lista)
{
    /* sem lista nao ha nada para iniciar */
    if (lista == NULL) {
        return;
    }
    lista->v = NULL;
    lista->num = 0;
    lista->capacidade = 0;
}

/* Liberta a memoria do vetor de alugueres e deixa a lista vazia */
void libertarListaAlugueres(ListaAlugueres *lista)
{
    /* sem lista nao ha nada para libertar */
    if (lista == NULL) {
        return;
    }
    free(lista->v);
    iniciarListaAlugueres(lista);
}

/* Acrescenta um aluguer ao fim da lista.
   Se o vetor estiver cheio, aumenta-o BLOCO_ALUGUERES posicoes com realloc.
   Devolve 1 se correu bem, 0 se nao houve memoria (a lista fica como estava). */
int adicionarAluguer(ListaAlugueres *lista, Aluguer novo)
{
    Aluguer *maior = NULL;   /* novo vetor devolvido pelo realloc */

    /* sem lista nao e possivel guardar o aluguer */
    if (lista == NULL) {
        return 0;
    }

    /* vetor cheio: e preciso reservar mais posicoes */
    if (lista->num == lista->capacidade) {
        /* usa-se um ponteiro auxiliar para nao perder o vetor antigo se o realloc falhar */
        maior = (Aluguer *) realloc(lista->v, (lista->capacidade + BLOCO_ALUGUERES) * sizeof(Aluguer));
        /* o realloc falhou: o vetor antigo continua valido e nao se mexe na lista */
        if (maior == NULL) {
            printf("Erro: memoria insuficiente para registar o aluguer.\n");
            return 0;
        }
        lista->v = maior;
        lista->capacidade += BLOCO_ALUGUERES;
    }

    lista->v[lista->num] = novo;
    lista->num++;
    return 1;
}

/* Devolve o numero a dar ao proximo aluguer: um a mais do que o ultimo registado.
   (Os alugueres ficam sempre por ordem, porque so se acrescentam no fim.) */
static int proximoNumeroAluguer(const ListaAlugueres *lista)
{
    /* ainda nao ha alugueres: comeca no primeiro numero */
    if (lista->num == 0) {
        return PRIMEIRO_ALUGUER;
    }
    return lista->v[lista->num - 1].numero + 1;
}

/* Mostra os tipos de bicicleta com o numero de disponiveis de cada um
   e pede ao utilizador que escolha um.
   Devolve o indice do tipo (0 a 3) ou TIPO_INVALIDO se o utilizador escolher voltar. */
static int escolherTipo(Bicicleta frota[], int numBicicletas, Tarifa tarifario[])
{
    int i = 0;
    int opcao = OPCAO_VOLTAR;

    printf("\nTipos de bicicleta:\n");
    printf("   %-10s %10s %10s %12s\n", "Tipo", "Preco/h", "Preco/dia", "Disponiveis");
    /* uma linha por tipo; o numero da opcao e o indice + 1 (o 0 fica para voltar) */
    for (i = 0; i < NUM_TIPOS; i++) {
        printf("%d. %-10s %10.2f %10.2f %12d\n", i + 1, nomeTipo(i),
               tarifario[i].precoHora, tarifario[i].precoDia,
               contarPorTipoEstado(frota, numBicicletas, i, ESTADO_DISPONIVEL));
    }
    printf("%d. Voltar\n", OPCAO_VOLTAR);

    opcao = lerInteiro("Escolha o tipo: ", OPCAO_VOLTAR, NUM_TIPOS);

    /* o utilizador desistiu */
    if (opcao == OPCAO_VOLTAR) {
        return TIPO_INVALIDO;
    }
    return opcao - 1;
}

/* Funcionalidade 5: regista o levantamento de uma bicicleta.
   O utilizador escolhe o tipo e a data/hora do levantamento (Enter = agora);
   o sistema atribui a primeira bicicleta desse tipo que estava disponivel nesse
   instante, marca-a como alugada, regista o aluguer e mostra o talao.
   A data/hora nao pode ser no futuro nem anterior ao momento em que a bicicleta
   ficou disponivel (assim nunca ha dois alugueres sobrepostos da mesma bicicleta).
   Devolve 1 se o aluguer ficou registado, 0 caso contrario. */
int registarLevantamento(Bicicleta frota[], int numBicicletas, Tarifa tarifario[],
                         ListaAlugueres *lista)
{
    int tipo = TIPO_INVALIDO;
    int posicao = NAO_ENCONTRADO;   /* posicao da bicicleta atribuida no vetor frota */
    time_t inicio = 0;              /* data/hora do levantamento */
    time_t maisCedo = 0;            /* primeiro instante com uma bicicleta livre desse tipo */
    Aluguer novo = {0};             /* todos os campos a 0 (fim = 0 e valor = 0: em curso) */

    /* valida os parametros recebidos */
    if (frota == NULL || tarifario == NULL || lista == NULL || numBicicletas <= 0) {
        printf("Erro: nao ha frota carregada.\n");
        return 0;
    }

    tipo = escolherTipo(frota, numBicicletas, tarifario);
    /* o utilizador escolheu voltar ao menu */
    if (tipo == TIPO_INVALIDO) {
        return 0;
    }

    maisCedo = primeiraDisponibilidade(frota, numBicicletas, tipo);
    /* nao ha nenhuma bicicleta livre desse tipo */
    if (maisCedo == SEM_DISPONIBILIDADE) {
        printf("Nao ha bicicletas do tipo %s disponiveis.\n", nomeTipo(tipo));
        return 0;
    }

    /* a entrada terminou antes de indicar a data: nao regista nada */
    if (!lerDataHora("Data/hora do levantamento (dd/mm/aaaa hh:mm, Enter = agora): ",
                     maisCedo, time(NULL), &inicio)) {
        return 0;
    }

    posicao = procurarDisponivel(frota, numBicicletas, tipo, inicio);
    /* nao acontece: a data nunca e anterior a primeira disponibilidade */
    if (posicao == NAO_ENCONTRADO) {
        printf("Nao ha bicicletas do tipo %s disponiveis nessa data.\n", nomeTipo(tipo));
        return 0;
    }

    novo.numero = proximoNumeroAluguer(lista);
    novo.idBicicleta = frota[posicao].id;
    novo.tipo = tipo;
    novo.inicio = inicio;
    novo.estado = ALUGUER_EM_CURSO;

    /* so se marca a bicicleta como alugada se o aluguer ficou guardado */
    if (!adicionarAluguer(lista, novo)) {
        return 0;
    }
    frota[posicao].estado = ESTADO_ALUGADA;
    frota[posicao].desde = inicio;

    mostrarTalaoLevantamento(&novo, tarifario);
    return 1;
}

/* Mostra o talao entregue ao cliente no levantamento:
   numero do aluguer, bicicleta, data/hora de inicio e precos do tipo. */
void mostrarTalaoLevantamento(const Aluguer *aluguer, Tarifa tarifario[])
{
    char inicio[TAM_DATA] = "";

    /* sem aluguer ou tipo invalido nao ha nada para mostrar */
    if (aluguer == NULL || aluguer->tipo < 0 || aluguer->tipo >= NUM_TIPOS) {
        return;
    }

    formatarData(aluguer->inicio, inicio, TAM_DATA);

    printf("\n========== TALAO DE LEVANTAMENTO ==========\n");
    printf("Aluguer n.:     %d\n", aluguer->numero);
    printf("Bicicleta:      %d (%s)\n", aluguer->idBicicleta, nomeTipo(aluguer->tipo));
    printf("Inicio:         %s\n", inicio);
    printf("Preco por hora: %.2f EUR\n", tarifario[aluguer->tipo].precoHora);
    printf("Preco por dia:  %.2f EUR (a partir de %d h)\n",
           tarifario[aluguer->tipo].precoDia, LIMIAR_DIARIO);
    printf("===========================================\n");
}

/* ===================== Devolucao (funcionalidade 6) ===================== */

/* Cria um aluguer em curso para cada bicicleta alugada ('A') que ainda nao tenha
   nenhum aluguer em curso. O inicio e o instante em que a bicicleta ficou alugada
   (campo 'desde'):
   - na instalacao, sao as bicicletas que ja vem com estado 'A' no ficheiro;
   - nas sessoes seguintes, so acontece se o alugueres.bin se perdeu ou estava
     corrompido.
   Assim todas as bicicletas alugadas tem um aluguer e podem ser devolvidas.
   Devolve o numero de alugueres criados, ou FALHA_MEMORIA (-1) se faltou memoria. */
int criarAlugueresEmFalta(Bicicleta frota[], int numBicicletas, ListaAlugueres *lista)
{
    int i = 0;
    int criados = 0;
    Aluguer novo = {0};

    /* valida os parametros recebidos */
    if (frota == NULL || lista == NULL || numBicicletas < 0) {
        return FALHA_MEMORIA;
    }

    /* percorre a frota a procura das bicicletas alugadas */
    for (i = 0; i < numBicicletas; i++) {
        /* so as bicicletas alugadas sem aluguer em curso precisam de um aluguer */
        if (frota[i].estado == ESTADO_ALUGADA &&
            procurarAluguerEmCurso(lista, frota[i].id) == NAO_ENCONTRADO) {
            novo.numero = proximoNumeroAluguer(lista);
            novo.idBicicleta = frota[i].id;
            novo.tipo = frota[i].tipo;
            novo.inicio = frota[i].desde;   /* na instalacao e o momento da instalacao */
            novo.fim = 0;
            novo.valor = 0.0f;
            novo.estado = ALUGUER_EM_CURSO;

            /* sem memoria nao vale a pena continuar */
            if (!adicionarAluguer(lista, novo)) {
                return FALHA_MEMORIA;
            }
            criados++;
        }
    }
    return criados;
}

/* Anula (marca como cancelados) os alugueres em curso que nao batem certo com a frota:
   a bicicleta nao existe, nao esta alugada, ou ja tem outro aluguer em curso antes.
   So acontece se os ficheiros binarios nao forem da mesma sessao. Garante que cada
   bicicleta alugada tem exatamente um aluguer em curso.
   Devolve o numero de alugueres anulados. */
int anularAlugueresInconsistentes(Bicicleta frota[], int numBicicletas, ListaAlugueres *lista)
{
    int i = 0;
    int pos = NAO_ENCONTRADO;
    int anulados = 0;

    /* valida os parametros recebidos */
    if (frota == NULL || lista == NULL || numBicicletas < 0) {
        return 0;
    }

    /* percorre os alugueres em curso */
    for (i = 0; i < lista->num; i++) {
        /* so interessam os alugueres em curso */
        if (lista->v[i].estado != ALUGUER_EM_CURSO) {
            continue;
        }

        pos = procurarBicicletaPorId(frota, numBicicletas, lista->v[i].idBicicleta);
        /* bicicleta inexistente, nao alugada, de outro tipo, ou com um aluguer em curso anterior */
        if (pos == NAO_ENCONTRADO || frota[pos].estado != ESTADO_ALUGADA ||
            frota[pos].tipo != lista->v[i].tipo ||
            procurarAluguerEmCurso(lista, lista->v[i].idBicicleta) != i) {
            lista->v[i].estado = ALUGUER_CANCELADO;
            anulados++;
        }
    }
    return anulados;
}

/* Procura o aluguer em curso da bicicleta indicada.
   Devolve a sua posicao na lista, ou NAO_ENCONTRADO se nao houver nenhum. */
int procurarAluguerEmCurso(const ListaAlugueres *lista, int idBicicleta)
{
    int i = 0;

    /* sem lista nao ha alugueres */
    if (lista == NULL) {
        return NAO_ENCONTRADO;
    }

    /* percorre os alugueres a procura do que esta em curso para esta bicicleta */
    for (i = 0; i < lista->num; i++) {
        /* e este o aluguer procurado */
        if (lista->v[i].idBicicleta == idBicicleta && lista->v[i].estado == ALUGUER_EM_CURSO) {
            return i;
        }
    }
    return NAO_ENCONTRADO;
}

/* Calcula as horas a faturar entre inicio e fim: arredondadas sempre por excesso
   (ex.: 1h05m conta como 2h), com um minimo de HORAS_MINIMAS. */
int horasFaturadas(time_t inicio, time_t fim)
{
    long segundos = (long) difftime(fim, inicio);
    long horas = 0;

    /* um fim anterior ao inicio nao faz sentido: conta como duracao 0 */
    if (segundos < 0) {
        segundos = 0;
    }

    /* divisao inteira arredondada por excesso */
    horas = (segundos + SEGUNDOS_POR_HORA - 1) / SEGUNDOS_POR_HORA;

    /* qualquer aluguer paga pelo menos o minimo */
    if (horas < HORAS_MINIMAS) {
        horas = HORAS_MINIMAS;
    }
    return (int) horas;
}

/* Regra de precos do enunciado, para H horas (ja arredondadas):
   a) H < LIMIAR_DIARIO: precoHora * H, com DESCONTO_LONGA_DURACAO % se H >= HORAS_MIN_DESCONTO;
   b) H >= LIMIAR_DIARIO: precoDia * D, com D = H / 24 arredondado por excesso.
   O resultado e arredondado ao centimo (meio centimo para cima), porque o desconto
   pode dar mais de duas casas decimais (ex.: 7.50 x 0.95 = 7.125 passa a 7.13).
   Devolve o valor em euros (0 se as horas forem invalidas). */
float calcularValor(Tarifa tarifa, int horas)
{
    double valor = 0.0;   /* double: menos erros de arredondamento nas contas intermedias */
    int dias = 0;

    /* horas invalidas: nao ha nada a cobrar */
    if (horas <= 0) {
        return 0.0f;
    }

    /* escolhe entre a tarifa a hora (a) e a tarifa ao dia (b) */
    if (horas < LIMIAR_DIARIO) {
        valor = (double) tarifa.precoHora * horas;

        /* aluguer de longa duracao (mas ainda a hora): aplica o desconto */
        if (horas >= HORAS_MIN_DESCONTO) {
            valor = valor * (PERCENTAGEM_TOTAL - DESCONTO_LONGA_DURACAO) / PERCENTAGEM_TOTAL;
        }
    } else {
        dias = (horas + HORAS_POR_DIA - 1) / HORAS_POR_DIA;   /* arredonda por excesso */
        valor = (double) tarifa.precoDia * dias;
    }

    /* arredonda ao centimo: em centimos, soma meio e corta as casas decimais
       (o valor e sempre positivo, por isso cortar e o mesmo que arredondar para baixo) */
    valor = (long) (valor * CENTIMOS_POR_EURO + MEIO_CENTIMO) / (double) CENTIMOS_POR_EURO;
    return (float) valor;
}

/* Funcionalidade 6: regista a devolucao de uma bicicleta.
   Pede o numero da bicicleta e a data/hora de devolucao (Enter = agora; nunca
   antes do inicio do aluguer nem no futuro),
   calcula o valor a pagar, termina o aluguer, repoe a bicicleta como
   disponivel e mostra o talao final.
   Devolve 1 se a devolucao ficou registada, 0 caso contrario. */
int registarDevolucao(Bicicleta frota[], int numBicicletas, Tarifa tarifario[],
                      ListaAlugueres *lista)
{
    int id = 0;
    int posBicicleta = NAO_ENCONTRADO;   /* posicao da bicicleta no vetor frota */
    int posAluguer = NAO_ENCONTRADO;     /* posicao do aluguer em curso na lista */
    char inicio[TAM_DATA] = "";
    time_t fim = 0;
    Aluguer *aluguer = NULL;

    /* valida os parametros recebidos */
    if (frota == NULL || tarifario == NULL || lista == NULL || numBicicletas <= 0) {
        printf("Erro: nao ha frota carregada.\n");
        return 0;
    }

    id = lerInteiro("\nNumero da bicicleta a devolver (0 = voltar): ", OPCAO_VOLTAR,
                    maiorIdBicicleta(frota, numBicicletas));
    /* o utilizador escolheu voltar ao menu */
    if (id == OPCAO_VOLTAR) {
        return 0;
    }

    posBicicleta = procurarBicicletaPorId(frota, numBicicletas, id);
    /* o numero nao corresponde a nenhuma bicicleta da frota */
    if (posBicicleta == NAO_ENCONTRADO) {
        printf("Nao existe nenhuma bicicleta com o numero %d.\n", id);
        return 0;
    }

    /* so se pode devolver uma bicicleta que esteja alugada */
    if (frota[posBicicleta].estado != ESTADO_ALUGADA) {
        printf("A bicicleta %d nao esta alugada.\n", id);
        return 0;
    }

    posAluguer = procurarAluguerEmCurso(lista, id);
    /* bicicleta alugada sem aluguer registado (ex.: ficheiro de alugueres perdido) */
    if (posAluguer == NAO_ENCONTRADO) {
        printf("Erro: nao ha nenhum aluguer em curso registado para a bicicleta %d.\n", id);
        return 0;
    }
    aluguer = &lista->v[posAluguer];

    formatarData(aluguer->inicio, inicio, TAM_DATA);
    printf("Aluguer n. %d, iniciado em %s.\n", aluguer->numero, inicio);

    /* a entrada terminou antes de indicar a data: nao regista nada */
    if (!lerDataHora("Data/hora de devolucao (dd/mm/aaaa hh:mm, Enter = agora): ",
                     aluguer->inicio, time(NULL), &fim)) {
        return 0;
    }

    /* uma devolucao no mesmo minuto do inicio fica com duracao 0 */
    if (fim < aluguer->inicio) {
        fim = aluguer->inicio;
    }

    aluguer->fim = fim;
    aluguer->valor = calcularValor(tarifario[aluguer->tipo], horasFaturadas(aluguer->inicio, fim));
    aluguer->estado = ALUGUER_TERMINADO;
    frota[posBicicleta].estado = ESTADO_DISPONIVEL;
    frota[posBicicleta].desde = fim;   /* so pode voltar a ser alugada a partir da devolucao */

    mostrarTalaoDevolucao(aluguer, tarifario);
    return 1;
}

/* Mostra o talao final da devolucao: dados do aluguer, duracao,
   horas faturadas, a regra de preco aplicada e o valor a pagar. */
void mostrarTalaoDevolucao(const Aluguer *aluguer, Tarifa tarifario[])
{
    char inicio[TAM_DATA] = "";
    char fim[TAM_DATA] = "";
    long minutos = 0;   /* duracao real em minutos */
    int horas = 0;      /* horas faturadas (arredondadas por excesso) */
    int dias = 0;
    Tarifa tarifa = {0};

    /* sem aluguer terminado ou com tipo invalido nao ha nada para mostrar */
    if (aluguer == NULL || tarifario == NULL || aluguer->estado != ALUGUER_TERMINADO ||
        aluguer->tipo < 0 || aluguer->tipo >= NUM_TIPOS) {
        return;
    }

    tarifa = tarifario[aluguer->tipo];
    formatarData(aluguer->inicio, inicio, TAM_DATA);
    formatarData(aluguer->fim, fim, TAM_DATA);
    minutos = (long) difftime(aluguer->fim, aluguer->inicio) / SEGUNDOS_POR_MINUTO;
    horas = horasFaturadas(aluguer->inicio, aluguer->fim);

    printf("\n=========== TALAO DE DEVOLUCAO ===========\n");
    printf("Aluguer n.:      %d\n", aluguer->numero);
    printf("Bicicleta:       %d (%s)\n", aluguer->idBicicleta, nomeTipo(aluguer->tipo));
    printf("Inicio:          %s\n", inicio);
    printf("Fim:             %s\n", fim);
    printf("Duracao:         %ldh %02ldmin\n", minutos / MINUTOS_POR_HORA, minutos % MINUTOS_POR_HORA);
    printf("Horas faturadas: %d\n", horas);

    /* mostra a regra que foi aplicada, para o cliente perceber o valor */
    if (horas < LIMIAR_DIARIO) {
        printf("Calculo:         %d h x %.2f EUR", horas, tarifa.precoHora);
        /* indica o desconto quando foi aplicado */
        if (horas >= HORAS_MIN_DESCONTO) {
            printf(" - %d%% desconto", DESCONTO_LONGA_DURACAO);
        }
        printf("\n");
    } else {
        dias = (horas + HORAS_POR_DIA - 1) / HORAS_POR_DIA;
        printf("Calculo:         %d dia(s) x %.2f EUR\n", dias, tarifa.precoDia);
    }

    printf("TOTAL A PAGAR:   %.2f EUR\n", aluguer->valor);
    printf("==========================================\n");
}

/* ===================== Consulta (funcionalidade 7) ===================== */

/* Procura o aluguer com o numero indicado.
   Devolve a sua posicao na lista, ou NAO_ENCONTRADO se nao existir. */
int procurarAluguerPorNumero(const ListaAlugueres *lista, int numero)
{
    int i = 0;

    /* sem lista ou com numero invalido nao ha nada a procurar */
    if (lista == NULL || numero < PRIMEIRO_ALUGUER) {
        return NAO_ENCONTRADO;
    }

    /* percorre os alugueres ate encontrar o numero pedido */
    for (i = 0; i < lista->num; i++) {
        /* e este o aluguer procurado */
        if (lista->v[i].numero == numero) {
            return i;
        }
    }
    return NAO_ENCONTRADO;
}

/* Devolve o estado de um aluguer escrito por extenso ('C', 'T' ou 'X') */
const char *descricaoEstadoAluguer(char estado)
{
    /* escolhe o texto de acordo com o estado */
    switch (estado) {
        case ALUGUER_EM_CURSO:
            return "Em curso";
        case ALUGUER_TERMINADO:
            return "Terminado";
        case ALUGUER_CANCELADO:
            return "Cancelado";
        default:
            return "?";
    }
}

/* Mostra todos os dados de um aluguer, qualquer que seja o seu estado.
   - terminado: fim, duracao, horas faturadas e valor pago;
   - em curso: duracao ate agora e o valor que pagaria se devolvesse agora;
   - cancelado: so os dados do levantamento (nao ha nada a pagar). */
void mostrarAluguer(const Aluguer *aluguer, Tarifa tarifario[])
{
    char inicio[TAM_DATA] = "";
    char fim[TAM_DATA] = "";
    time_t ate = 0;     /* fim do aluguer, ou agora se ainda estiver em curso */
    long minutos = 0;   /* duracao em minutos */
    int horas = 0;      /* horas faturadas (arredondadas por excesso) */

    /* sem aluguer ou com tipo invalido nao ha nada para mostrar */
    if (aluguer == NULL || tarifario == NULL || aluguer->tipo < 0 || aluguer->tipo >= NUM_TIPOS) {
        return;
    }

    formatarData(aluguer->inicio, inicio, TAM_DATA);

    printf("\n================ ALUGUER ================\n");
    printf("Aluguer n.:      %d\n", aluguer->numero);
    printf("Estado:          %s\n", descricaoEstadoAluguer(aluguer->estado));
    printf("Bicicleta:       %d (%s)\n", aluguer->idBicicleta, nomeTipo(aluguer->tipo));
    printf("Inicio:          %s\n", inicio);

    /* um aluguer cancelado nao tem duracao nem valor */
    if (aluguer->estado == ALUGUER_CANCELADO) {
        printf("Valor:           0.00 EUR (aluguer cancelado)\n");
        printf("=========================================\n");
        return;
    }

    /* terminado: usa a data de devolucao; em curso: conta ate agora */
    if (aluguer->estado == ALUGUER_TERMINADO) {
        ate = aluguer->fim;
        formatarData(aluguer->fim, fim, TAM_DATA);
        printf("Fim:             %s\n", fim);
    } else {
        ate = time(NULL);
        printf("Fim:             (ainda nao devolvida)\n");
    }

    minutos = (long) difftime(ate, aluguer->inicio) / SEGUNDOS_POR_MINUTO;
    /* o relogio pode estar atrasado em relacao ao inicio: a duracao nunca e negativa */
    if (minutos < 0) {
        minutos = 0;
    }
    horas = horasFaturadas(aluguer->inicio, ate);

    printf("Duracao:         %ldh %02ldmin%s\n", minutos / MINUTOS_POR_HORA,
           minutos % MINUTOS_POR_HORA,
           aluguer->estado == ALUGUER_EM_CURSO ? " (ate agora)" : "");
    printf("Horas faturadas: %d\n", horas);

    /* terminado: valor pago; em curso: estimativa se fosse devolvida agora */
    if (aluguer->estado == ALUGUER_TERMINADO) {
        printf("Valor pago:      %.2f EUR\n", aluguer->valor);
    } else {
        printf("Valor se devolver agora: %.2f EUR\n",
               calcularValor(tarifario[aluguer->tipo], horas));
    }
    printf("=========================================\n");
}

/* Funcionalidade 7: pede o numero de um aluguer (em curso ou ja terminado)
   e mostra os seus dados.
   Devolve 1 se mostrou um aluguer, 0 caso contrario. */
int consultarAluguer(const ListaAlugueres *lista, Tarifa tarifario[])
{
    int numero = 0;
    int pos = NAO_ENCONTRADO;   /* posicao do aluguer na lista */

    /* valida os parametros recebidos */
    if (lista == NULL || tarifario == NULL) {
        return 0;
    }

    /* sem alugueres nao ha nada para consultar */
    if (lista->num == 0) {
        printf("Ainda nao ha alugueres registados.\n");
        return 0;
    }

    printf("\nAlugueres registados: n. %d a %d\n",
           lista->v[0].numero, lista->v[lista->num - 1].numero);
    numero = lerInteiro("Numero do aluguer (0 = voltar): ", OPCAO_VOLTAR,
                        lista->v[lista->num - 1].numero);
    /* o utilizador escolheu voltar ao menu */
    if (numero == OPCAO_VOLTAR) {
        return 0;
    }

    pos = procurarAluguerPorNumero(lista, numero);
    /* nao existe nenhum aluguer com esse numero */
    if (pos == NAO_ENCONTRADO) {
        printf("Nao existe nenhum aluguer com o numero %d.\n", numero);
        return 0;
    }

    mostrarAluguer(&lista->v[pos], tarifario);
    return 1;
}

/* ===================== Cancelamento (funcionalidade 8) ===================== */

/* Funcionalidade 8: cancela um aluguer registado por engano.
   Pede o numero do aluguer; so um aluguer em curso pode ser cancelado (um aluguer
   terminado ja foi pago). Depois de confirmar, o aluguer fica com estado 'X' (nao
   e apagado, para o numero nunca ser reutilizado) e a bicicleta volta a disponivel.
   Devolve 1 se o aluguer foi cancelado, 0 caso contrario. */
int cancelarAluguer(Bicicleta frota[], int numBicicletas, ListaAlugueres *lista, Tarifa tarifario[])
{
    int numero = 0;
    int pos = NAO_ENCONTRADO;            /* posicao do aluguer na lista */
    int posBicicleta = NAO_ENCONTRADO;   /* posicao da bicicleta no vetor frota */
    Aluguer *aluguer = NULL;

    /* valida os parametros recebidos */
    if (frota == NULL || lista == NULL || tarifario == NULL || numBicicletas <= 0) {
        return 0;
    }

    /* sem alugueres nao ha nada para cancelar */
    if (lista->num == 0) {
        printf("Ainda nao ha alugueres registados.\n");
        return 0;
    }

    numero = lerInteiro("\nNumero do aluguer a cancelar (0 = voltar): ", OPCAO_VOLTAR,
                        lista->v[lista->num - 1].numero);
    /* o utilizador escolheu voltar ao menu */
    if (numero == OPCAO_VOLTAR) {
        return 0;
    }

    pos = procurarAluguerPorNumero(lista, numero);
    /* nao existe nenhum aluguer com esse numero */
    if (pos == NAO_ENCONTRADO) {
        printf("Nao existe nenhum aluguer com o numero %d.\n", numero);
        return 0;
    }
    aluguer = &lista->v[pos];

    /* so um aluguer em curso pode ser cancelado */
    if (aluguer->estado == ALUGUER_TERMINADO) {
        printf("O aluguer %d ja foi terminado (bicicleta devolvida e paga): nao pode ser cancelado.\n",
               numero);
        return 0;
    }
    /* ja estava cancelado */
    if (aluguer->estado == ALUGUER_CANCELADO) {
        printf("O aluguer %d ja esta cancelado.\n", numero);
        return 0;
    }

    posBicicleta = procurarBicicletaPorId(frota, numBicicletas, aluguer->idBicicleta);
    /* nao acontece: os alugueres em curso sao verificados ao arrancar */
    if (posBicicleta == NAO_ENCONTRADO || frota[posBicicleta].estado != ESTADO_ALUGADA) {
        printf("Erro: a bicicleta %d do aluguer %d nao esta alugada.\n", aluguer->idBicicleta, numero);
        return 0;
    }

    mostrarAluguer(aluguer, tarifario);
    /* pede confirmacao: cancelar nao se pode desfazer */
    if (lerLetra("Cancelar este aluguer? (s/n): ", RESPOSTAS_SIM_NAO) != RESPOSTA_SIM) {
        printf("O aluguer %d nao foi cancelado.\n", numero);
        return 0;
    }

    aluguer->estado = ALUGUER_CANCELADO;
    frota[posBicicleta].estado = ESTADO_DISPONIVEL;
    /* o aluguer nao aconteceu: a bicicleta fica disponivel desde o inicio dele
       (antes disso ja estava disponivel, mas este limite e sempre seguro) */
    frota[posBicicleta].desde = aluguer->inicio;
    printf("Aluguer %d cancelado. A bicicleta %d (%s) esta novamente disponivel.\n",
           numero, aluguer->idBicicleta, nomeTipo(aluguer->tipo));
    return 1;
}
