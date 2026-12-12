# BikeRent - Gestão de Aluguer de Bicicletas

## Identificação do projeto

- Instituição: ESTGV - Instituto Politécnico de Viseu
- Curso: Engenharia Informática
- Unidade Curricular: Algoritmos e Programação
- Ano letivo: 2026/2027
- Linguagem de programação: C

## Descrição

Este projeto consiste no desenvolvimento de uma aplicação 
para gerir uma loja de aluguer de bicicletas.

A aplicação permite gerir bicicletas, registar alugueres e 
devoluções, calcular valores a pagar, gerir manutenções e 
consultar informações sobre os alugueres realizados.

## Elementos do grupo

### Elemento 1
- Nome: Salvador Silva Lopes
- Número mecanográfico: 35080
- Gmail: salvador2008lopes@gmail.com

### Elemento 2
- Nome: Alexandre José Leandro Santos
- Número mecanográfico: 35078
- Gmail: alexxjls17@gmail.com

### Elemento 3
- Nome: Nicolas Lima Inácio
- Número mecanográfico: 28495
- Gmail: Nicolaslimainacio@hotmail.com

## Parâmetros do grupo

- NN: 84
- CAPACIDADE_MAX: 70
- LIMIAR_DIARIO: 6 horas
- DESCONTO_LONGA_DURACAO: 5%

## Tecnologias utilizadas

- Linguagem C
- Ficheiros de texto
- Ficheiros binários
- Memória dinâmica


## Como compilar e executar

Na pasta do projeto (os ficheiros de dados são procurados em `dados/`):

```
gcc -Wall src/*.c -o bikerent
./bikerent              (Windows: .\bikerent.exe)
```

Para voltar a fazer a instalação a partir dos ficheiros `.txt`, apagar `dados/*.bin`.

## Estrutura do projeto

| Pasta / ficheiro | Conteúdo |
|---|---|
| `src/`, `include/` | código-fonte (`.c`) e cabeçalhos (`.h`) |
| `dados/` | ficheiros de instalação (`.txt`) e, depois da 1.ª execução, os binários (`.bin`) |
| `GR84_identificacao.txt` | identificação do grupo, NN e parâmetros |
| `docs/Relatorio_GR84.docx` | relatório (exportar para PDF no Word antes de entregar) |
| `docs/Video_GR84_BikeRent.mp4` | vídeo demonstrativo (2 min 47 s) |
| `docs/notas_relatorio.md` | decisões, testes e estado das 17 funcionalidades |
| `docs/guia_defesa.md`, `docs/Guia_Defesa_BikeRent_GR84.pdf` | guia de estudo para a defesa |
