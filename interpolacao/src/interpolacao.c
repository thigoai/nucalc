#include "../include/interpolacao.h"
#include "../include/lagrange.h"
#include "../include/linear_system.h"
#include "../include/newton.h"
#include <math.h>

/**
 * @brief Gera grau + 1 pontos igualmente espaçados no intervalo [a, b] avaliados em f(x).
 *
 * @param a Limite inferior do intervalo.
 * @param b Limite superior do intervalo.
 * @param grau Grau do polinômio (define a quantidade de pontos como grau + 1).
 * @param f Ponteiro para a função real f(x) a ser interpolada.
 * @param pontos Vetor de saída preenchido com os pares (x_i, f(x_i)).
 */
void gerar_pontos(double a, double b, int grau, function f, Ponto pontos[]) {
  int quantidade_pontos = grau + 1;
  double passo = (b - a) / grau;

  for (int i = 0; i < quantidade_pontos; i++) {
    pontos[i].x = a + (i * passo);
    pontos[i].y = f(pontos[i].x);
  }
}

/**
 * @brief Avalia o polinômio P(x) em um ponto x usando o método de Horner.
 *
 * @param coeficientes Vetor com os grau + 1 coeficientes monomiais (de a_0 até a_grau).
 * @param grau Grau do polinômio.
 * @param x Ponto onde o polinômio será avaliado.
 * 
 * @return Valor calculado de P(x).
 */
double avaliar_polinomio(const double coeficientes[], int grau, double x) {
  double resultado = coeficientes[grau];

  for (int k = grau - 1; k >= 0; k--) {
    resultado = resultado * x + coeficientes[k];
  }

  return resultado;
}

// Os diferentes métodos implementados 
MetodoInterpolacao metodos_interpolacao[] = {
    interpolacao_sistema_linear,
    interpolacao_lagrange,
    interpolacao_diferencas_divididas,
};

const char *nomes_metodos_interpolacao[] = {
    "Sistema Linear",
    "Lagrange",
    "Diferencas divididas",
};

const int num_metodos_interpolacao =
    sizeof(metodos_interpolacao) / sizeof(metodos_interpolacao[0]);
