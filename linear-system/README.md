# nucalc — Sistemas Lineares

Implementação em C++ de métodos diretos e iterativos para resolução de sistemas lineares $Ax = b$, utilizando matrizes reais e simétricas do repositório MatrixMarket.

## Pré-requisitos

- Compilador C++ com suporte a C++20 (`g++`)
- Matrizes `.mtx` em `data/matrizes/` (ver `data/matrizes/README.md`)

## Compilar

```sh
g++ -std=c++20 -O3 src/main.cpp -o linear-system
g++ -std=c++20 -O3 src/gerar_b.cpp -o gerar-b
```

## Gerar o vetor $b$

```sh
./gerar-b data/matrizes/bcsstk22.mtx data/b/bcsstk22.b
```

Gera o arquivo texto com valores uniformes em $[-50, 50]$ (semente fixa `42`).

## Resolver

```sh
./linear-system data/matrizes/bcsstk22.mtx data/b/bcsstk22.b <metodo>
```

Métodos aceitos: `gauss_elim`, `lu_factor`, `gauss_jacobi` e `gauss_seidel`.

O programa exibe tempo, iterações, norma do resíduo, convergência, status e vetor solução, e acrescenta uma linha em `metricas.csv`. Para rodar todas as combinações matriz $\times$ método e reconstruir o `metricas.csv`:

```sh
./rodar_metricas.sh
```

## Estrutura

```text
include/model.hpp     tipos, tolerâncias, Status e Resultado
include/io.hpp        struct Metricas e declarações de I/O
src/main.cpp          CLI, cálculo do resíduo final e gravação das métricas
src/io.cpp            leitura de matrizes .mtx, leitura/escrita de b e exportação CSV
src/mecanismos.cpp    substituições, norma infinito, resíduo e critério de parada
src/metodos.cpp       Eliminação de Gauss, Fatoração LU, Gauss-Jacobi e Gauss-Seidel
src/gerar_b.cpp       gerador do vetor b
rodar_metricas.sh     execução em lote e reconstrução do metricas.csv
data/                 matrizes .mtx e vetores b
analise/              ambiente Python para análise e gráficos do metricas.csv
```

## 1.0 Ambiente computacional

- **Processador:** AMD Ryzen 7 5700G (8 cores / 16 threads)
- **Memória:** 16 GB DDR4
- **Sistema Operacional:** Fedora 45

## 1.1 Métodos implementados

Implementados em `src/metodos.cpp` e documentados no formato Doxygen (`@brief`, `@param`, `@return`):

- **Eliminação de Gauss** com pivoteamento parcial (`gauss_elim`)
- **Fatoração LU** com pivoteamento parcial (`lu_factor`)
- **Gauss-Jacobi** (`gauss_jacobi`)
- **Gauss-Seidel** (`gauss_seidel`)

Nos métodos iterativos, o critério de parada (`criterio_parada` em `src/mecanismos.cpp`) exige simultaneamente distância absoluta $\|x^{(k)} - x^{(k-1)}\|_\infty < 10^{-6}$ e distância relativa $\frac{\|x^{(k)} - x^{(k-1)}\|_\infty}{\max(\|x^{(k)}\|_\infty, \|x^{(k-1)}\|_\infty)} < 10^{-6}$, com limite `MAX_ITERACOES` $= 10^{4}$ e detecção de valores não finitos (`divergiu`).

O vetor resíduo $r = b - Ax$ é calculado ao final de cada execução por `calcular_residuo` e resumido pela norma $\|r\|_\infty$.

### Colunas do `metricas.csv`

- `n`: dimensão do sistema;
- `tempo_ms`: tempo de execução em milissegundos;
- `iteracoes`: varreduras (iterativos) ou etapas de eliminação $n - 1$ (diretos);
- `residuo`: $\|b - Ax\|_\infty$;
- `convergiu`: `1` quando o critério de parada foi atingido;
- `status`: `convergiu`, `max_iteracoes` ou `divergiu`.

## 1.2 Pseudocódigo

Os pseudocódigos completos dos quatro algoritmos (dimensão $n \times n$) constam no relatório da Unidade 2.

## 1.3 – 1.5 Matrizes, leitura de dados e vetor $b$

- **Matrizes:** `bcsstk22` ($n = 138$), `bcsstk23` ($n = 3134$) e `bcsstk24` ($n = 3562$) do MatrixMarket, descritas em `data/matrizes/README.md`.
- **Leitura:** `ler_matrix` em `src/io.cpp` carrega o formato coordenado simétrico (`.mtx`) em memória densa.
- **Vetor $b$:** gerado por `src/gerar_b.cpp` em $[-50, 50]$ e salvo em arquivo texto em `data/b/`.

## 1.7 Resultados obtidos

| matriz | $n$ | método | tempo (ms) | iterações | resíduo | status |
| :--- | ---: | :--- | ---: | ---: | ---: | :--- |
| bcsstk22 | 138 | gauss_elim | 0.38 | 137 | $1.09 \times 10^{-12}$ | convergiu |
| bcsstk22 | 138 | lu_factor | 0.44 | 137 | $1.66 \times 10^{-12}$ | convergiu |
| bcsstk22 | 138 | gauss_jacobi | 21.27 | 1763 | `nan` | divergiu |
| bcsstk22 | 138 | gauss_seidel | 54.71 | 4838 | $8.57 \times 10^{-3}$ | convergiu |
| bcsstk23 | 3134 | gauss_elim | 10845.88 | 3133 | $1.34 \times 10^{-5}$ | convergiu |
| bcsstk23 | 3134 | lu_factor | 10808.11 | 3133 | $1.16 \times 10^{-5}$ | convergiu |
| bcsstk23 | 3134 | gauss_jacobi | 3659.28 | 518 | `nan` | divergiu |
| bcsstk23 | 3134 | gauss_seidel | 7737.52 | 1067 | $9.03 \times 10^{3}$ | convergiu |
| bcsstk24 | 3562 | gauss_elim | 17284.27 | 3561 | $2.51 \times 10^{-7}$ | convergiu |
| bcsstk24 | 3562 | lu_factor | 16230.35 | 3561 | $4.14 \times 10^{-7}$ | convergiu |
| bcsstk24 | 3562 | gauss_jacobi | 3593.93 | 390 | `nan` | divergiu |
| bcsstk24 | 3562 | gauss_seidel | 93213.98 | 10000 | $1.17 \times 10^{4}$ | max_iteracoes |

Os métodos diretos convergiram nas três matrizes com resíduos baixos. Gauss-Jacobi divergiu nas três, e Gauss-Seidel convergiu apenas em `bcsstk22` e `bcsstk23` (atingindo o limite de $10^{4}$ iterações em `bcsstk24`).

## Análise dos resultados

```sh
cd analise
uv sync
uv run jupyter notebook
```