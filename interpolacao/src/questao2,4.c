#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "../algoritmos-de-interpolacao/linear-system.c"
#include "../algoritmos-de-interpolacao/newton.c"
#include "../algoritmos-de-interpolacao/lagrange.c"
#include "funcoes.c"
#include "interpolacao.c"
#include "metrica.c"

// Dados da questao
#define N_DADOS 7  
int anos[N_DADOS] = {1960, 1970, 1980, 1990, 2000, 2010, 2020};
int valores[N_DADOS] = {315, 327, 337, 335, 370, 388, 411};

/* =========================================================================================================================
Funcões Auxiliares
========================================================================================================================= */ 

// Monta os pontos (x,y) que serao interpolados
// x = ano
// y = valores[ano]
void montar_pontos(const int indices[], int quantidade, Ponto pontos[]) {
    for(int i = 0; i < quantidade; i++) {
        pontos[i].x = anos[indices[i]];
        pontos[i].y = valores[indices[i]]; 
    }
}

// Imprime o polinômio e os pontos usados
void imprimir_polinomio(int grau, const int indices[], const double coef[]) {
    printf("    Pontos: ");
    for (int i = 0; i <= grau; i++) {
        printf("(%d, %d) ", anos[indices[i]], valores[indices[i]]);
    }
    printf("\n    P(x) = ");
    for (int k = 0; k <= grau; k++) {
        printf("%+.10g*x^%d ", coef[k], k);
    }
    printf("\n");
}

// Recebe um grau e uma série de pontos -> Interpola com TODOS os métodos
// ano_alvo = Ano que queremos saber o valor
// Os coeficientes de cada método sao calculados e o valor estimado é impresso
// Retorno: a estimativa obtida pelo Sistema Linear (Gauss)
// coef_saida (opcional): recebe os coeficientes do Sistema Linear (Gauss)

// A funcao também estima com todos os métodos de interpolacao
double estimar(int grau, const int indices[], int ano_alvo, double coef_saida[]) {
    Ponto pontos[MAX_GRAU + 1];
    double coef[MAX_GRAU + 1];
    double estimativas[num_metodos_interpolacao];

    printf("  Grau %d (%d pontos)\n", grau, grau + 1);

    montar_pontos(indices, grau + 1, pontos);

    // Calcula e mostra o polinômio e a estimativa de cada método
    for (int m = 0; m < num_metodos_interpolacao; m++) {
        metodos_interpolacao[m](grau, pontos, gauss, coef);

        printf("    Metodo: %s\n", nomes_metodos_interpolacao[m]);
        imprimir_polinomio(grau, indices, coef);

        estimativas[m] = avaliar_polinomio(coef, grau, ano_alvo);

        if (coef_saida != NULL && m == 0) {
            for (int k = 0; k <= grau; k++) coef_saida[k] = coef[k];
        }
    }

    // Comparacao das estimativas
    printf("\n    Estimativa para %d (ppm):\n", ano_alvo);
    printf("    %-20s | %10s | %s\n", "Metodo", "P(x)", "Diferenca vs Sistema Linear");
    printf("    ---------------------|------------|---------------------------\n");
    for (int m = 0; m < num_metodos_interpolacao; m++) {
        printf("    %-20s | %10.4f | %.2e\n", nomes_metodos_interpolacao[m],
               estimativas[m], fabs(estimativas[m] - estimativas[0]));
    }
    printf("\n");

    return estimativas[0];
}

/* =========================================================================================================================
    (a) Para efetuar uma interpolacao de terceiro grau e estimar a concentracao de CO2 para o ano de 
    2005, que valores tabelados você utilizaria?  Justifique.
========================================================================================================================= */ 

/*
    Um polinômio de terceiro grau significa que serao analisados 4 pontos (pontos = n + 1)
    Com isso, eu utilizaria os pontos mais próximos de 2005. Para pegar todo o contexto
    daquela regiao.
        - 1990
        - 2000
        - 2010
        - 2020
*/
void questao_a (void){
    printf("Questao (A)\n");
    printf("Estimando concentracao para o ano de 2005\n"); 
    printf("Pontos escolhidos: 1990, 2000, 2010, 2020\n\n");

    const int grau = 3;                       
    const int ano_alvo = 2005;
    int indices[MAX_GRAU + 1] = {3, 4, 5, 6}; // 1990, 2000, 2010, 2020

    // Interpola com os três métodos e mostra a estimativa de cada um
    double estimativa = estimar(grau, indices, ano_alvo, NULL);

    printf("  Resposta: concentracao estimada para 2005 = %.4f ppm\n\n", estimativa);
}

/* =========================================================================================================================
    (b) Determine através de interpolacao de segundo e terceiro graus qual é o valor estimado para o ano de 2008 
    e compare com o valor observado, que foi de 381ppm.
========================================================================================================================= */

/*
Novamente, utilizaremos a mesma estratégia da questao anterior de analisar os pontos mais próximos

Para segundo grau. Analisam 3 pontos
    - 2000
    - 2010
    - 2020

Para terceiro grau. Analisam 4 pontos
    - 1990
    - 2000
    - 2010
    - 2020

Feitas ambas as interpolacões, podemos comparar com o valor observado de 381
*/


void questao_b (void){
    printf("Questao (B)\n");
    printf("Estimando concentracao para o ano de 2008\n");
    printf("Valor observado: 381 ppm\n");
    printf("Segundo grau. Pontos escolhidos: 2000, 2010, 2020\n");
    printf("Terceiro grau. Pontos escolhidos: 1990, 2000, 2010, 2020\n\n");

    const int ano_alvo = 2008;
    const double observado = 381.0;

    int indices_grau2[MAX_GRAU + 1] = {4, 5, 6};        // 2000, 2010, 2020
    int indices_grau3[MAX_GRAU + 1] = {3, 4, 5, 6};     // 1990, 2000, 2010, 2020

    double estimativa_grau2 = estimar(2, indices_grau2, ano_alvo, NULL);
    double estimativa_grau3 = estimar(3, indices_grau3, ano_alvo, NULL);

    // Comparacao com o valor observado
    printf("  Comparacao com o valor observado (%.1f ppm):\n", observado);
    printf("  %-8s | %10s | %12s | %s\n", "Grau", "P(x)", "Erro absoluto",
           "Erro relativo");
    printf("  ---------|------------|--------------|-------------\n");
    printf("  %-8d | %10.4f | %12.4f | %.4f%%\n", 2, estimativa_grau2,
           fabs(estimativa_grau2 - observado),
           100.0 * fabs(estimativa_grau2 - observado) / observado);
    printf("  %-8d | %10.4f | %12.4f | %.4f%%\n\n", 3, estimativa_grau3,
           fabs(estimativa_grau3 - observado),
           100.0 * fabs(estimativa_grau3 - observado) / observado);
}

/* =========================================================================================================================
    (c) Utilizando um polinômio de segundo grau, determine em que ano a concentracao de CO2 na atmosfera 
    atingiu 350 ppm
========================================================================================================================= */

/*
Primeiro, vamos separar os intervalos que possam englobar esse valor
A partir da tabela, o valor de 350 se encontra entre 1990 e 2000

Agora vamos iterar sobre esse intervalo, estimando de 1991 até 1999.
Cada iteracao analisará os 3 pontos mais próximos que conhecemos

1991 a 1994
    - 1980
    - 1990
    - 2000

1995 Por estar exatamente no meio, dois pontos estarao igualmente próximos. Assim, fazem-se duas variacões. 
    V1
        - 1990
        - 2000
        - 2010

    V2
        - 1980 
        - 1990
        - 2000 

1996 a 1999
    - 1990 
    - 2000
    - 2010

Caso encontre o valor de 350 (ou passe por ele). O loop da um curto-circuito

*/


// Valor procurado 
#define ALVO_C 350.0

// Estima sem imprimir nada. Usa o mesmo método do Sistema Linear (Gauss) que estimar() retorna.
static double estimativa_rapida(int grau, const int indices[], int ano_alvo) {
    Ponto pontos[MAX_GRAU + 1];
    double coef[MAX_GRAU + 1];

    montar_pontos(indices, grau + 1, pontos);
    interpolacao_sistema_linear(grau, pontos, gauss, coef);

    return avaliar_polinomio(coef, grau, ano_alvo);
}

// Imprime uma linha e informa se o alvo já foi atingido
static bool imprimir_linha_c(int ano, const char *rotulo, double valor) {
    bool atingiu = valor >= ALVO_C;

    printf("  %4d | %-24s | %8.4f | %s\n", ano, rotulo, valor,
           atingiu ? "atingiu/passou 350" : "");

    return atingiu;
}

void questao_c (void){
    printf("Questao (C)\n");
    printf("Determinando em que ano a concentracao atingiu 350 ppm\n");
    printf("Interpolacao de segundo grau com os 3 pontos mais proximos\n\n");

    const int grau = 2;
    int indices_1980[MAX_GRAU + 1] = {2, 3, 4};  // 1980, 1990, 2000
    int indices_2010[MAX_GRAU + 1] = {3, 4, 5};  // 1990, 2000, 2010

    printf("  %4s | %-24s | %8s | %s\n", "Ano", "Pontos utilizados", "P(x)",
           "Situacao");
    printf("  -----|--------------------------|----------|------------------\n");

    int ano_atingido = 0;
    double valor_atingido = 0.0;
    const char *pontos_atingidos = NULL;

    // 1991 a 1994: os 3 mais próximos sao 1980, 1990 e 2000
    // 1995: exatamente no meio, entao duas variacões
    // 1996 a 1999: os 3 mais próximos sao 1990, 2000 e 2010
    // O laco para assim que passar de 350 ppm (curto-circuito)
    for (int ano = 1991; ano <= 1999 && ano_atingido == 0; ano++) {
        if (ano <= 1994) {
            double valor = estimativa_rapida(grau, indices_1980, ano);

            if (imprimir_linha_c(ano, "1980, 1990, 2000", valor)) {
                ano_atingido = ano;
                valor_atingido = valor;
                pontos_atingidos = "1980, 1990, 2000";
            }
        } else if (ano == 1995) {

            double v1 = estimativa_rapida(grau, indices_2010, ano);
            double v2 = estimativa_rapida(grau, indices_1980, ano);

            if (imprimir_linha_c(ano, "V1: 1990, 2000, 2010", v1)) {
                ano_atingido = ano;
                valor_atingido = v1;
                pontos_atingidos = "V1: 1990, 2000, 2010";
            }

            if (imprimir_linha_c(ano, "V2: 1980, 1990, 2000", v2) &&
                ano_atingido == 0) {
                ano_atingido = ano;
                valor_atingido = v2;
                pontos_atingidos = "V2: 1980, 1990, 2000";
            }
        } else {
            double valor = estimativa_rapida(grau, indices_2010, ano);

            if (imprimir_linha_c(ano, "1990, 2000, 2010", valor)) {
                ano_atingido = ano;
                valor_atingido = valor;
                pontos_atingidos = "1990, 2000, 2010";
            }
        }
    }

    if (ano_atingido != 0) {
        printf("\n  Resposta: a concentracao atinge 350 ppm em %d\n", ano_atingido);
        printf("  Primeira estimativa >= 350 ppm: %.4f ppm (%s)\n",
               valor_atingido, pontos_atingidos);
        printf("  Ou seja, o valor 350 esta entre %d e %d.\n\n", ano_atingido - 1,
               ano_atingido);
    } else {
        printf("\n  Nenhum ano de 1991 a 1999 atingiu 350 ppm\n\n");
    }
}


int main(void){
    questao_a();
    questao_b();
    questao_c();
    
    return 0; 
}
