#include "./mecanismos.cpp"
#include <cstddef>
#include <stdexcept>
#include <vector>

/**
 * @brief Aplica uma operação elementar de eliminação em uma célula da matriz ou vetor.
 *
 * @param to Valor atual do elemento a ser atualizado.
 * @param from Valor correspondente na linha pivô.
 * @param multiplicador Fator de eliminação (m = A[j][i] / A[i][i]).
 * 
 * @return Novo valor calculado
 */
double atualiza_celula(double to, double from, double multiplicador) {
  return to - from * multiplicador;
}

namespace eliminacao_gauss {

/**
 * @brief Realiza pivoteamento parcial na coluna i, movendo o maior elemento em módulo para a diagonal.
 *
 * @param A Matriz dos coeficientes
 * @param b Vetor de termos independentes, permutado junto com A.
 * @param i Índice da coluna atual.
 * 
 * @throws std::runtime_error Se o pivô escolhido for nulo (matriz singular).
 */
void pivoteamento(Matriz &A, Vetor &b, size_t i) {
  size_t n = b.size();
  size_t p = i;

  for (size_t k = i + 1; k < n; k++) {
    if (std::fabs(A[k][i]) > std::fabs(A[p][i])) {
      p = k;
    }
  }

  if (p != i) {
    std::swap(A[i], A[p]);
    std::swap(b[i], b[p]);
  }

  if (A[i][i] == 0.0) {
    throw std::runtime_error("Impossível de continuar, diagonal zerada.");
  }
}


void atualiza_linha(Matriz &A, Vetor &b, size_t from, size_t to,
                    double multiplicador) {
  for (size_t i = 0; i < b.size(); i++) {
    A[to][i] = atualiza_celula(A[to][i], A[from][i], multiplicador);
  }

  b[to] = atualiza_celula(b[to], b[from], multiplicador);
}

/**
 * @brief Transforma a matriz A em triangular superior via eliminação progressiva com pivoteamento parcial.
 *
 * @param A Matriz dos coeficientes ara triangular superior.
 * @param b Vetor de termos independentes 
 */
void escalonamento(Matriz &A, Vetor &b) {
  size_t n = b.size();

  for (size_t i = 0; i < n - 1; i++) {
    pivoteamento(A, b, i);
    double pivo = A[i][i];

    for (size_t j = i + 1; j < n; j++) {
      double multiplicador = A[j][i] / pivo;
      atualiza_linha(A, b, i, j, multiplicador);
    }
  }
}

/**
 * @brief Resolve o sistema linear A x = b pelo método de Eliminação de Gauss com pivoteamento parcial.
 *
 * @param A Matriz dos coeficientes, modificada durante o escalonamento.
 * @param b Vetor de termos independentes, modificado durante o escalonamento.
 * 
 * @return Struct Resultado contendo o vetor solução x, n - 1 etapas e Status::Convergiu.
 */
Resultado metodo(Matriz &A, Vetor &b) {
  size_t n = b.size();

  escalonamento(A, b);

  return {retrosubstituicao(A, b), n - 1, Status::Convergiu};
}

} // namespace eliminacao_gauss

namespace fatoracao_lu {

/**
 * @brief Realiza pivoteamento parcial na fatoração LU, permutando U, as colunas já calculadas de L e b.
 *
 * @param U Matriz triangular superior em construção 
 * @param L Matriz triangular inferior em construção 
 * @param b Vetor de termos independentes (dimensão n), permutado in-place.
 * @param i Índice da coluna atual
 * 
 * @throws std::runtime_error Se o pivô escolhido for nulo.
 */
void pivoteamento(Matriz &U, Matriz &L, Vetor &b, size_t i) {
  size_t n = b.size();
  size_t p = i;

  for (size_t k = i + 1; k < n; k++) {
    if (std::fabs(U[k][i]) > std::fabs(U[p][i])) {
      p = k;
    }
  }

  if (p != i) {
    std::swap(U[i], U[p]);

    // Só alterna o que já foi calculado.
    for (size_t k = 0; k < i; k++) {
      std::swap(L[i][k], L[p][k]);
    }
    std::swap(b[i], b[p]);
  }

  if (U[i][i] == 0.0) {
    throw std::runtime_error("Impossível de continuar, diagonal zerada.");
  }
}

void atualiza_linha(Matriz &A, size_t from, size_t to, double multiplicador) {
  for (size_t i = 0; i < A.size(); i++) {
    A[to][i] = atualiza_celula(A[to][i], A[from][i], multiplicador);
  }
}

void fatoracao(Matriz &L, Matriz &U, Vetor &b) {
  size_t n = b.size();

  for (size_t i = 0; i < n - 1; i++) {
    pivoteamento(U, L, b, i);
    double pivo = U[i][i];

    for (size_t j = i + 1; j < n; j++) {
      double multiplicador = U[j][i] / pivo;
      L[j][i] = multiplicador;
      atualiza_linha(U, i, j, multiplicador);
    }
  }
}

/**
 * @brief Inicializa a diagonal principal da matriz L com 1.0.
 *
 * @param L Matriz quadrada (n x n) modificada
 */
void inicializar_diagonal_de_l(Matriz &L) {
  for (size_t i = 0; i < L.size(); i++) {
    L[i][i] = 1.0;
  }
}

/**
 * @brief Resolve o sistema linear A x = b por Fatoração LU com pivoteamento parcial.
 *
 * Decompõe PA = LU e resolve sequencialmente L y = Pb e U x = y.
 *
 * @param U Matriz dos coeficientes A (n x n), modificada para armazenar U.
 * @param b Vetor de termos independentes (n), permutado in-place.
 * 
 * @return Struct Resultado contendo o vetor solução x, n - 1 etapas e Status::Convergiu.
 */
Resultado metodo(Matriz &U, Vetor &b) {
  size_t n = b.size();

  Matriz L(n, std::vector<double>(n, 0.0));
  inicializar_diagonal_de_l(L);

  fatoracao(L, U, b);
  Vetor y = prosubstituicao(L, b);

  return {retrosubstituicao(U, y), n - 1, Status::Convergiu};
}

} // namespace fatoracao_lu

namespace gauss_jacobi {

/**
 * @brief Resolve o sistema linear A x = b pelo método iterativo de Gauss-Jacobi.
 *
 * Parte de x^(0) = 0 e calcula cada novo iterado usando exclusivamente os valores da iteração anterior,
 * parando quando o critério de parada é satisfeito ou ao atingir MAX_ITERACOES.
 *
 * @param A Matriz dos coeficientes 
 * @param b Vetor de termos independentes 
 * 
 * @return Struct Resultado com a aproximação x, número de iterações e status final.
 */
Resultado metodo(const Matriz &A, const Vetor &b) {
  size_t n = b.size();

  Vetor x(n, 0.0);
  Vetor y(n, 0.0);

  for (size_t iteracao = 1; iteracao <= MAX_ITERACOES; iteracao++) {
    for (size_t i = 0; i < n; i++) {
      double soma = 0.0;

      for (size_t j = 0; j < n; j++) {
        if (i != j) {
          soma += A[i][j] * x[j];
        }
      }

      y[i] = (b[i] - soma) / A[i][i];
    }

    const Status status = criterio_parada(x, y);
    x = y;

    if (status != Status::Continuar) {
      return {x, iteracao, status};
    }
  }

  return {x, MAX_ITERACOES, Status::MaxIteracoes};
}

} // namespace gauss_jacobi

namespace gauss_seidel {

/**
 * @brief Resolve o sistema linear A x = b pelo método iterativo de Gauss-Seidel.
 *
 * Parte de x^(0) = 0 e atualiza os componentes de x in-place a cada varredura, utilizando
 * imediatamente os valores recém-calculados até atingir o critério de parada ou MAX_ITERACOES.
 *
 * @param A Matriz dos coeficientes 
 * @param b Vetor de termos independentes 
 * 
 * @return Struct Resultado com a aproximação x, número de iterações e status final.
 */
Resultado metodo(const Matriz &A, const Vetor &b) {
  size_t n = b.size();

  Vetor x(n, 0.0);

  for (size_t iteracao = 1; iteracao <= MAX_ITERACOES; iteracao++) {
    const Vetor anterior = x;

    for (size_t i = 0; i < n; i++) {
      double soma = 0.0;

      for (size_t j = 0; j < n; j++) {
        if (i != j) {
          soma += A[i][j] * x[j];
        }
      }

      x[i] = (b[i] - soma) / A[i][i];
    }

    const Status status = criterio_parada(anterior, x);

    if (status != Status::Continuar) {
      return {x, iteracao, status};
    }
  }

  return {x, MAX_ITERACOES, Status::MaxIteracoes};
}

} // namespace gauss_seidel
