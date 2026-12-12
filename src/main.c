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
    printf("%d. Sair\n", OPCAO_SAIR);
    printf("==========================================\n");

    return lerInteiro("Opcao: ", OPCAO_SAIR, OPCAO_MAX);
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

    frota = (Bicicleta *) malloc(CAPACIDADE_MAX * sizeof(Bicicleta));
    /* sem memoria nao da para continuar */
    if (frota == NULL) {
        printf("Erro: memoria insuficiente.\n");
        return 1;
    }

    /* Funcionalidade 3: se houver dados da sessao anterior, usa-os.
       So os dois binarios juntos garantem um estado coerente; se faltar
       algum (ou estiver corrompido), faz-se a instalacao a partir dos .txt. */
    if (lerBicicletasBin(FICH_BICICLETAS_BIN, frota, &numBicicletas) &&
        lerTarifarioBin(FICH_TARIFARIO_BIN, tarifario)) {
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
            printf("Aviso: %d bicicleta(s) alugada(s) sem aluguer registado; "
                   "foi criado um aluguer com inicio agora.\n", criados);
        } else if (criados < 0) {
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
        if (criarAlugueresEmFalta(frota, numBicicletas, &alugueres) < 0) {
            printf("Aviso: nao foi possivel registar os alugueres das bicicletas ja alugadas.\n");
        }

        /* grava ja os binarios, para que a proxima sessao arranque por eles */
        if (!gravarBicicletasBin(FICH_BICICLETAS_BIN, frota, numBicicletas) ||
            !gravarTarifarioBin(FICH_TARIFARIO_BIN, tarifario) ||
            !gravarAlugueresBin(FICH_ALUGUERES_BIN, &alugueres)) {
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
            case OPCAO_SAIR:
                printf("A gravar os dados...\n");
                break;
            default:
                /* nao acontece: lerInteiro so aceita opcoes validas */
                break;
        }
    } while (opcao != OPCAO_SAIR);

    /* Ao sair grava sempre o estado atual (parte obrigatoria da funcionalidade 17) */
    if (!gravarBicicletasBin(FICH_BICICLETAS_BIN, frota, numBicicletas) ||
        !gravarAlugueresBin(FICH_ALUGUERES_BIN, &alugueres)) {
        printf("Aviso: os dados desta sessao nao ficaram todos gravados.\n");
    }

    libertarListaAlugueres(&alugueres);
    free(frota);
    return 0;
}
