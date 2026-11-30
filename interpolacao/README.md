# nucalc — Interpolação Polinomial

Implementação em C dos métodos de interpolação polinomial via **Sistema Linear (Vandermonde)**, **Lagrange** e **Diferenças Divididas de Newton**, aplicados às questões 2.2, 2.3 e 2.4 da Unidade 2.

## Pré-requisitos

- Compilador C (`gcc`) com suporte à biblioteca matemática (`-lm`)

## Compilar

```sh
gcc -O3 src/questao2,2.c -lm -o questao2_2
gcc -O3 src/questao2,3.c -lm -o questao2_3
gcc -O3 src/questao2,4.c -lm -o questao2_4
```

## Executar

- **Questão 2.2** ($f(x) = e^{x}$ em $[1, 3]$, graus $3, 4, 5$ e $10$):
  ```sh
  ./questao2_2 [metodo] [resolvedor]
  ```
  - `metodo`: `0` (todos), `1` (Sistema Linear), `2` (Lagrange), `3` (Diferenças Divididas)
  - `resolvedor` (usado no Sistema Linear): `0` (todos), `1` (Gauss), `2` (LU), `3` (Gauss-Jacobi), `4` (Gauss-Seidel)

- **Questão 2.3** ($f(x) = \frac{1}{1 + 25x^{2}}$ em $[0, 4]$, graus $4, 10$ e $15$):
  ```sh
  ./questao2_3 [resolvedor]
  ```

- **Questão 2.4** (concentração atmosférica de $\text{CO}_{2}$ — itens a, b e c):
  ```sh
  ./questao2_4
  ```

## Estrutura

```text
algoritmos-de-interpolacao/
├── linear-system.c   sistema de Vandermonde + Gauss, LU, Gauss-Jacobi e Gauss-Seidel
├── lagrange.c        polinômios de base L_i(x) em long double e acúmulo de P(x)
└── newton.c          tabela de diferenças divididas e conversão para forma monomial
include/              headers e assinaturas das interfaces
src/
├── funcoes.c         definições de f1(x) = e^x e f2(x) = 1 / (1 + 25x^2)
├── interpolacao.c    geração de nós igualmente espaçados e avaliação por Horner
├── metrica.c         medição de tempo, erro máximo nos nós e exibição de tabelas
├── questao2,2.c      experimento da questão 2.2
├── questao2,3.c      experimento da questão 2.3
└── questao2,4.c      experimento da questão 2.4 (CO2)
resultados_*.txt      saídas registradas das execuções
analise/              ambiente Python para gráficos e notebooks de análise
```

## 2.0 Ambiente computacional

- **Processador:** Intel Core i3-1005G1 @ 1.20 GHz (2 núcleos / 4 threads)
- **Memória:** 7,5 GiB RAM
- **Sistema Operacional:** Linux Mint 22.3
- **Compiladores:** `gcc` 13.3.0 / `g++` 13.3.0 (`Ubuntu 13.3.0-6ubuntu2~24.04.1`)

## 2.1 Métodos implementados

Todos os métodos retornam os coeficientes de $P(x)$ na forma monomial, avaliados via algoritmo de Horner (`avaliar_polinomio`), e validam o erro máximo nos pontos tabelados com tolerância $10^{-8}$:

- **Sistema Linear:** monta a matriz de Vandermonde e resolve com Gauss (pivoteamento parcial), LU (pivoteamento parcial), Gauss-Jacobi ou Gauss-Seidel.
- **Lagrange:** constrói e expande cada base $L_i(x)$ em precisão estendida (`long double`) para mitigar cancelamento numérico em graus elevados.
- **Diferenças Divididas (Newton):** monta a tabela de diferenças divididas e converte a forma de Newton para a forma monomial.

Os fluxogramas dos três métodos constam no relatório da Unidade 2.

## Resumo dos experimentos

- **2.2 ($f(x) = e^{x}$, $[1, 3]$):** Gauss, LU, Lagrange e Diferenças Divididas passaram em todos os graus ($n = 3, 4, 5, 10$), com erro nos nós abaixo de $10^{-8}$ (resultados em `resultados_2_2.txt`). Gauss-Jacobi não convergiu em nenhum grau e Gauss-Seidel falhou em $n = 10$ devido ao mal condicionamento da matriz de Vandermonde.
- **2.3 ($f(x) = \frac{1}{1 + 25x^{2}}$, $[0, 4]$):** Gauss e LU passaram na interpolação dos nós para $n = 4, 10, 15$ (`resultados_2_3_gauss.txt` e `resultados_2_3_resumo.txt`), evidenciando o crescimento do erro de condicionamento e oscilações fora dos nós com o aumento do grau.
- **2.4 ($\text{CO}_{2}$ — NOAA):**
  - **(a) 2005 (grau 3):** pontos `1990, 2000, 2010, 2020` (4 nós mais próximos cercando 2005) $\rightarrow$ `379,7500 ppm`.
  - **(b) 2008 vs. observado (`381 ppm`):** grau 2 (`2000, 2010, 2020`) $\rightarrow$ `384,0000 ppm` (erro relativo `0,7874%`); grau 3 (`1990, 2000, 2010, 2020`) $\rightarrow$ `384,7040 ppm` (erro relativo `0,9722%`).
  - **(c) Ano em que atingiu `350 ppm` (grau 2):** alcançado em **1995** (entre 1994 e 1995), com `354,6250 ppm` usando os nós `1990, 2000, 2010` (`resultados_2_4.txt`).

## Análise dos resultados

```sh
cd analise
uv sync
uv run jupyter notebook
```