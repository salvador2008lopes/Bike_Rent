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

### Menu e leitura de opções (funcionalidade 4)
- O menu principal é um ciclo `do...while` em `main.c`. A função `menuPrincipal` volta a contar D/A/M sempre que é mostrada, por isso os números estão sempre atualizados.
- Todas as leituras de números passam por `lerInteiro` (`utils.c`): lê a linha inteira com `fgets` e só aceita um inteiro dentro dos limites. Assim, texto como "abc" ou "3x" não estraga o buffer do teclado e o programa volta a perguntar.
- Só aparecem no menu as opções já implementadas (`OPCAO_MAX` em `constantes.h` aumenta com cada nova funcionalidade).

### Levantamento (funcionalidade 5)
- O utilizador escolhe o tipo (1 a 4, ou 0 para voltar). Para ajudar, a lista mostra o preço/hora, o preço/dia e quantas bicicletas desse tipo estão disponíveis.
- O sistema atribui a **primeira** bicicleta disponível desse tipo (`procurarDisponivel`). Se não houver nenhuma, avisa e não regista nada.
- O número do aluguer é sequencial: o do último aluguer + 1 (o primeiro é 1). Como os alugueres nunca são apagados (os cancelados ficam com estado `X`), o número nunca se repete.
- A bicicleta só passa a `A` depois de o aluguer ficar guardado na lista; se faltar memória, nada muda.
- O tipo também fica guardado no aluguer, para as estatísticas (funcionalidades 14 e 15) não dependerem da frota.
- As bicicletas que já vêm com estado `A` no ficheiro de instalação não traziam aluguer associado (o enunciado não dá esses dados). Decisão: na instalação cria-se um aluguer em curso para cada uma, com início na data/hora da instalação (`criarAlugueresEmFalta`). Assim todas as bicicletas alugadas podem ser devolvidas e aparecem nos alugueres em curso. Por isso, numa instalação nova, os alugueres 1 a 22 são estas bicicletas e o primeiro levantamento feito na loja é o n.º 23.

### Devolução (funcionalidade 6)
- O utilizador indica o **número da bicicleta** (é o que o cliente entrega ao balcão). O programa verifica que a bicicleta existe e está alugada, e procura o aluguer em curso dessa bicicleta.
- A data/hora de devolução é pedida no formato `dd/mm/aaaa hh:mm`; **Enter = agora**. Decisão: poder indicar a hora serve para registar uma devolução depois de ela ter acontecido e para demonstrar a regra de preços sem esperar horas. Datas impossíveis (31/02, 25:00) e datas anteriores ao início são rejeitadas. Como o `mktime` "corrige" datas impossíveis, o programa compara o resultado com o que foi escrito.
- H = segundos de uso arredondados por excesso para horas: `(segundos + 3599) / 3600`. Decisão: **mínimo de 1 hora** (uma devolução imediata paga 1 h).
- D = H / 24 arredondado por excesso: `(H + 23) / 24`.
- Desconto: com H entre 4 e LIMIAR_DIARIO − 1, valor × (100 − 5) / 100.
- O aluguer fica com o fim, o valor e o estado `T`, e a bicicleta volta a `D`. O talão mostra o início, o fim, a duração real, as horas faturadas, a regra aplicada (com o desconto, se houver) e o total.
- As funções `horasFaturadas` e `calcularValor` estão separadas para poderem ser reutilizadas nas funcionalidades 7, 13 e 15.

### Normas do enunciado (revisão feita na funcionalidade 6)
- Todos os `if`, `for`, `while` e `switch` têm um comentário antes.
- As funções que recebem vetores ou ponteiros validam-nos (NULL, tamanhos ≤ 0, tipo fora de 0 a 3, id ≤ 0).
- Todas as constantes de tempo e da regra de preços estão em `constantes.h` (3600, 24, 4, 100, ...).

### Persistência dos alugueres
- `dados/alugueres.bin`: um `int` com o número de alugueres, depois o vetor de `Aluguer`. Na leitura reserva-se com `malloc` exatamente esse número.
- Se o ficheiro não existir (ainda não houve alugueres) ou estiver corrompido, a lista começa vazia e as bicicletas alugadas recebem um aluguer novo (ver "Revisão de erros").
- Se o `bicicletas.bin` ou o `tarifario.bin` estiver corrompido, o programa reinstala a partir dos .txt e o histórico de alugueres anterior perde-se (não faria sentido manter alugueres de bicicletas que podem já não existir).
- É gravado na instalação e ao sair.

### Consulta de um aluguer (funcionalidade 7)
- O utilizador indica o **número do aluguer** (o que vem no talão). Antes de perguntar, o programa mostra o intervalo de números existentes (ex.: "n. 1 a 23").
- Mostra os dados conforme o estado: **em curso** mostra a duração até agora e o valor que pagaria se devolvesse agora (usa as mesmas `horasFaturadas` e `calcularValor` da devolução); **terminado** mostra o fim, a duração, as horas faturadas e o valor pago; **cancelado** mostra o levantamento e valor 0 (preparado para a funcionalidade 8).
- Testado: aluguer em curso, aluguer terminado (os 7 casos da tabela de preços dão o mesmo valor no talão e na consulta), número inexistente, texto em vez de número, 0 para voltar.

### Revisão de erros (feita antes da funcionalidade 7)
- **Bicicletas alugadas sem aluguer:** se o `alugueres.bin` faltasse ou estivesse corrompido, as bicicletas `A` ficavam sem aluguer e nunca mais podiam ser devolvidas. Agora, ao arrancar, `criarAlugueresEmFalta` cria um aluguer em curso (início = agora) para cada bicicleta alugada que não tenha nenhum, e avisa o utilizador. A mesma função é usada na instalação.
- **Números de bicicleta repetidos no .txt:** eram aceites. Agora a linha repetida é ignorada com aviso (cada bicicleta é identificada pelo número).
- **Ficheiro de bicicletas sem nenhuma válida:** a instalação continuava com a frota vazia. Agora falha com erro.
- **Binários com valores inválidos:** um `.bin` com o tamanho certo mas conteúdo estragado era aceite. Um tipo fora de 0 a 3 dava depois um acesso fora do vetor `tarifario[tipo]`. Agora cada bicicleta (id, tipo, estado, id repetido) e cada aluguer (número, bicicleta, tipo, estado, ordem dos números) é validado ao carregar.
- **Linhas muito compridas no teclado:** o resto da linha ficava no buffer e era lido como a resposta seguinte. A função `lerLinha` descarta o resto.
- **Gravação ao sair:** se falhasse, não havia aviso. Agora avisa.
- Executáveis do Mac (`bikerent`, `bike_rent`, `bike_rent.dSYM`) tinham ido para o repositório; foram retirados e acrescentados ao `.gitignore`.
- Testado: `alugueres.bin` apagado (23 alugueres recriados), `alugueres.bin` com estado inválido, `bicicletas.bin` com tipo inválido (reinstala), id repetido no .txt, .txt sem bicicletas, fim da entrada (Ctrl+D) a meio de um menu.

### Datas dos alugueres e alugueres sobrepostos (revisão antes da funcionalidade 8)
- **Erro encontrado:** a devolução aceitava datas no futuro. Devolvendo hoje a bicicleta 1 com a data de amanhã, ela ficava disponível e podia ser alugada já, o que dava dois alugueres da mesma bicicleta ao mesmo tempo e estragava as estatísticas (funcionalidades 11 a 15).
- **Correção:** cada bicicleta guarda `desde`, o instante em que ficou no estado atual. Regras:
  - o levantamento pede a data/hora (Enter = agora). Não pode ser no futuro, e a bicicleta atribuída é a primeira do tipo que já estava disponível nesse instante (`desde` ≤ início);
  - a devolução não pode ser antes do início nem no futuro; a bicicleta fica disponível desde a devolução;
  - ao cancelar, a bicicleta fica disponível desde o início do aluguer cancelado (o aluguer não aconteceu);
  - ao marcar ou reverter uma manutenção, `desde` = agora.
- As bicicletas que vêm do ficheiro de instalação ficam com `desde = 0` ("desde sempre"), porque não se sabe desde quando estão disponíveis. Assim é possível registar levantamentos com data anterior à instalação, por exemplo para demonstrar a regra de preços sem esperar horas. As que vêm alugadas ficam alugadas desde a instalação.
- Decisão: poder indicar a data/hora no levantamento serve para registar um aluguer depois de ele ter acontecido e para ter histórico de vários dias para as listagens e estatísticas.
- Limitação conhecida: depois de um cancelamento a bicicleta fica disponível desde o início do aluguer cancelado, e não desde a devolução anterior (é um limite seguro, só um pouco mais restritivo).
- Ao arrancar, os alugueres em curso que não batem certo com a frota (bicicleta inexistente, não alugada ou com dois alugueres em curso) são anulados com aviso (`anularAlugueresInconsistentes`). Só acontece se os `.bin` não forem da mesma sessão.

### Cancelamento (funcionalidade 8)
- Pede o **número do aluguer** (está no talão). Só um aluguer **em curso** pode ser cancelado: um aluguer terminado já foi pago, e um cancelado não se cancela de novo.
- Mostra o aluguer e pede confirmação (s/n), porque não se pode desfazer.
- O aluguer **não é apagado**: fica com estado `X`. Assim o número nunca é reutilizado e o histórico fica completo. Os cancelados não contam para a faturação nem para as estatísticas.
- A bicicleta volta a `D`.

### Manutenção (funcionalidade 9)
- Submenu: 1 = marcar, 2 = reverter, 0 = voltar.
- Marcar: só uma bicicleta **disponível** pode ir para manutenção. Uma alugada tem de ser devolvida primeiro (não está na loja). Motivo: `a` avaria, `r` revisão periódica, `o` outro (aceita maiúsculas). O motivo fica guardado na bicicleta (`motivo`) e aparece na listagem.
- Reverter: mostra primeiro as bicicletas em manutenção (com o motivo) e pede o número; a bicicleta volta a `D` e o motivo a `-`.
- As bicicletas que já vêm em manutenção no ficheiro de instalação ficam com motivo `o` (outro), porque o ficheiro não indica o motivo.

### Listagem de bicicletas (funcionalidade 10)
- `LINHAS_POR_PAGINA` = 10 bicicletas por página; com 70 bicicletas são 7 páginas. O título mostra "pagina x de y (a a b de n)".
- Navegação: `s` seguinte, `a` anterior, `v` voltar. Na primeira página não é aceite `a` e na última não é aceite `s`.
- As linhas são escritas por `escreverCabecalhoBicicletas` e `escreverBicicleta`, que recebem um `FILE *`. Agora escrevem no ecrã (`stdout`); na funcionalidade 16 as mesmas funções vão escrever num ficheiro .txt, sem repetir código.

### Alugueres de um dia (funcionalidade 11)
- Pede o dia no formato `dd/mm/aaaa` (Enter = hoje). Dias que não existem (31/02) e formatos errados são recusados.
- Decisão: um aluguer "realizado num dia" é um aluguer cujo **levantamento** foi nesse dia. Aparecem os terminados e os que ainda estão em curso. Os **cancelados não aparecem**, porque foram registados por engano e o aluguer não se realizou.
- O dia é o intervalo [00:00 desse dia, 00:00 do dia seguinte). O dia seguinte é calculado com `mktime` (dia + 1) e não somando 24 h, porque nos dias de mudança da hora de verão um dia tem 23 ou 25 horas (`inicioDiaSeguinte`).
- Tabela: número, bicicleta, tipo, início, fim, duração, valor e estado. Num aluguer em curso o fim é "em curso", a duração é até agora e o valor é "-" (ainda não pagou).

### Alugueres em curso (funcionalidade 12)
- Lista todos os alugueres com estado `C` (bicicletas por devolver), com a mesma tabela da funcionalidade 11, e o total no fim.
- As duas listagens usam `escreverCabecalhoAlugueres` e `escreverAluguer`, que recebem um `FILE *` para a funcionalidade 16.

### Total faturado entre duas datas (funcionalidade 13)
- Pede a data inicial e a data final (as duas **incluídas**; Enter = hoje). Se a final for anterior à inicial, volta a pedir a final.
- Decisão: um aluguer conta para a faturação na data da **devolução**, porque é quando o cliente paga. Um aluguer levantado num dia e devolvido no seguinte conta no dia seguinte.
- Só contam os alugueres **terminados**: os em curso ainda não foram pagos e os cancelados não pagam.
- A soma é feita num `double`, para não acumular erros de arredondamento com muitos valores.
- Mostra também quantos alugueres foram somados. Fica em `estatisticas.c`, onde vão ficar também as funcionalidades 14 e 15.

### Tipo mais alugado (funcionalidade 14)
- Pede um intervalo de datas (as duas incluídas), como na funcionalidade 13.
- Decisão: conta os alugueres cujo **levantamento** foi no intervalo, terminados ou em curso (a bicicleta foi alugada nos dois casos). Os cancelados não contam.
- Mostra quantos alugueres teve cada tipo e o total, e depois o tipo mais alugado. Se houver **empate**, mostra todos os tipos empatados ("Tipos mais alugados (empate): ESTRADA, ELETRICA (2 aluguer(es) cada)"). Escolher só um deles seria arbitrário. Sem alugueres no intervalo, diz que não há tipo mais alugado.

### Duração média (funcionalidade 15)
- Só contam os alugueres **terminados** (o enunciado diz "já terminados"): os em curso ainda não têm duração final e os cancelados não aconteceram.
- A duração é o tempo **real** entre o levantamento e a devolução, em minutos, e não as horas faturadas (essas são arredondadas por excesso).
- Mostra, por tipo, quantos alugueres terminados há e a média com uma casa decimal, e uma linha "Geral" com todos. A média geral é a soma de todas as durações a dividir pelo número de alugueres, e não a média das médias dos tipos (que daria um resultado errado quando os tipos têm números diferentes de alugueres). Um tipo sem alugueres terminados mostra "-" (não se divide por zero).

### Gravar listagens em ficheiros de texto (funcionalidade 16)
- Depois de **cada** listagem ou resultado (funcionalidades 10 a 15), o programa pergunta "Gravar esta listagem num ficheiro de texto? (s/n)".
- Cada listagem tem uma função `escrever...(FILE *f, ...)` que escreve o conteúdo. É chamada uma vez com `stdout` (ecrã) e, se o utilizador quiser gravar, outra vez com o ficheiro. Assim o ficheiro tem exatamente o que apareceu no ecrã, e o código não se repete.
- Na funcionalidade 10 o ficheiro tem a lista **completa** das 70 bicicletas, sem paginação (a paginação só faz sentido no ecrã).
- O ficheiro começa com a linha "BikeRent - listagem gravada em dd/mm/aaaa hh:mm".
- Nome do ficheiro (`lerNomeFicheiro`):
  - tiram-se os espaços do início e do fim; não pode ficar vazio;
  - não pode ter `/ \ : * ? " < > |`. Assim o ficheiro fica sempre na pasta do programa e o nome é válido em Windows e em Mac;
  - se não acabar em `.txt` (maiúsculas ou minúsculas), o `.txt` é acrescentado. Assim nunca se escreve por cima de um ficheiro do programa (código-fonte, `.bin`);
  - no máximo 59 caracteres mais o `.txt`.
- Se o ficheiro já existir, pergunta se o quer substituir; se não, pede outro nome.
- Erros de escrita são detetados (`ferror` e o resultado do `fclose`) e o utilizador é avisado. Se o ficheiro não puder ser criado (por exemplo, o nome é de uma pasta), também.

### Leitura de datas
- `criarInstante` valida e converte dia, mês, ano, hora e minuto (comparando com o resultado do `mktime`). É usada por `lerDataHora` (levantamento e devolução) e por `lerDia` (funcionalidades 11 e 13), para não repetir código.

### Gravar os dados (funcionalidade 17)
- `gravarDados` grava os três binários (frota, tarifário, alugueres). Tenta gravar os três mesmo que um falhe, para perder o mínimo possível. O tarifário não muda durante a utilização, mas é gravado na mesma, para o caso de o ficheiro ter sido apagado ou estragado.
- **Quando pedido:** opção 12 do menu, "Gravar os dados agora". Mostra "Dados gravados." ou o erro.
- **Obrigatoriamente ao sair:** ao escolher 0, grava sempre. Se falhar (ex.: disco cheio, ficheiro bloqueado), avisa e pergunta "Tentar gravar outra vez? (s/n)", para os dados não se perderem sem o utilizador saber.
- Também é usada na instalação, logo a seguir a ler os .txt.
- Testado: um aluguer gravado com a opção 12 sobrevive ao programa ser morto à força (sem passar pelo "Sair"); sem a opção 12, perde-se; com o `alugueres.bin` impossível de criar (é uma pasta), a opção 12 avisa e a saída pergunta se tenta outra vez.

### Revisão final (depois da funcionalidade 17)
- **Arredondamento ao cêntimo:** com o desconto, alguns valores tinham mais de duas casas (ESTRADA 5 h: 7,50 × 0,95 = 7,125 €). O `printf("%.2f")` mostrava 7,12 (arredonda metades para o par) e o valor guardado ficava 7,125. Agora `calcularValor` faz as contas em `double` e arredonda ao cêntimo (meio cêntimo para cima): 7,13 €. Tabela verificada para os 4 tipos com 1, 2, 3, 4, 5, 6, 24, 25, 48 e 49 horas.
- **`lerInteiro` com `strtol`:** o `sscanf("%d")` com um número enorme (ex.: 99999999999) tem comportamento indefinido no C. O `strtol` deteta o excesso (`errno = ERANGE`).
- **Linhas mal formadas nos .txt:** antes eram ignoradas sem aviso (ex.: um preço "1,00" com vírgula fazia o tipo ficar sem preço sem se perceber porquê). Agora só as linhas em branco são ignoradas sem aviso; as outras dão "linha N mal formada". Também é recusada uma linha com texto a mais depois dos 3 campos (ex.: estado "DX").
- **Linhas compridas nos .txt:** uma linha com mais de 99 caracteres era partida pelo `fgets` e o resto era lido como outra linha. Agora o resto é descartado e a linha é dada como mal formada.
- **Constantes:** `INICIO_CABECALHO`, `CAMPOS_BICICLETA`, `CAMPOS_TARIFA`, `BASE_DECIMAL`, `FALHA_MEMORIA`, `CENTIMOS_POR_EURO`.
- **Código morto:** a função `mostrarTarifario` (e o `tarifario.c`) já não era usada e foi retirada. O tarifário aparece na escolha do tipo, no levantamento.
- **`calloc`** para a frota: a memória fica a zeros, incluindo os bytes de alinhamento da `struct` que também vão para o binário.
- Validação de parâmetros que faltava (`tipoParaIndice`, `formatarData`, `formatarDia`, `lerInteiro`). Aviso se o relógio do computador tiver andado para trás (intervalo de datas impossível).
- Verificado em todo o código: nenhuma variável global; todas as variáveis inicializadas na declaração; todos os `fopen`/`malloc`/`calloc`/`realloc` verificados; comentário antes de todos os `if`/`for`/`while`/`do`/`switch`; nenhum número mágico; todos os `.h` compilam sozinhos.

### Testes automáticos (funcionalidades 1 a 17)
- Funcionalidade 17 e revisão final: 16 testes (gravação quando pedido, programa morto à força, falha de gravação e nova tentativa, arredondamento 7,13, números enormes/negativos/lixo no menu, tarifário com vírgula, tipo repetido, texto a mais, campo a mais, bicicleta com estado "DX", linha comprida, dados originais sem avisos).
- **Total: 120 testes + 7 casos de preço, todos a passar com gcc e clang, e com o AddressSanitizer (sem erros de memória nem fugas).**
- Funcionalidades 14 a 16: 34 testes com 8 alugueres de durações conhecidas em 3 dias. Verificam o tipo mais alugado em 5 intervalos (incluindo um empate e um intervalo vazio), as médias de cada tipo e a geral (180,0 / 52,5 / 20,0 / - / 84,2), e a gravação: o ficheiro tem o mesmo conteúdo do ecrã, as 6 listagens são gravadas, nome vazio, com barras, comprido, com espaços, ficheiro já existente (não substituir / substituir), erro ao criar, e fim da entrada a meio.
- Funcionalidades 11 a 13: 18 testes com alugueres de datas conhecidas em 3 dias seguidos (um aluguer que atravessa a meia-noite, um em curso, um cancelado). Verificam quem aparece em cada dia e os totais de cada intervalo (3,80 / 2,00 / 8,80 / 0,00), dias inválidos, data final anterior à inicial e fim da entrada.
- Funcionalidades 1 a 10: 45 testes de uso com entradas preparadas (tudo o que está nestas notas, incluindo fim da entrada a meio de cada submenu), mais os 7 casos de preço com levantamento e devolução com data. Todos passam com gcc e com clang, sem avisos (`-Wall -Wextra -pedantic -std=c99`), e com o AddressSanitizer (sem acessos fora da memória nem fugas).

### Memória dinâmica
- A frota é um vetor criado com `malloc(CAPACIDADE_MAX * sizeof(Bicicleta))` e é libertado com `free` no fim.
- Os alugueres estão num vetor que cresce com `realloc` em blocos de `BLOCO_ALUGUERES` (10). Usa-se um ponteiro auxiliar para não perder o vetor antigo se o `realloc` falhar.

## 3. Problemas encontrados durante o trabalho

- O `Bicicletas_instalacao.txt` foi inicialmente copiado do PDF do Moodle e trazia lixo: URLs, datas e linhas cortadas. Separava os campos com espaços em vez de TAB. Foi corrigido à mão.
- O `Tarifario_instalacao.txt` não foi fornecido como ficheiro. Foi escrito à mão com os dados do enunciado.
- O número mecanográfico do Salvador estava errado no README, e isso dava um NN errado (94). Foi corrigido para 35080 (NN = 84).
- A leitura aceita TAB ou espaços e finais de linha Windows (CRLF), porque usa `sscanf`.

## 4. Estruturas de dados

```c
typedef struct {
    int id;         /* numero da bicicleta (> 0, unico) */
    int tipo;       /* 0 a 3 (TIPO_BTT ... TIPO_INFANTIL) */
    char estado;    /* 'D', 'A' ou 'M' */
    char motivo;    /* em manutencao: 'a', 'r' ou 'o'; nos outros estados '-' */
    time_t desde;   /* instante em que ficou no estado atual (0 = desde sempre) */
} Bicicleta;

typedef struct {
    float precoHora;
    float precoDia;
} Tarifa;   /* vetor Tarifa[NUM_TIPOS], posição = tipo */

typedef struct {
    int numero;       /* sequencial, começa em 1 */
    int idBicicleta;
    int tipo;         /* 0 a 3 */
    time_t inicio;
    time_t fim;       /* 0 enquanto em curso */
    float valor;      /* 0 enquanto em curso */
    char estado;      /* 'C' em curso, 'T' terminado, 'X' cancelado */
} Aluguer;

typedef struct {
    Aluguer *v;       /* vetor dinâmico */
    int num;          /* alugueres guardados */
    int capacidade;   /* posições reservadas */
} ListaAlugueres;
```

Os campos `motivo` e `desde` foram acrescentados nas funcionalidades 8–10. Os `.bin` gravados antes disso deixam de ser compatíveis: o programa deteta-os como corrompidos e reinstala a partir dos .txt.

## 5. Estado das funcionalidades

| # | Funcionalidade | Estado |
|---|---|---|
| 1 | Ler frota do .txt, validar CAPACIDADE_MAX | Feito e testado (70 carregadas, 30 ignoradas: 36 D / 22 A / 12 M) |
| 2 | Ler tarifário do .txt | Feito e testado |
| 3 | Carregar binários da sessão anterior | Feito e testado (frota + tarifário; alugueres quando existir a funcionalidade 5) |
| 4 | Contagens no menu principal | Feito: menu em ciclo, contagens D/A/M mostradas sempre que o menu aparece |
| 5 | Levantamento | Feito e testado: escolha do tipo (mostra preços e disponíveis), data/hora (Enter = agora; nunca no futuro), atribui a 1.ª bicicleta livre nesse instante, talão |
| 6 | Devolução + cálculo do valor | Feito e testado: os 7 casos da tabela abaixo dão os valores esperados; erros testados (bicicleta inexistente, não alugada, data inválida, anterior ao início ou no futuro) |
| 7 | Consultar aluguer | Feito e testado: mostra qualquer aluguer pelo número (em curso: duração até agora e valor se devolvesse agora; terminado: fim, duração e valor pago; cancelado: valor 0) |
| 8 | Cancelar aluguer | Feito e testado: só alugueres em curso, com confirmação s/n; o aluguer fica `X` e a bicicleta volta a `D` |
| 9 | Manutenção (a/r/o) e reverter | Feito e testado: submenu marcar (só bicicletas disponíveis, motivo a/r/o) e reverter (mostra as que estão em manutenção) |
| 10 | Listar bicicletas com paginação | Feito e testado: 10 por página (7 páginas), s/a/v para navegar, motivo nas que estão em manutenção |
| 11 | Alugueres de um dia | Feito e testado: alugueres com levantamento nesse dia (Enter = hoje), terminados e em curso; cancelados não contam |
| 12 | Alugueres em curso | Feito e testado: bicicletas por devolver, com a duração até agora |
| 13 | Total faturado entre datas | Feito e testado: soma dos alugueres terminados com devolução entre as duas datas (incluídas) |
| 14 | Tipo mais alugado num intervalo | Feito e testado: contagem por tipo dos alugueres levantados no intervalo; empates mostram todos os tipos |
| 15 | Duração média (geral e por tipo) | Feito e testado: média em minutos dos alugueres terminados, por tipo e geral |
| 16 | Gravar listagem em .txt | Feito e testado: depois de cada listagem/resultado (funcionalidades 10 a 15) pergunta se quer gravar; nome escolhido pelo utilizador |
| 17 | Gravar binários quando pedido e ao sair | Feito e testado: opção 12 "Gravar os dados agora"; ao sair grava sempre e, se falhar, pergunta se quer tentar outra vez |

## 6. Casos de teste para a regra de preços (todos confirmados no programa)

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

Windows (gcc do MSYS2):
```
gcc -Wall src/*.c -o bikerent.exe
.\bikerent.exe
```

Mac (clang, que responde pelo nome `gcc`):
```
gcc -Wall src/*.c -o bikerent
./bikerent
```

Para voltar a fazer a instalação a partir dos .txt, apagar `dados/*.bin`.

O programa tem de ser executado a partir da pasta GR84, porque os caminhos `dados/...` são relativos.

## 8. Checklist da entrega (GR84.zip)

- [x] `GR84_identificacao.txt` (elementos, NN e os 3 parâmetros), na raiz do projeto
- [x] Relatório: `docs/Relatorio_GR84.docx` (exportar para PDF no Word antes de entregar; 9 páginas da Introdução à Conclusão)
- [ ] Vídeo (máx. 3 min)
- [ ] Código-fonte
- [ ] Listagens .txt geradas
- [ ] Ficheiros binários de utilização
