# Notas para o relatório (GR84)

Ficheiro de apoio: tudo o que deve aparecer no relatório final.
Ir acrescentando à medida que o trabalho avança.

---

## 1. Personalização por grupo

Números de aluno: 35078, 35080, 28495

- Soma: 35078 + 35080 + 28495 = 98653
- Média: 98653 / 3 = 32884,33, arredondada para 32884
- NN = 32884 % 100 = **84**

| Parâmetro | Fórmula | Valor |
|---|---|---|
| CAPACIDADE_MAX | 30 + (84 % 5) × 10 | 70 |
| LIMIAR_DIARIO | 6 + (84 % 3) | 6 horas |
| DESCONTO_LONGA_DURACAO | 5 + (84 % 4) × 5 | 5 % |

Os valores estão definidos como constantes em `include/constantes.h` (nenhum número "mágico" nas fórmulas).

## 2. Decisões tomadas (justificar no relatório)

### Capacidade excedida no ficheiro de instalação
- O ficheiro `Bicicletas_instalacao.txt` tem **100 bicicletas**, mas a capacidade é **70**.
- Decisão: **carregar as primeiras 70 e avisar o utilizador** de que as restantes 30 foram ignoradas.
- Alternativa rejeitada: recusar a instalação por completo. Foi rejeitada porque a loja ficaria sem frota nenhuma.

### Representação do tipo de bicicleta
- O tipo é guardado como um **inteiro (0 a 3)** e não como texto: `TIPO_BTT`, `TIPO_ESTRADA`, `TIPO_ELETRICA`, `TIPO_INFANTIL`.
- Vantagens: comparações mais simples e o tipo serve diretamente de índice no vetor do tarifário (`tarifario[tipo]`).
- As funções `tipoParaIndice()` e `nomeTipo()` (em `utils.c`) fazem a conversão entre texto e índice.

### Validação na leitura dos ficheiros .txt
- O cabeçalho (linha começada por `<`) e as linhas vazias são ignorados.
- Uma linha com id ≤ 0, tipo desconhecido ou estado diferente de D/A/M é ignorada, com um aviso que indica o número da linha.
- No tarifário, os preços têm de ser > 0 e todos os 4 tipos têm de ter preço. Se faltar algum, a instalação falha.

### Persistência em ficheiros binários (funcionalidade 3)
- Ficheiros: `dados/bicicletas.bin` e `dados/tarifario.bin`.
- `bicicletas.bin`: primeiro um `int` com o número de bicicletas, depois o vetor de `Bicicleta`. Assim a leitura sabe quantas ler e valida o número (0 a CAPACIDADE_MAX) antes de ler.
- `tarifario.bin`: só o vetor de `NUM_TIPOS` tarifas (tamanho fixo, não precisa de contador).
- Ao arrancar: se **os dois** binários existirem e forem válidos, usa-os. Se faltar algum ou estiver corrompido, faz a instalação a partir dos .txt. Decisão: carregar só um deles podia misturar dados de sessões diferentes.
- Logo após a instalação gravam-se os binários ("guardar após a 1.ª utilização"), e a frota volta a ser gravada ao sair.
- Testado: 1.ª execução instala e cria os .bin; 2.ª carrega dos .bin; .bin truncado é detetado como corrompido e o programa reinstala; uma alteração feita no .bin (bicicleta 1 de D para M) aparece na sessão seguinte (35 D / 22 A / 13 M).
- Atenção: se a `struct Bicicleta` mudar (ex.: motivo de manutenção na funcionalidade 9), os .bin antigos deixam de ser compatíveis e têm de ser apagados.

### Memória dinâmica
- A frota é um vetor criado com `malloc(CAPACIDADE_MAX * sizeof(Bicicleta))` e é libertado com `free` no fim.

## 3. Problemas encontrados durante o trabalho

- O `Bicicletas_instalacao.txt` foi inicialmente copiado do PDF do Moodle e trazia lixo: URLs, datas e linhas cortadas. Separava os campos com espaços em vez de TAB. Foi corrigido à mão.
- O `Tarifario_instalacao.txt` não foi fornecido como ficheiro. Foi escrito à mão com os dados do enunciado.
- O número mecanográfico do Salvador estava errado no README, e isso dava um NN errado (94). Foi corrigido para 35080 (NN = 84).
- A leitura aceita TAB ou espaços e finais de linha Windows (CRLF), porque usa `sscanf`.

## 4. Estruturas de dados

```c
typedef struct {
    int id;       /* numero da bicicleta (> 0) */
    int tipo;     /* 0 a 3 (TIPO_BTT ... TIPO_INFANTIL) */
    char estado;  /* 'D', 'A' ou 'M' */
} Bicicleta;

typedef struct {
    float precoHora;
    float precoDia;
} Tarifa;   /* vetor Tarifa[NUM_TIPOS], posição = tipo */
```

A fazer: `struct Aluguer`. Pode ser preciso acrescentar o motivo de manutenção à `Bicicleta` (funcionalidade 9).

## 5. Estado das funcionalidades

| # | Funcionalidade | Estado |
|---|---|---|
| 1 | Ler frota do .txt, validar CAPACIDADE_MAX | Feito e testado (70 carregadas, 30 ignoradas: 36 D / 22 A / 12 M) |
| 2 | Ler tarifário do .txt | Feito e testado |
| 3 | Carregar binários da sessão anterior | Feito e testado (frota + tarifário; alugueres quando existir a funcionalidade 5) |
| 4 | Contagens no menu principal | Função `contarPorEstado` feita; falta o menu |
| 5 | Levantamento | Por fazer |
| 6 | Devolução + cálculo do valor | Por fazer |
| 7 | Consultar aluguer | Por fazer |
| 8 | Cancelar aluguer | Por fazer |
| 9 | Manutenção (a/r/o) e reverter | Por fazer |
| 10 | Listar bicicletas com paginação | Por fazer |
| 11 | Alugueres de um dia | Por fazer |
| 12 | Alugueres em curso | Por fazer |
| 13 | Total faturado entre datas | Por fazer |
| 14 | Tipo mais alugado num intervalo | Por fazer |
| 15 | Duração média (geral e por tipo) | Por fazer |
| 16 | Gravar listagem em .txt | Por fazer |
| 17 | Gravar binários ao sair | Parcial: a frota é gravada ao sair; falta "gravar quando solicitado" (menu) e alugueres |

## 6. Casos de teste para a regra de preços (usar na funcionalidade 6)

H = horas arredondadas por excesso; LIMIAR = 6; desconto = 5 % se 4 ≤ H < 6.

| Duração | H | Cálculo (BTT: 1,00 €/h, 6,00 €/dia) | Valor |
|---|---|---|---|
| 0h30 | 1 | 1 × 1,00 | 1,00 € |
| 1h05 | 2 | 2 × 1,00 | 2,00 € |
| 3h00 | 3 | 3 × 1,00 | 3,00 € |
| 4h00 | 4 | 4 × 1,00 − 5 % | 3,80 € |
| 5h10 | 6 | ≥ limiar: 1 dia × 6,00 | 6,00 € |
| 24h00 | 24 | 1 dia × 6,00 | 6,00 € |
| 25h00 | 25 | 2 dias × 6,00 | 12,00 € |

## 7. Como compilar e executar

Na pasta GR84:

```
gcc -Wall src/*.c -o bikerent.exe
.\bikerent.exe
```

(gcc do MSYS2.) Para voltar a fazer a instalação a partir dos .txt, apagar `dados/*.bin`.

O programa tem de ser executado a partir da pasta GR84, porque os caminhos `dados/...` são relativos.

## 8. Checklist da entrega (GR84.zip)

- [ ] `GR84_identificacao.txt` (elementos, NN e os 3 parâmetros)
- [ ] Relatório em PDF (máx. 10 páginas, da Introdução à Conclusão; funcionalidades implementadas **e não implementadas**)
- [ ] Vídeo (máx. 3 min)
- [ ] Código-fonte
- [ ] Listagens .txt geradas
- [ ] Ficheiros binários de utilização
