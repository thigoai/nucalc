#include "../include/lagrange.h"
#include <math.h>

#define DENOMINADOR_MINIMO 1e-14L

// li(x) = {
//             1, x = xi
//             0, x = xj
//          }
//recebe o grau do polinomio e o ponto atual (xi),  e quarda no vetor base


/**
 * 
 * @brief Calcula os coeficientes monomiais do polinômio de base de Lagrange L_i(x).
 *
 * Constrói o polinômio L_i(x) = prod_{j != i} (x - x_j) / (x_i - x_j), que vale 1
 * em x = x_i e 0 nos demais pontos tabelados x_j, expandindo o numerador para a
 * forma monomial e dividindo cada coeficiente pelo denominador acumulado.
 *
 * @param grau Grau do polinômio interpolador (n >= 0).
 * @param i Índice do ponto de referência x_i (0 <= i <= grau).
 * @param pontos Vetor de entrada com grau + 1 pontos tabelados (x_k, y_k).
 * @param base Vetor de saída (tamanho grau + 1) que recebe os coeficientes
 * monomiais de L_i(x), do termo independente (base[0]) até x^grau.
 * 
 * @return true se o polinômio de base foi calculado com sucesso;
 *         false se o denominador for próximo de zero (pontos com x repetido).
*/
bool calcular_l_i(int grau, int i, const Ponto pontos[], long double base[]){

    int n  = grau + 1; // quant. de coeficientes do polinomio.
    for (int k = 0; k < n; k++){ base[k] = 0.0L;} // começa com vetor zerado
    base[0] = 1.0L; 

    long double denominador = 1.0L;
    long double xi = pontos[i].x;

    // pecorrer toda a tabela 
    for (int j = 0; j < n; j++){
        if (j == i){continue;} // ignora j = i no produtorio

        long double xj = pontos[j].x;
        denominador *= (xi - xj);

        // Multiplica base(x) por (x - x_j)
        for (int p = grau; p >= 1; p--) {
            base[p] = base[p - 1] - xj * base[p];
        }
        base[0] = -xj * base[0];
    }
    
    if(fabs(denominador) < DENOMINADOR_MINIMO){
        return false;
    }

    for (int p = 0; p < n; p++){
        base[p] /= denominador;
    }
    return true;
}

/**
 * @brief Método que implementa método de interpolação
 * polinomial de Lagrange.
 * 
 * Calcula os polinomios de bade l_i(x), expande cada um
 * para forma nomial e acumula P(x) = sum(y_i * l_i(x)) 
 * no vetor de coeficientes.
 * 
 * @param grau Grau do polinomio interpolador (n).
 * @param pontos Vetor de pontos (x_i, y_i)
 * @param coeficientes zVetor para guardar coeficientes monomiais de P(x).
*/
void interpolacao_lagrange(int grau, const Ponto pontos[], 
    MetodoSistemaLinear resolver, double coeficientes[]){

    (void)resolver;

    int n = grau + 1;
    long double base[n];
    long double acumulador[n];

    for (int k = 0; k < n; k++){
        acumulador[k] = 0.0L;
    }

    for (int i = 0; i < n; i++){
        if(!calcular_l_i(grau, i, pontos, base)){
            for (int k = 0; k < n; k++){
                coeficientes[k] = NAN; // falhou
            }
            return;
        }

        for (int p = 0; p < n; p++){
            acumulador[p] += (long double)pontos[i].y * base[p];
        }
    }

    for (int p = 0; p < n; p++) {
        coeficientes[p] = (double)acumulador[p];
    }
}