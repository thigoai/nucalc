#include "../include/model.hpp"
#include <algorithm>
#include <cmath>

/**
 * @brief Resolve um sistema linear triangular superior por retrosubstituição.
 *
 * @param A Matriz triangular superior n x n.
 * @param b Vetor de termos independentes de tamanho n.
 * 
 * @return Vetor solução de dimensão n.
 */
Vetor retrosubstituicao(const Matriz &A, const Vetor &b) {
  size_t n = b.size();
  Vetor x(n);

  x[n - 1] = b[n - 1] / A[n - 1][n - 1];

  for (size_t i = n - 1; i-- > 0;) {
    double somatorio = 0.0;

    for (size_t j = i + 1; j < n; j++) {
      somatorio += A[i][j] * x[j];
    }

    x[i] = (b[i] - somatorio) / A[i][i];
  }

  return x;
}

/**
 * @brief Resolve um sistema linear triangular inferior por substituição progressiva
 *
 * @param L Matriz triangular inferior n x n.
 * @param b Vetor de termos independentes de tamanho n.
 * @return Vetor solução de dimensão n.
 */
Vetor prosubstituicao(const Matriz &L, const Vetor &b) {
  size_t n = b.size();
  Vetor y(n);

  for (size_t i = 0; i < n; i++) {
    double soma = 0.0;

    for (size_t j = 0; j < i; j++) {
      soma += L[i][j] * y[j];
    }

    y[i] = (b[i] - soma) / L[i][i];
  }

  return y;
}

/**
 * @brief Calcula maior valor absoluto de um vetor.
 *
 * @param v Vetor de entrada de dimensão n.
 * 
 * @return Valor escalar ||v||_inf, propaga NaN caso exista algum elemento inválido.
 */
double norma_infinito(const Vetor &v) {
  double maior = 0.0;

  for (double valor : v) {
    const double absoluto = std::fabs(valor);
    if (!(absoluto <= maior)) { // NaN se propaga
      maior = absoluto;
    }
  }

  return maior;
}

/**
 * @brief Calcula o vetor resíduo r = b - A x 
 *
 * @param A Matriz original dos coeficientes.
 * @param b Vetor original de termos independentes
 * @param x Vetor solução obtido pelo método 
 * 
 * @return Vetor resíduo r de dimensão n.
 */
Vetor calcular_residuo(const Matriz &A, const Vetor &b, const Vetor &x) {
  size_t n = b.size();
  Vetor residuo(n);

  for (size_t i = 0; i < n; i++) {
    double soma = 0.0;

    for (size_t j = 0; j < n; j++) {
      soma += A[i][j] * x[j];
    }

    residuo[i] = b[i] - soma;
  }

  return residuo;
}

/**
 * @brief Avalia o critério de parada dos métodos iterativos usando distância absoluta e relativa.
 *
 * Verifica se há valores não finitos e testa simultaneamente
 * ||x^(k) - x^(k-1)||_inf < TOLERANCIA e ||x^(k) - x^(k-1)||_inf / max(||x^(k)||_inf, ||x^(k-1)||_inf) < TOLERANCIA.
 *
 * @param anterior Vetor solução da iteração anterior x^(k-1).
 * @param x Vetor solução da iteração atual x^(k).
 * 
 * @return Status::Divergiu, Status::Convergiu ou Status::Continuar.
 */
Status criterio_parada(const Vetor &anterior, const Vetor &x) {
  double delta = 0.0;
  double norma_anterior = 0.0;
  double norma_x = 0.0;

  for (size_t i = 0; i < x.size(); i++) {
    if (!std::isfinite(x[i])) {
      return Status::Divergiu;
    }

    delta = std::max(delta, std::fabs(x[i] - anterior[i]));
    norma_anterior = std::max(norma_anterior, std::fabs(anterior[i]));
    norma_x = std::max(norma_x, std::fabs(x[i]));
  }

  const double escala = std::max(norma_anterior, norma_x);
  const bool absoluta = delta < TOLERANCIA;
  const bool relativa = escala > 0.0 && delta / escala < TOLERANCIA;

  return (absoluta && relativa) ? Status::Convergiu : Status::Continuar;
}
