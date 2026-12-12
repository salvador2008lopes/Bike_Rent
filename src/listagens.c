#include <stdio.h>
#include "../include/constantes.h"
#include "../include/listagens.h"
#include <time.h>
#include "../include/utils.h"
#include "../include/ficheiros.h"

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

/* Escreve a lista completa das bicicletas (sem paginacao) em f, com titulo e total.
   E o que fica no ficheiro quando o utilizador grava a listagem da funcionalidade 10. */
void escreverListaBicicletas(FILE *f, Bicicleta frota[], int numBicicletas)
{
    int i = 0;

    /* sem destino ou sem frota nao ha nada para escrever */
    if (f == NULL || frota == NULL || numBicicletas < 0) {
        return;
    }

    fprintf(f, "\n===== Bicicletas da frota =====\n");
    escreverCabecalhoBicicletas(f);
    /* uma linha por bicicleta */
    for (i = 0; i < numBicicletas; i++) {
        escreverBicicleta(f, &frota[i]);
    }
    fprintf(f, "Total: %d bicicleta(s).\n", numBicicletas);
}

/* Funcionalidade 16: pergunta se o utilizador quer gravar a listagem e, se sim,
   escreve a lista completa das bicicletas no ficheiro escolhido. */
static void gravarListaBicicletas(Bicicleta frota[], int numBicicletas)
{
    char nome[TAM_NOME_FICHEIRO] = "";
    FILE *f = abrirFicheiroListagem(nome, TAM_NOME_FICHEIRO);

    /* o utilizador nao quis gravar ou nao foi possivel criar o ficheiro */
    if (f == NULL) {
        return;
    }
    escreverListaBicicletas(f, frota, numBicicletas);
    fecharFicheiroListagem(f, nome);
}

/* Funcionalidade 10: lista todas as bicicletas e o respetivo estado, com paginacao
   (LINHAS_POR_PAGINA bicicletas de cada vez). O utilizador navega com
   s = pagina seguinte, a = pagina anterior, v = voltar ao menu.
   No fim oferece gravar a listagem completa num ficheiro de texto (funcionalidade 16).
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

    /* so pergunta se quer gravar se a entrada nao terminou a meio da navegacao */
    if (escolha != SEM_RESPOSTA) {
        gravarListaBicicletas(frota, numBicicletas);
    }
    return numPaginas;
}

/* ===================== Listagens de alugueres (funcionalidades 11 e 12) ===================== */

/* Escreve o cabecalho da tabela de alugueres em f (ecra ou ficheiro). */
void escreverCabecalhoAlugueres(FILE *f)
{
    /* sem destino nao ha onde escrever */
    if (f == NULL) {
        return;
    }
    fprintf(f, "%5s  %9s  %-9s %-16s  %-16s  %9s  %9s  %s\n", "N.", "Bicicleta", "Tipo",
            "Inicio", "Fim", "Duracao", "Valor", "Estado");
}

/* Escreve uma linha da tabela com os dados de um aluguer em f.
   - terminado: fim, duracao real e valor pago;
   - em curso: "em curso" no fim, duracao ate 'agora' e sem valor (ainda nao pagou);
   - cancelado: sem fim, duracao nem valor. */
void escreverAluguer(FILE *f, const Aluguer *a, time_t agora)
{
    char inicio[TAM_DATA] = "";
    char fim[TAM_DATA] = "-";
    char duracao[TAM_CAMPO] = "-";
    char valor[TAM_CAMPO] = "-";
    long minutos = 0;

    /* sem destino ou sem aluguer nao ha nada para escrever */
    if (f == NULL || a == NULL) {
        return;
    }

    formatarData(a->inicio, inicio, TAM_DATA);

    /* o fim, a duracao e o valor dependem do estado do aluguer */
    if (a->estado == ALUGUER_TERMINADO) {
        formatarData(a->fim, fim, TAM_DATA);
        minutos = (long) difftime(a->fim, a->inicio) / SEGUNDOS_POR_MINUTO;
        snprintf(valor, TAM_CAMPO, "%.2f", a->valor);
    } else if (a->estado == ALUGUER_EM_CURSO) {
        snprintf(fim, TAM_DATA, "em curso");
        minutos = (long) difftime(agora, a->inicio) / SEGUNDOS_POR_MINUTO;
    }

    /* so os alugueres em curso ou terminados tem duracao (nunca negativa) */
    if (a->estado != ALUGUER_CANCELADO) {
        /* o relogio pode estar atrasado em relacao ao inicio */
        if (minutos < 0) {
            minutos = 0;
        }
        snprintf(duracao, TAM_CAMPO, "%ldh%02ldm", minutos / MINUTOS_POR_HORA,
                 minutos % MINUTOS_POR_HORA);
    }

    fprintf(f, "%5d  %9d  %-9s %-16s  %-16s  %9s  %9s  %s\n", a->numero, a->idBicicleta,
            nomeTipo(a->tipo), inicio, fim, duracao, valor, descricaoEstadoAluguer(a->estado));
}

/* Escreve em f os alugueres realizados no dia [inicioDia, fimDia), com titulo e total.
   Conta como realizado nesse dia um aluguer cujo levantamento (inicio) foi nesse dia,
   esteja ja terminado ou ainda em curso. Os cancelados nao contam: foram registados
   por engano, o aluguer nao se realizou.
   Devolve o numero de alugueres escritos. */
int escreverAlugueresDia(FILE *f, const ListaAlugueres *lista, time_t inicioDia, time_t fimDia,
                         time_t agora)
{
    char texto[TAM_DATA] = "";
    int i = 0;
    int total = 0;

    /* sem destino ou sem lista nao ha nada para escrever */
    if (f == NULL || lista == NULL) {
        return 0;
    }

    formatarDia(inicioDia, texto, TAM_DATA);
    fprintf(f, "\n===== Alugueres de %s =====\n", texto);
    /* percorre todos os alugueres e escreve os que comecaram nesse dia */
    for (i = 0; i < lista->num; i++) {
        /* nao cancelado e com inicio dentro do dia [inicioDia, fimDia) */
        if (lista->v[i].estado != ALUGUER_CANCELADO &&
            lista->v[i].inicio >= inicioDia && lista->v[i].inicio < fimDia) {
            /* o cabecalho so aparece se houver pelo menos um aluguer */
            if (total == 0) {
                escreverCabecalhoAlugueres(f);
            }
            escreverAluguer(f, &lista->v[i], agora);
            total++;
        }
    }

    /* escreve o resumo (ou que nao houve nenhum) */
    if (total == 0) {
        fprintf(f, "Nenhum aluguer nesse dia.\n");
    } else {
        fprintf(f, "Total: %d aluguer(es).\n", total);
    }
    return total;
}

/* Funcionalidade 11: pede um dia (Enter = hoje), mostra os alugueres realizados
   nesse dia e oferece gravar a listagem num ficheiro de texto (funcionalidade 16).
   Devolve o numero de alugueres listados. */
int listarAlugueresDia(const ListaAlugueres *lista)
{
    time_t inicioDia = 0;    /* 00:00 do dia escolhido */
    time_t fimDia = 0;       /* 00:00 do dia seguinte (fica de fora) */
    time_t agora = 0;        /* o mesmo instante no ecra e no ficheiro */
    char nome[TAM_NOME_FICHEIRO] = "";
    FILE *f = NULL;
    int total = 0;

    /* valida o parametro recebido */
    if (lista == NULL) {
        return 0;
    }

    /* a entrada terminou antes de indicar o dia */
    if (!lerDia("\nDia (dd/mm/aaaa, Enter = hoje): ", &inicioDia)) {
        return 0;
    }
    fimDia = inicioDiaSeguinte(inicioDia);
    agora = time(NULL);

    total = escreverAlugueresDia(stdout, lista, inicioDia, fimDia, agora);

    f = abrirFicheiroListagem(nome, TAM_NOME_FICHEIRO);
    /* o utilizador quis gravar e o ficheiro foi criado */
    if (f != NULL) {
        escreverAlugueresDia(f, lista, inicioDia, fimDia, agora);
        fecharFicheiroListagem(f, nome);
    }
    return total;
}

/* Escreve em f os alugueres ainda em curso (bicicletas por devolver), com a duracao
   ate 'agora', com titulo e total.
   Devolve o numero de alugueres escritos. */
int escreverAlugueresEmCurso(FILE *f, const ListaAlugueres *lista, time_t agora)
{
    int i = 0;
    int total = 0;

    /* sem destino ou sem lista nao ha nada para escrever */
    if (f == NULL || lista == NULL) {
        return 0;
    }

    fprintf(f, "\n===== Alugueres em curso (bicicletas por devolver) =====\n");
    /* percorre todos os alugueres e escreve os que estao em curso */
    for (i = 0; i < lista->num; i++) {
        /* so interessam os alugueres em curso */
        if (lista->v[i].estado == ALUGUER_EM_CURSO) {
            /* o cabecalho so aparece se houver pelo menos um aluguer */
            if (total == 0) {
                escreverCabecalhoAlugueres(f);
            }
            escreverAluguer(f, &lista->v[i], agora);
            total++;
        }
    }

    /* escreve o resumo (ou que nao ha nenhum) */
    if (total == 0) {
        fprintf(f, "Nao ha alugueres em curso.\n");
    } else {
        fprintf(f, "Total: %d bicicleta(s) por devolver.\n", total);
    }
    return total;
}

/* Funcionalidade 12: mostra os alugueres em curso e oferece gravar a listagem
   num ficheiro de texto (funcionalidade 16).
   Devolve o numero de alugueres listados. */
int listarAlugueresEmCurso(const ListaAlugueres *lista)
{
    time_t agora = time(NULL);   /* o mesmo instante no ecra e no ficheiro */
    char nome[TAM_NOME_FICHEIRO] = "";
    FILE *f = NULL;
    int total = 0;

    /* valida o parametro recebido */
    if (lista == NULL) {
        return 0;
    }

    total = escreverAlugueresEmCurso(stdout, lista, agora);

    f = abrirFicheiroListagem(nome, TAM_NOME_FICHEIRO);
    /* o utilizador quis gravar e o ficheiro foi criado */
    if (f != NULL) {
        escreverAlugueresEmCurso(f, lista, agora);
        fecharFicheiroListagem(f, nome);
    }
    return total;
}
