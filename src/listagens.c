#include <stdio.h>
#include "../include/constantes.h"
#include "../include/listagens.h"
#include "../include/utils.h"

/* ===================== Listagem de bicicletas (funcionalidade 10) ===================== */

/* Escreve o cabecalho da tabela de bicicletas em f (o ecra, stdout, ou um ficheiro).
   Recebe um FILE * para a mesma funcao servir para gravar a listagem (funcionalidade 16). */
void escreverCabecalhoBicicletas(FILE *f)
{
    /* sem destino nao ha onde escrever */
    if (f == NULL) {
        return;
    }
    fprintf(f, "%7s  %-10s %-11s %s\n", "Numero", "Tipo", "Estado", "Motivo");
}

/* Escreve uma linha da tabela com os dados de uma bicicleta em f.
   O motivo so aparece nas bicicletas em manutencao. */
void escreverBicicleta(FILE *f, const Bicicleta *b)
{
    /* sem destino ou sem bicicleta nao ha nada para escrever */
    if (f == NULL || b == NULL) {
        return;
    }
    fprintf(f, "%7d  %-10s %-11s %s\n", b->id, nomeTipo(b->tipo),
            descricaoEstadoBicicleta(b->estado), descricaoMotivo(b->motivo));
}

/* Funcionalidade 10: lista todas as bicicletas e o respetivo estado, com paginacao
   (LINHAS_POR_PAGINA bicicletas de cada vez). O utilizador navega com
   s = pagina seguinte, a = pagina anterior, v = voltar ao menu.
   Devolve o numero de paginas da listagem (0 se nao houver bicicletas). */
int listarBicicletas(Bicicleta frota[], int numBicicletas)
{
    int numPaginas = 0;
    int pagina = 0;           /* pagina atual, a contar de 0 */
    int primeira = 0;         /* posicao no vetor da primeira bicicleta da pagina */
    int ultima = 0;           /* posicao a seguir a ultima bicicleta da pagina */
    int i = 0;
    char opcoes[TAM_OPCOES] = "";   /* letras aceites na pagina atual (no maximo 3 + '\0') */
    int n = 0;                      /* numero de letras ja colocadas em opcoes */
    char escolha = PAGINA_SAIR;

    /* valida os parametros: sem bicicletas nao ha nada para listar */
    if (frota == NULL || numBicicletas <= 0) {
        printf("Nao ha bicicletas na frota.\n");
        return 0;
    }

    /* divisao arredondada por excesso: a ultima pagina pode estar incompleta */
    numPaginas = (numBicicletas + LINHAS_POR_PAGINA - 1) / LINHAS_POR_PAGINA;

    /* mostra uma pagina de cada vez ate o utilizador escolher voltar */
    do {
        primeira = pagina * LINHAS_POR_PAGINA;
        ultima = primeira + LINHAS_POR_PAGINA;
        /* a ultima pagina pode ter menos linhas */
        if (ultima > numBicicletas) {
            ultima = numBicicletas;
        }

        printf("\n===== Bicicletas: pagina %d de %d (%d a %d de %d) =====\n",
               pagina + 1, numPaginas, primeira + 1, ultima, numBicicletas);
        escreverCabecalhoBicicletas(stdout);
        /* escreve as bicicletas desta pagina */
        for (i = primeira; i < ultima; i++) {
            escreverBicicleta(stdout, &frota[i]);
        }

        /* so ha uma pagina: nao e preciso navegar */
        if (numPaginas == 1) {
            break;
        }

        /* monta as letras aceites: nao ha "seguinte" na ultima nem "anterior" na primeira */
        n = 0;
        printf("\n");
        /* ha pagina seguinte */
        if (pagina < numPaginas - 1) {
            opcoes[n++] = PAGINA_SEGUINTE;
            printf("%c = seguinte   ", PAGINA_SEGUINTE);
        }
        /* ha pagina anterior */
        if (pagina > 0) {
            opcoes[n++] = PAGINA_ANTERIOR;
            printf("%c = anterior   ", PAGINA_ANTERIOR);
        }
        opcoes[n++] = PAGINA_SAIR;
        opcoes[n] = '\0';
        printf("%c = voltar\n", PAGINA_SAIR);

        escolha = lerLetra("Opcao: ", opcoes);

        /* muda de pagina conforme a escolha (v ou fim da entrada: sai do ciclo) */
        if (escolha == PAGINA_SEGUINTE) {
            pagina++;
        } else if (escolha == PAGINA_ANTERIOR) {
            pagina--;
        }
    } while (escolha == PAGINA_SEGUINTE || escolha == PAGINA_ANTERIOR);

    return numPaginas;
}
