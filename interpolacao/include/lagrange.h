#ifndef LAGRANGE_H
#define LAGRANGE_H

#include "interpolacao.h"


bool calcular_l_i(int grau, int i, const Ponto pontos[], long double base[]);


void interpolacao_lagrange(int grau, const Ponto pontos[],
                                       MetodoSistemaLinear resolver,
                                       double coeficientes[]);

#endif

