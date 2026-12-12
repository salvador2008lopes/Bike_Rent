# Guia de estudo para a defesa — BikeRent (GR84)

> Como usar este guia: lê primeiro as secções 1 a 3 (a "fotografia" do programa).
> Depois estuda as funcionalidades (secção 4) com o código aberto ao lado.
> Antes da defesa, faz as perguntas da secção 7 em voz alta e experimenta 2 ou 3
> alterações da secção 8 no teu computador.

---

## 1. O programa numa página

**O que faz:** gere uma loja de aluguer de bicicletas. Bicicletas (frota), preços (tarifário) e alugueres. Tudo fica gravado em ficheiros binários entre sessões.

**Parâmetros do grupo (NN = 84)**

| Constante | Fórmula | Valor |
|---|---|---|
| `CAPACIDADE_MAX` | 30 + (84 % 5) × 10 | **70** bicicletas |
| `LIMIAR_DIARIO` | 6 + (84 % 3) | **6** horas |
| `DESCONTO_LONGA_DURACAO` | 5 + (84 % 4) × 5 | **5** % |

NN = média dos 3 números (35080, 35078, 28495) = 32884,33 → 32884 → 32884 % 100 = **84**.

**Compilar e correr** (na pasta do projeto):
```
gcc -Wall src/*.c -o bikerent
./bikerent            (Windows: .\bikerent.exe)
```
Para recomeçar do zero (instalação a partir dos .txt): apagar `dados/*.bin`.

---

## 2. Mapa dos ficheiros

| Ficheiro | O que tem | Funcionalidades |
|---|---|---|
| `main.c` | menu principal, arranque, ciclo do menu, gravação ao sair | 3, 4, 17 |
| `ficheiros.c` | ler `.txt` de instalação, ler/gravar `.bin`, abrir/fechar ficheiros de listagens | 1, 2, 3, 16, 17 |
| `bicicletas.c` | contagens, procuras na frota, manutenção | 4, 9 |
| `alugueres.c` | lista dinâmica de alugueres, levantamento, devolução, preços, consulta, cancelamento | 5, 6, 7, 8 |
| `listagens.c` | tabelas de bicicletas e de alugueres, paginação | 10, 11, 12 |
| `estatisticas.c` | total faturado, tipo mais alugado, duração média | 13, 14, 15 |
| `utils.c` | leitura do teclado (números, letras, datas, nomes), datas, nomes dos tipos | todas |
| `constantes.h` | **todas** as constantes (nenhum número "mágico" no código) | — |

Cada `.c` tem o seu `.h` com as declarações. Os `.h` têm *include guards* (`#ifndef ... #define ... #endif`) para não serem incluídos duas vezes.

---

## 3. Estruturas de dados

```c
typedef struct {
    int id;          /* número da bicicleta (> 0, único) */
    int tipo;        /* 0 BTT, 1 ESTRADA, 2 ELETRICA, 3 INFANTIL */
    char estado;     /* 'D' disponível, 'A' alugada, 'M' manutenção */
    char motivo;     /* em 'M': 'a' avaria, 'r' revisão, 'o' outro; senão '-' */
    time_t desde;    /* instante em que ficou no estado atual (0 = desde sempre) */
} Bicicleta;

typedef struct {
    float precoHora;
    float precoDia;
} Tarifa;            /* vetor Tarifa tarifario[4]; a posição é o tipo */

typedef struct {
    int numero;       /* 1, 2, 3, ... nunca se repete */
    int idBicicleta;
    int tipo;         /* guardado para as estatísticas */
    time_t inicio;
    time_t fim;       /* 0 enquanto está em curso */
    float valor;      /* 0 enquanto está em curso */
    char estado;      /* 'C' em curso, 'T' terminado, 'X' cancelado */
} Aluguer;

typedef struct {
    Aluguer *v;       /* vetor dinâmico */
    int num;          /* quantos alugueres há */
    int capacidade;   /* quantas posições estão reservadas */
} ListaAlugueres;
```

**Onde vive cada coisa em memória**

| Dado | Como | Porquê |
|---|---|---|
| Frota | `calloc(CAPACIDADE_MAX, sizeof(Bicicleta))` | tamanho máximo conhecido (70); `calloc` põe tudo a zeros |
| Tarifário | vetor normal `Tarifa tarifario[NUM_TIPOS]` | tamanho fixo (4) |
| Alugueres | vetor que cresce com `realloc`, de 10 em 10 | não se sabe quantos vão existir |

**Porque é que o tipo é um `int` e não texto?** Comparar é mais simples (`==` em vez de `strcmp`) e o tipo serve diretamente de índice no tarifário: `tarifario[tipo].precoHora`.

**Para que serve o `desde`?** Para não haver dois alugueres da mesma bicicleta ao mesmo tempo. Um levantamento nunca pode começar antes de a bicicleta ter ficado disponível.

---

## 4. As 17 funcionalidades

### Arranque (1, 2, 3)

```
existe bicicletas.bin E tarifario.bin válidos?
   ├─ sim → carrega os .bin (+ alugueres.bin) → verifica coerência → menu
   └─ não → lê os .txt (instalação) → cria alugueres para as 'A' → grava os .bin → menu
```

| # | Função | Ideia principal |
|---|---|---|
| 1 | `lerBicicletasTxt` | lê linha a linha com `fgets` + `sscanf`; carrega as primeiras **70**, avisa que ignorou **30**; rejeita linhas mal formadas e ids repetidos |
| 2 | `lerTarifarioTxt` | `tarifario[tipo] = preços`; se faltar algum tipo, a instalação falha |
| 3 | `lerBicicletasBin`, `lerTarifarioBin`, `lerAlugueresBin` | formato: primeiro um `int` com a quantidade, depois o vetor (`fwrite`/`fread`); **cada campo é validado** ao carregar |

- As 22 bicicletas que vêm 'A' no `.txt` recebem um aluguer em curso (n.º 1 a 22) → o primeiro aluguer feito na loja é o **n.º 23**.
- Se o `alugueres.bin` se perder, `criarAlugueresEmFalta` recria os alugueres das bicicletas alugadas.

### Menu (4)

- `menuPrincipal` mostra **sempre** "Disponiveis | Alugadas | Manutencao" com `contarPorEstado`.
- Ciclo `do { ... } while (opcao != OPCAO_SAIR)` com `switch`.

### Alugueres (5 a 8)

| # | Função | Ideia principal |
|---|---|---|
| 5 | `registarLevantamento` | escolhe o tipo → data/hora (Enter = agora) → `procurarDisponivel` dá a 1.ª bicicleta livre → bicicleta passa a 'A' → talão |
| 6 | `registarDevolucao` | pede a bicicleta → data/hora (≥ início, ≤ agora) → `horasFaturadas` + `calcularValor` → aluguer 'T', bicicleta 'D' → talão |
| 7 | `consultarAluguer` | procura pelo número; mostra conforme o estado (em curso: "valor se devolver agora") |
| 8 | `cancelarAluguer` | só alugueres **em curso**, com confirmação s/n; o aluguer fica 'X' (não é apagado) e a bicicleta volta a 'D' |

### Bicicletas (9, 10)

| # | Função | Ideia principal |
|---|---|---|
| 9 | `gerirManutencao` | submenu: marcar (só bicicletas 'D', motivo a/r/o) ou reverter (volta a 'D') |
| 10 | `listarBicicletas` | 10 por página, 7 páginas; `s` seguinte, `a` anterior, `v` voltar |

### Listagens e estatísticas (11 a 15)

| # | Função | O que conta |
|---|---|---|
| 11 | `listarAlugueresDia` | alugueres **levantados** nesse dia; cancelados não |
| 12 | `listarAlugueresEmCurso` | estado 'C' |
| 13 | `mostrarTotalFaturado` | alugueres **terminados** com **devolução** entre as duas datas (é quando se paga) |
| 14 | `mostrarTipoMaisAlugado` | alugueres levantados no intervalo, por tipo; **empates mostram todos** |
| 15 | `mostrarDuracaoMedia` | só **terminados**; tempo real em minutos; média geral = soma / n (não é a média das médias) |

### Ficheiros (16, 17)

| # | Função | Ideia principal |
|---|---|---|
| 16 | `abrirFicheiroListagem`, `fecharFicheiroListagem` | depois de cada listagem: "Gravar? (s/n)" → nome → `.txt` acrescentado → confirma se já existe |
| 17 | `gravarDados` | opção 12 do menu + **obrigatoriamente ao sair**; se falhar, pergunta se tenta outra vez |

**O truque da 16:** cada listagem tem uma função `escrever...(FILE *f, ...)`. É chamada com `stdout` (ecrã) e, se o utilizador quiser, com o ficheiro. O ficheiro fica igual ao ecrã e o código não se repete.

---

## 5. A regra de preços

```
H = horas arredondadas por excesso (mínimo 1)        → horasFaturadas()

H < 6   →  valor = precoHora × H
           se H ≥ 4 → desconto de 5 %
H ≥ 6   →  valor = precoDia × D,  D = H/24 arredondado por excesso
                                                     → calcularValor()
no fim: arredondar ao cêntimo
```

**Arredondar por excesso sem `math.h`:** `(a + b - 1) / b` em inteiros.
- Horas: `(segundos + 3599) / 3600` → 1h05 = 3900 s → (3900 + 3599) / 3600 = **2**
- Dias: `(H + 23) / 24` → 25 h → 48 / 24 = **2**

**Exemplos (BTT: 1,00 €/h, 6,00 €/dia)**

| Duração | H | Conta | Valor |
|---|---|---|---|
| 0h30 | 1 | 1 × 1,00 | 1,00 |
| 1h05 | 2 | 2 × 1,00 | 2,00 |
| 4h00 | 4 | 4 × 1,00 − 5 % | 3,80 |
| 5h10 | 6 | 1 dia × 6,00 | 6,00 |
| 25h00 | 25 | 2 dias × 6,00 | 12,00 |

**Arredondamento ao cêntimo:** ESTRADA 5 h = 7,50 × 0,95 = **7,125** → 7,13.
`valor = (long)(valor * 100 + 0.5) / 100.0`
(o `printf("%.2f")` sozinho mostraria 7,12, porque arredonda metades para o número par)

---

## 6. Conceitos de C que vão perguntar

| Conceito | Onde está | Resposta curta |
|---|---|---|
| `malloc` / `calloc` | frota (`main.c`), `lerAlugueresBin` | reservam memória em tempo de execução; `calloc` também põe a zeros |
| `realloc` | `adicionarAluguer` | aumenta o vetor; usa-se um ponteiro auxiliar (`maior`) porque, se falhar, devolve `NULL` e o vetor antigo perdia-se |
| `free` | fim do `main`, `libertarListaAlugueres` | liberta a memória reservada |
| Passagem por referência | `int *numBicicletas`, `ListaAlugueres *lista` | a função altera a variável de quem a chamou |
| Vetores como parâmetro | `Bicicleta frota[]` | passa o endereço do 1.º elemento: alterações ficam feitas |
| `const` | `const ListaAlugueres *lista` | a função promete não alterar os dados |
| `static` (função) | `escolherTipo`, `criarInstante` | só é visível dentro do seu `.c` |
| `static` (variável local) | `nomes[]` em `nomeTipo` | existe durante todo o programa (pode devolver-se o ponteiro) |
| `fgets` em vez de `scanf` | `lerLinha` | lê a linha toda; o lixo não fica no buffer do teclado |
| `strtol` | `lerInteiro` | deteta texto inválido e números grandes demais (`errno == ERANGE`) |
| `fopen` modos | `"r"`, `"w"`, `"rb"`, `"wb"` | texto / binário, ler / escrever (o `"w"` apaga o conteúdo) |
| `fread` / `fwrite` | `ficheiros.c` | copiam bytes da memória para o ficheiro e vice-versa; devolvem quantos elementos copiaram |
| `time_t` | `Aluguer.inicio/fim` | segundos desde 1970; subtrair dá a duração (`difftime`) |
| `mktime` | `criarInstante`, `inicioDiaSeguinte` | data → `time_t`; "corrige" datas impossíveis (31/02 → 03/03), por isso compara-se o resultado com o que foi escrito |
| `localtime` + `strftime` | `formatarData` | `time_t` → texto `dd/mm/aaaa hh:mm` |
| `FILE *` / `stdout` | `escrever...(FILE *f)` | o ecrã também é um `FILE *`, por isso a mesma função escreve no ecrã ou num ficheiro |
| `#define` | `constantes.h` | constantes; o pré-processador substitui antes de compilar |
| Include guards | todos os `.h` | evitam definições repetidas |
| `switch` | menus, descrições dos estados | escolher entre vários valores de um `int`/`char` |
| `do ... while` | ciclo do menu, paginação | o corpo corre pelo menos uma vez |

---

## 7. Perguntas prováveis (com resposta)

**Ficheiros e persistência**
- *Porque é que há binários e .txt?* Os `.txt` são só para a instalação (enunciado). Depois o programa arranca sempre pelos `.bin` (funcionalidade 3).
- *Como sabe quantas bicicletas ler do .bin?* O primeiro `int` do ficheiro é a quantidade.
- *E se o .bin estiver estragado?* Valida o número e cada campo (tipo 0 a 3, estado D/A/M, id > 0 e único...). Se falhar, diz "corrompido" e reinstala a partir dos `.txt`.
- *Porque é que os dois binários (frota e tarifário) têm de estar bons?* Para não misturar dados de sessões diferentes.
- *Quando se grava?* Na instalação, quando o utilizador pede (opção 12) e ao sair (obrigatório).

**Lógica**
- *Como é escolhida a bicicleta no levantamento?* A primeira disponível desse tipo, no vetor, que já estava livre na data indicada (`procurarDisponivel`).
- *Porque é que o levantamento pede data?* Para registar alugueres depois de acontecerem e para demonstrar os preços sem esperar horas. Nunca pode ser no futuro.
- *Porque é que a devolução não pode ser no futuro?* A bicicleta ficaria livre "antes de ser devolvida" e podia haver dois alugueres sobrepostos.
- *Porque é que o cancelamento não apaga o aluguer?* Para o número não ser reutilizado e o histórico ficar completo. Os cancelados não contam para estatísticas.
- *Porque é que não se cancela um aluguer terminado?* Já foi pago.
- *Porque é que uma bicicleta alugada não pode ir para manutenção?* Não está na loja; tem de ser devolvida primeiro.
- *O que acontece no empate do tipo mais alugado?* Mostra todos os empatados (escolher um seria arbitrário).
- *A faturação conta pelo início ou pelo fim?* Pelo fim (devolução), porque é quando o cliente paga.

**Normas do enunciado**
- *Têm variáveis globais?* Não. Tudo é passado por parâmetro a partir do `main`.
- *Números mágicos?* Não. Estão todos em `constantes.h` (83 constantes).
- *Validam os parâmetros?* Sim. Todas as funções que recebem ponteiros verificam `NULL`, tamanhos e intervalos.
- *Como validam o que o utilizador escreve?* `lerInteiro` (intervalo), `lerLetra` (letras aceites), `lerDataHora`/`lerDia` (datas que existem), `lerNomeFicheiro`. Todas repetem a pergunta até a resposta ser válida.

**Testes**
- *Como testaram?* Mais de 120 testes automáticos com entradas preparadas, os 7 casos da tabela de preços, e o AddressSanitizer (deteta acessos fora da memória e fugas).

---

## 8. Alterações que podem pedir (e como fazer)

> Regra de ouro: quase tudo se muda em `constantes.h`. É para isso que lá está.

**8.1 Mudar o número de bicicletas por página para 5**
```c
#define LINHAS_POR_PAGINA 5      /* constantes.h */
```

**8.2 Mudar o desconto, o limiar ou a capacidade** → as 3 constantes do grupo em `constantes.h`.

**8.3 Mostrar o valor no talão de levantamento com o preço de 1 hora**
```c
/* em mostrarTalaoLevantamento (alugueres.c) */
printf("1 hora custa:   %.2f EUR\n", calcularValor(tarifario[aluguer->tipo], 1));
```

**8.4 Contar quantas bicicletas há em manutenção por motivo**
```c
int contarPorMotivo(Bicicleta frota[], int numBicicletas, char motivo)
{
    int i = 0;
    int total = 0;

    /* percorre a frota e conta as que estao em manutencao com esse motivo */
    for (i = 0; i < numBicicletas; i++) {
        /* esta bicicleta tem o motivo pedido */
        if (frota[i].estado == ESTADO_MANUTENCAO && frota[i].motivo == motivo) {
            total++;
        }
    }
    return total;
}
```
(Mesmo padrão que `contarPorEstado`.)

**8.5 Listar só as bicicletas de um tipo**
```c
/* dentro de uma nova funcao: pedir o tipo e filtrar */
tipo = lerInteiro("Tipo (1 a 4): ", 1, NUM_TIPOS) - 1;
escreverCabecalhoBicicletas(stdout);
for (i = 0; i < numBicicletas; i++) {
    /* so as bicicletas do tipo escolhido */
    if (frota[i].tipo == tipo) {
        escreverBicicleta(stdout, &frota[i]);
    }
}
```

**8.6 Acrescentar uma opção ao menu**
1. `constantes.h`: `#define OPCAO_NOVA 13` e mudar `OPCAO_MAX` para `OPCAO_NOVA`.
2. `menuPrincipal`: `printf("%d. Nova\n", OPCAO_NOVA);`
3. `switch` do `main`: `case OPCAO_NOVA: novaFuncao(...); break;`

**8.7 Acrescentar um 5.º tipo de bicicleta (ex.: TANDEM)**
1. `constantes.h`: `NUM_TIPOS 5` e `#define TIPO_TANDEM 4`.
2. `utils.c` → `nomeTipo`: acrescentar `"TANDEM"` ao vetor `nomes`.
3. `Tarifario_instalacao.txt`: acrescentar a linha de preços.
4. Apagar os `.bin` (o tarifário gravado passa a ter outro tamanho).

**8.8 Acrescentar um campo ao aluguer (ex.: nome do cliente)**
1. `struct Aluguer`: `char cliente[TAM_NOME];` (+ constante).
2. `registarLevantamento`: pedir o nome (com `lerLinha`) e copiar com `strncpy`.
3. Talões e `escreverAluguer`: mostrar o campo.
4. **Apagar os `.bin`** porque o tamanho da `struct` mudou. Esta é a pergunta-armadilha: um `.bin` antigo deixa de ser compatível.

**8.9 Ordenar a listagem de alugueres pelo início**
Algoritmo de ordenação simples (por seleção ou bolha) sobre uma **cópia** do vetor, comparando `v[i].inicio`. Não se ordena o original, porque `proximoNumeroAluguer` conta com o último aluguer estar no fim.

**8.10 Procurar um aluguer mais depressa**
Os números estão sempre por ordem crescente → dá para usar **pesquisa binária** em `procurarAluguerPorNumero` (O(log n) em vez de O(n)).

---

## 9. Limitações conhecidas (e como se melhoraria)

| Limitação | Melhoria possível |
|---|---|
| Se o programa for abaixo a meio de gravar, o `.bin` pode ficar estragado (é detetado e reinstala, mas perde-se o histórico) | gravar num ficheiro temporário e depois `rename` |
| O tempo de manutenção não é registado | guardar o início da manutenção e um histórico de manutenções |
| Ao cancelar, a bicicleta fica disponível desde o início do aluguer cancelado (e não desde a devolução anterior) | guardar o `desde` anterior no aluguer |
| Os `.bin` dependem do tamanho das `struct` (mudam entre compiladores/computadores) | gravar campo a campo, ou num formato de texto |
| Valores em `float` | guardar os valores em cêntimos (`int`) para não haver erros de arredondamento |
| Procuras lineares (O(n)) | pesquisa binária nos alugueres (estão ordenados pelo número) |

---

## 10. Demonstração rápida (para o vídeo ou para a defesa)

1. Apagar `dados/*.bin`, compilar e correr → "Primeira utilizacao", 70 carregadas, 30 ignoradas.
2. **Opção 6** → paginação (s / a / v) → gravar em `bicicletas.txt`.
3. **Opção 1** → tipo 1 → data de hoje às 08:00 → talão do aluguer n.º 23.
4. **Opção 2** → bicicleta do talão → Enter (agora) → talão com o cálculo.
5. **Opção 3** → 23 → "Terminado" e o valor pago.
6. **Opção 1** → tipo 2 → Enter. **Opção 4** → cancelar esse aluguer (s).
7. **Opção 5** → marcar a bicicleta 2 com motivo `a` → **opção 6** mostra "Manutencao avaria".
8. **Opções 7, 8, 9, 10, 11** → listagens e estatísticas de hoje.
9. **Opção 12** → "Dados gravados." → **0** → sair. Voltar a correr → "Dados da sessao anterior carregados".
