#include <stdio.h>
#include <stdlib.h>
#include "../include/constantes.h"
#include "../include/bicicletas.h"
#include "../include/tarifario.h"
#include "../include/alugueres.h"
#include "../include/ficheiros.h"
#include "../include/utils.h"
#include "../include/listagens.h"
#include "../include/estatisticas.h"

/* Funcionalidade 4: mostra o menu principal, sempre com o numero de bicicletas
   disponiveis, alugadas e em manutencao, e devolve a opcao escolhida. */
static int menuPrincipal(Bicicleta frota[], int numBicicletas)
{
    printf("\n================ BikeRent ================\n");
    printf("Disponiveis: %d | Alugadas: %d | Manutencao: %d\n",
           contarPorEstado(frota, numBicicletas, ESTADO_DISPONIVEL),
           contarPorEstado(frota, numBicicletas, ESTADO_ALUGADA),
           contarPorEstado(frota, numBicicletas, ESTADO_MANUTENCAO));
    printf("------------------------------------------\n");
    printf("%d. Levantar bicicleta\n", OPCAO_LEVANTAMENTO);
    printf("%d. Devolver bicicleta\n", OPCAO_DEVOLUCAO);
    printf("%d. Consultar aluguer\n", OPCAO_CONSULTA);
    printf("%d. Cancelar aluguer\n", OPCAO_CANCELAMENTO);
    printf("%d. Manutencao de bicicletas\n", OPCAO_MANUTENCAO);
    printf("%d. Listar bicicletas\n", OPCAO_LISTAR_BICICLETAS);
    printf("%d. Alugueres de um dia\n", OPCAO_ALUGUERES_DIA);
    printf("%d. Alugueres em curso\n", OPCAO_ALUGUERES_EM_CURSO);
    printf("%d. Total faturado entre duas datas\n", OPCAO_TOTAL_FATURADO);
    printf("%d. Tipo de bicicleta mais alugado\n", OPCAO_TIPO_MAIS_ALUGADO);
    printf("%d. Duracao media dos alugueres\n", OPCAO_DURACAO_MEDIA);
    printf("%d. Gravar os dados agora\n", OPCAO_GRAVAR);
    printf("%d. Sair\n", OPCAO_SAIR);
    printf("==========================================\n");

    return lerInteiro("Opcao: ", OPCAO_SAIR, OPCAO_MAX);
}

/* Carrega o tarifario gravado na sessao anterior; se faltar ou estiver corrompido,
   le-o outra vez do ficheiro de texto da instalacao.
   Devolve 1 se os precos ficaram carregados, 0 caso contrario. */
static int carregarTarifario(Tarifa tarifario[])
{
    /* o binario existe e e valido: nao e preciso mais nada */
    if (lerTarifarioBin(FICH_TARIFARIO_BIN, tarifario)) {
        return 1;
    }
    printf("Aviso: tarifario gravado em falta ou invalido; a ler %s.\n", FICH_TARIFARIO_TXT);
    return lerTarifarioTxt(FICH_TARIFARIO_TXT, tarifario);
}

int main(void)
{
    Bicicleta *frota = NULL;          /* vetor dinamico com a frota (ate CAPACIDADE_MAX) */
    int numBicicletas = 0;            /* numero de bicicletas carregadas */
    Tarifa tarifario[NUM_TIPOS] = {{0}};   /* precos, indexados pelo tipo */
    ListaAlugueres alugueres = {NULL, 0, 0};   /* todos os alugueres (vetor dinamico) */
    int opcao = OPCAO_SAIR;           /* opcao escolhida no menu principal */
    int criados = 0;                  /* alugueres criados para bicicletas alugadas sem aluguer */
    int anulados = 0;                 /* alugueres em curso anulados por nao baterem com a frota */

    /* calloc em vez de malloc: a memoria fica toda a zeros (incluindo os bytes de
       alinhamento da struct, que tambem sao escritos no ficheiro binario) */
    frota = (Bicicleta *) calloc(CAPACIDADE_MAX, sizeof(Bicicleta));
    /* sem memoria nao da para continuar */
    if (frota == NULL) {
        printf("Erro: memoria insuficiente.\n");
        return 1;
    }

    /* Funcionalidade 3: se houver dados da sessao anterior, usa-os.
       Se a frota gravada faltar (ou estiver corrompida), faz-se a instalacao a
       partir dos .txt. Se so faltar o tarifario, basta rele-lo do .txt (os precos
       nao mudam durante a utilizacao): assim nao se perdem os alugueres. */
    if (lerBicicletasBin(FICH_BICICLETAS_BIN, frota, &numBicicletas) &&
        carregarTarifario(tarifario)) {
        printf("Dados da sessao anterior carregados.\n");
        /* se o ficheiro de alugueres faltar ou estiver corrompido, a lista fica vazia */
        lerAlugueresBin(FICH_ALUGUERES_BIN, &alugueres);

        /* garante que cada aluguer em curso corresponde a uma bicicleta alugada */
        anulados = anularAlugueresInconsistentes(frota, numBicicletas, &alugueres);
        /* so acontece se os binarios nao forem da mesma sessao */
        if (anulados > 0) {
            printf("Aviso: %d aluguer(es) em curso nao batiam certo com a frota e foram anulados.\n",
                   anulados);
        }

        /* garante que todas as bicicletas alugadas tem um aluguer em curso
           (so cria alugueres se o ficheiro de alugueres se perdeu) */
        criados = criarAlugueresEmFalta(frota, numBicicletas, &alugueres);
        /* avisa se foi preciso criar alugueres (ou se faltou memoria para isso) */
        if (criados > 0) {
            printf("Aviso: %d bicicleta(s) alugada(s) sem aluguer registado; foi criado "
                   "um aluguer com inicio no momento em que ficou alugada.\n", criados);
        } else if (criados == FALHA_MEMORIA) {
            printf("Aviso: nao foi possivel registar os alugueres em falta.\n");
        }
    } else {
        printf("Primeira utilizacao: instalacao a partir dos ficheiros .txt\n");

        /* Instalacao: funcionalidades 1 e 2 */
        if (!lerBicicletasTxt(FICH_BICICLETAS_TXT, frota, &numBicicletas) ||
            !lerTarifarioTxt(FICH_TARIFARIO_TXT, tarifario)) {
            free(frota);
            return 1;
        }

        /* as bicicletas que ja vem alugadas no ficheiro ficam com um aluguer em curso */
        if (criarAlugueresEmFalta(frota, numBicicletas, &alugueres) == FALHA_MEMORIA) {
            printf("Aviso: nao foi possivel registar os alugueres das bicicletas ja alugadas.\n");
        }

        /* grava ja os binarios, para que a proxima sessao arranque por eles */
        if (!gravarDados(frota, numBicicletas, tarifario, &alugueres)) {
            printf("Aviso: os dados nao ficaram gravados para a proxima sessao.\n");
        }
    }

    /* ciclo do menu principal: repete ate o utilizador escolher sair */
    do {
        opcao = menuPrincipal(frota, numBicicletas);

        /* executa a funcionalidade escolhida */
        switch (opcao) {
            case OPCAO_LEVANTAMENTO:
                registarLevantamento(frota, numBicicletas, tarifario, &alugueres);
                break;
            case OPCAO_DEVOLUCAO:
                registarDevolucao(frota, numBicicletas, tarifario, &alugueres);
                break;
            case OPCAO_CONSULTA:
                consultarAluguer(&alugueres, tarifario);
                break;
            case OPCAO_CANCELAMENTO:
                cancelarAluguer(frota, numBicicletas, &alugueres, tarifario);
                break;
            case OPCAO_MANUTENCAO:
                gerirManutencao(frota, numBicicletas);
                break;
            case OPCAO_LISTAR_BICICLETAS:
                listarBicicletas(frota, numBicicletas);
                break;
            case OPCAO_ALUGUERES_DIA:
                listarAlugueresDia(&alugueres);
                break;
            case OPCAO_ALUGUERES_EM_CURSO:
                listarAlugueresEmCurso(&alugueres);
                break;
            case OPCAO_TOTAL_FATURADO:
                mostrarTotalFaturado(&alugueres);
                break;
            case OPCAO_TIPO_MAIS_ALUGADO:
                mostrarTipoMaisAlugado(&alugueres);
                break;
            case OPCAO_DURACAO_MEDIA:
                mostrarDuracaoMedia(&alugueres);
                break;
            case OPCAO_GRAVAR:
                /* funcionalidade 17: gravar sempre que o utilizador pedir */
                if (gravarDados(frota, numBicicletas, tarifario, &alugueres)) {
                    printf("Dados gravados.\n");
                } else {
                    printf("Erro: os dados nao ficaram todos gravados.\n");
                }
                break;
            case OPCAO_SAIR:
                printf("A gravar os dados...\n");
                break;
            default:
                /* nao acontece: lerInteiro so aceita opcoes validas */
                break;
        }
    } while (opcao != OPCAO_SAIR);

    /* Funcionalidade 17: ao sair grava obrigatoriamente os dados. Se falhar
       (ex.: disco cheio, ficheiro bloqueado), pergunta se quer tentar outra vez,
       para os dados da sessao nao se perderem sem o utilizador saber. */
    while (!gravarDados(frota, numBicicletas, tarifario, &alugueres)) {
        printf("Erro: os dados nao ficaram todos gravados.\n");
        /* o utilizador desiste (ou a entrada terminou): sai sem gravar */
        if (lerLetra("Tentar gravar outra vez? (s/n): ", RESPOSTAS_SIM_NAO) != RESPOSTA_SIM) {
            printf("Aviso: as alteracoes desta sessao que nao ficaram gravadas perdem-se.\n");
            break;
        }
    }

    libertarListaAlugueres(&alugueres);
    free(frota);
    return 0;
}
