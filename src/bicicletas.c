#include <stdio.h>
#include <time.h>
#include "../include/constantes.h"
#include "../include/bicicletas.h"
#include "../include/utils.h"

/* Conta quantas bicicletas da frota estao no estado indicado ('D', 'A' ou 'M').
   Devolve 0 se a frota nao existir. */
int contarPorEstado(Bicicleta frota[], int numBicicletas, char estado)
{
    int i = 0;
    int total = 0;

    /* valida os parametros: sem frota nao ha nada para contar */
    if (frota == NULL || numBicicletas <= 0) {
        return 0;
    }

    /* percorre a frota e conta as que tem o estado pedido */
    for (i = 0; i < numBicicletas; i++) {
        /* esta bicicleta tem o estado pedido */
        if (frota[i].estado == estado) {
            total++;
        }
    }
    return total;
}

/* Conta quantas bicicletas de um tipo (0 a 3) estao no estado indicado.
   Devolve 0 se o tipo for invalido ou a frota nao existir. */
int contarPorTipoEstado(Bicicleta frota[], int numBicicletas, int tipo, char estado)
{
    int i = 0;
    int total = 0;

    /* valida os parametros: frota inexistente ou tipo fora dos limites */
    if (frota == NULL || numBicicletas <= 0 || tipo < 0 || tipo >= NUM_TIPOS) {
        return 0;
    }

    /* percorre a frota e conta as que tem o tipo e o estado pedidos */
    for (i = 0; i < numBicicletas; i++) {
        /* esta bicicleta tem o tipo e o estado pedidos */
        if (frota[i].tipo == tipo && frota[i].estado == estado) {
            total++;
        }
    }
    return total;
}

/* Procura a primeira bicicleta do tipo pedido que esteja disponivel e que ja
   estivesse disponivel no instante indicado (o seu campo 'desde' nao e posterior).
   Assim um levantamento nunca comeca antes da devolucao anterior dessa bicicleta.
   Devolve a sua posicao no vetor frota, ou NAO_ENCONTRADO se nao houver nenhuma. */
int procurarDisponivel(Bicicleta frota[], int numBicicletas, int tipo, time_t instante)
{
    int i = 0;

    /* valida os parametros: sem frota ou com tipo invalido nao ha bicicletas para atribuir */
    if (frota == NULL || numBicicletas <= 0 || tipo < 0 || tipo >= NUM_TIPOS) {
        return NAO_ENCONTRADO;
    }

    /* percorre a frota ate encontrar uma bicicleta livre desse tipo nesse instante */
    for (i = 0; i < numBicicletas; i++) {
        /* bicicleta do tipo pedido, disponivel, e ja disponivel no instante pedido */
        if (frota[i].tipo == tipo && frota[i].estado == ESTADO_DISPONIVEL &&
            frota[i].desde <= instante) {
            return i;
        }
    }
    return NAO_ENCONTRADO;
}

/* Devolve o instante mais cedo a partir do qual ha uma bicicleta disponivel
   do tipo pedido (o menor 'desde' das bicicletas disponiveis desse tipo; 0 = desde sempre).
   Devolve SEM_DISPONIBILIDADE se nao houver nenhuma bicicleta disponivel desse tipo. */
time_t primeiraDisponibilidade(Bicicleta frota[], int numBicicletas, int tipo)
{
    int i = 0;
    time_t menor = SEM_DISPONIBILIDADE;   /* ainda nao foi encontrada nenhuma */

    /* valida os parametros */
    if (frota == NULL || numBicicletas <= 0 || tipo < 0 || tipo >= NUM_TIPOS) {
        return SEM_DISPONIBILIDADE;
    }

    /* percorre a frota e guarda o menor 'desde' das disponiveis desse tipo */
    for (i = 0; i < numBicicletas; i++) {
        /* disponivel, do tipo pedido, e a primeira encontrada ou mais antiga que a anterior */
        if (frota[i].tipo == tipo && frota[i].estado == ESTADO_DISPONIVEL &&
            (menor == SEM_DISPONIBILIDADE || frota[i].desde < menor)) {
            menor = frota[i].desde;
        }
    }
    return menor;
}

/* Procura a bicicleta com o numero (id) indicado.
   Devolve a sua posicao no vetor frota, ou NAO_ENCONTRADO se nao existir. */
int procurarBicicletaPorId(Bicicleta frota[], int numBicicletas, int id)
{
    int i = 0;

    /* valida os parametros: sem frota ou com id invalido nao ha nada a procurar */
    if (frota == NULL || numBicicletas <= 0 || id <= 0) {
        return NAO_ENCONTRADO;
    }

    /* percorre a frota ate encontrar o id pedido */
    for (i = 0; i < numBicicletas; i++) {
        /* e esta a bicicleta procurada */
        if (frota[i].id == id) {
            return i;
        }
    }
    return NAO_ENCONTRADO;
}

/* Devolve o maior numero (id) de bicicleta da frota, ou 0 se a frota estiver vazia.
   Serve de limite maximo quando se pede um numero de bicicleta ao utilizador. */
int maiorIdBicicleta(Bicicleta frota[], int numBicicletas)
{
    int i = 0;
    int maior = 0;

    /* valida os parametros */
    if (frota == NULL || numBicicletas <= 0) {
        return 0;
    }

    /* percorre a frota e guarda o maior id */
    for (i = 0; i < numBicicletas; i++) {
        /* este id e maior do que todos os anteriores */
        if (frota[i].id > maior) {
            maior = frota[i].id;
        }
    }
    return maior;
}

/* Devolve 1 se o motivo for coerente com o estado da bicicleta:
   em manutencao tem de ser 'a', 'r' ou 'o'; nos outros estados tem de ser '-'. */
int motivoValido(char estado, char motivo)
{
    /* em manutencao o motivo e obrigatorio; fora dela nao pode existir */
    if (estado == ESTADO_MANUTENCAO) {
        return motivo == MOTIVO_AVARIA || motivo == MOTIVO_REVISAO || motivo == MOTIVO_OUTRO;
    }
    return motivo == MOTIVO_NENHUM;
}

/* Devolve o estado de uma bicicleta escrito por extenso ('D', 'A' ou 'M') */
const char *descricaoEstadoBicicleta(char estado)
{
    /* escolhe o texto de acordo com o estado */
    switch (estado) {
        case ESTADO_DISPONIVEL:
            return "Disponivel";
        case ESTADO_ALUGADA:
            return "Alugada";
        case ESTADO_MANUTENCAO:
            return "Manutencao";
        default:
            return "?";
    }
}

/* Devolve o motivo de manutencao escrito por extenso ('a', 'r' ou 'o'); "" se nao houver */
const char *descricaoMotivo(char motivo)
{
    /* escolhe o texto de acordo com o motivo */
    switch (motivo) {
        case MOTIVO_AVARIA:
            return "avaria";
        case MOTIVO_REVISAO:
            return "revisao periodica";
        case MOTIVO_OUTRO:
            return "outro";
        default:
            return "";
    }
}

/* ===================== Manutencao (funcionalidade 9) ===================== */

/* Mostra as bicicletas que estao em manutencao, com o motivo.
   Devolve quantas mostrou. */
static int mostrarEmManutencao(Bicicleta frota[], int numBicicletas)
{
    int i = 0;
    int total = 0;

    printf("\nBicicletas em manutencao:\n");
    /* percorre a frota e mostra as que estao em manutencao */
    for (i = 0; i < numBicicletas; i++) {
        /* esta bicicleta esta em manutencao */
        if (frota[i].estado == ESTADO_MANUTENCAO) {
            printf("  %4d  %-10s %s\n", frota[i].id, nomeTipo(frota[i].tipo),
                   descricaoMotivo(frota[i].motivo));
            total++;
        }
    }

    /* nenhuma bicicleta em manutencao */
    if (total == 0) {
        printf("  (nenhuma)\n");
    }
    return total;
}

/* Pede o numero de uma bicicleta (0 = voltar) e devolve a sua posicao na frota.
   Devolve NAO_ENCONTRADO se o utilizador voltar ou o numero nao existir. */
static int pedirBicicleta(Bicicleta frota[], int numBicicletas, const char *pergunta)
{
    int id = 0;
    int pos = NAO_ENCONTRADO;

    id = lerInteiro(pergunta, OPCAO_VOLTAR, maiorIdBicicleta(frota, numBicicletas));
    /* o utilizador escolheu voltar */
    if (id == OPCAO_VOLTAR) {
        return NAO_ENCONTRADO;
    }

    pos = procurarBicicletaPorId(frota, numBicicletas, id);
    /* o numero esta dentro dos limites mas nao corresponde a nenhuma bicicleta */
    if (pos == NAO_ENCONTRADO) {
        printf("Nao existe nenhuma bicicleta com o numero %d.\n", id);
    }
    return pos;
}

/* Marca uma bicicleta disponivel como em manutencao, com o motivo indicado.
   Uma bicicleta alugada so pode ir para manutencao depois de ser devolvida.
   Devolve 1 se marcou, 0 caso contrario. */
static int marcarManutencao(Bicicleta frota[], int numBicicletas)
{
    int pos = NAO_ENCONTRADO;
    char motivo = SEM_RESPOSTA;

    pos = pedirBicicleta(frota, numBicicletas,
                         "\nNumero da bicicleta a marcar para manutencao (0 = voltar): ");
    /* o utilizador voltou ou a bicicleta nao existe */
    if (pos == NAO_ENCONTRADO) {
        return 0;
    }

    /* so uma bicicleta disponivel pode ir para manutencao */
    if (frota[pos].estado == ESTADO_ALUGADA) {
        printf("A bicicleta %d esta alugada: tem de ser devolvida primeiro.\n", frota[pos].id);
        return 0;
    }
    /* ja esta em manutencao: nao se marca duas vezes */
    if (frota[pos].estado == ESTADO_MANUTENCAO) {
        printf("A bicicleta %d ja esta em manutencao (%s).\n", frota[pos].id,
               descricaoMotivo(frota[pos].motivo));
        return 0;
    }

    printf("Motivo: %c = avaria, %c = revisao periodica, %c = outro\n",
           MOTIVO_AVARIA, MOTIVO_REVISAO, MOTIVO_OUTRO);
    motivo = lerLetra("Motivo: ", MOTIVOS_VALIDOS);
    /* a entrada terminou sem resposta: nao marca nada */
    if (motivo == SEM_RESPOSTA) {
        return 0;
    }

    frota[pos].estado = ESTADO_MANUTENCAO;
    frota[pos].motivo = motivo;
    frota[pos].desde = time(NULL);
    printf("Bicicleta %d (%s) marcada para manutencao: %s.\n", frota[pos].id,
           nomeTipo(frota[pos].tipo), descricaoMotivo(motivo));
    return 1;
}

/* Reverte a marcacao de manutencao: a bicicleta volta a ficar disponivel.
   Devolve 1 se reverteu, 0 caso contrario. */
static int reverterManutencao(Bicicleta frota[], int numBicicletas)
{
    int pos = NAO_ENCONTRADO;

    /* mostra as bicicletas em manutencao; se nao houver nenhuma nao ha nada a reverter */
    if (mostrarEmManutencao(frota, numBicicletas) == 0) {
        return 0;
    }

    pos = pedirBicicleta(frota, numBicicletas,
                         "Numero da bicicleta que sai da manutencao (0 = voltar): ");
    /* o utilizador voltou ou a bicicleta nao existe */
    if (pos == NAO_ENCONTRADO) {
        return 0;
    }

    /* so se pode reverter uma bicicleta que esteja em manutencao */
    if (frota[pos].estado != ESTADO_MANUTENCAO) {
        printf("A bicicleta %d nao esta em manutencao.\n", frota[pos].id);
        return 0;
    }

    frota[pos].estado = ESTADO_DISPONIVEL;
    frota[pos].motivo = MOTIVO_NENHUM;
    frota[pos].desde = time(NULL);
    printf("Bicicleta %d (%s) novamente disponivel.\n", frota[pos].id, nomeTipo(frota[pos].tipo));
    return 1;
}

/* Funcionalidade 9: submenu para marcar uma bicicleta para manutencao
   (com o motivo: avaria, revisao periodica ou outro) ou reverter essa marcacao.
   Devolve 1 se alguma bicicleta mudou de estado, 0 caso contrario. */
int gerirManutencao(Bicicleta frota[], int numBicicletas)
{
    int opcao = OPCAO_VOLTAR;

    /* valida os parametros recebidos */
    if (frota == NULL || numBicicletas <= 0) {
        printf("Erro: nao ha frota carregada.\n");
        return 0;
    }

    printf("\n%d. Marcar bicicleta para manutencao\n", OPCAO_MARCAR_MANUT);
    printf("%d. Reverter manutencao (bicicleta volta a disponivel)\n", OPCAO_REVERTER_MANUT);
    printf("%d. Voltar\n", OPCAO_VOLTAR);
    opcao = lerInteiro("Opcao: ", OPCAO_VOLTAR, OPCAO_REVERTER_MANUT);

    /* executa a opcao escolhida */
    switch (opcao) {
        case OPCAO_MARCAR_MANUT:
            return marcarManutencao(frota, numBicicletas);
        case OPCAO_REVERTER_MANUT:
            return reverterManutencao(frota, numBicicletas);
        default:
            /* OPCAO_VOLTAR: nao faz nada */
            return 0;
    }
}
