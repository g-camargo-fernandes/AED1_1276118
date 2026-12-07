/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Camargo Fernandes
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1557
Data        : 07/12/2026
Objetivo    : Imprimir matriz usando somente ponteiros
Dificuldade : Manipular matrizes sem []
Uso de IA   : Para aprender a manipular matrizes por ponteiros
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int qtd_digitos (int n){
    int digitos = 0;
    while (n > 0){
        n /= 10;
        digitos++;
    }
    return digitos;
}

int main (){

    int n;
    while (scanf("%d", &n) && n != 0){

            // Alocação do ponteiro de ponteiro da matriz para cada linha
            int **matriz = (int**) malloc (n * sizeof(int*));
        if (matriz == NULL) {
            return 1;
        }

        for (int i = 0; i < n; i++){

            // Alocação dos ponteiros de cada coluna
            *(matriz + i) = (int*) malloc (n * sizeof(int));
            if (*(matriz + i) == NULL){
                return 1;
            }
        }

        int contador = 0;
        for (int i = 0; i < n; i++){
            for (int j = 0; j < n; j++){

                // Preenchendo a matriz
                *(*(matriz + i) + j) = pow (2.0, j + contador);
            }
            contador++;
        }

        // Cálculo da quantidade de dígitos do maior valor para imprimir de forma justificada
        int maior = *(*(matriz + n - 1) + n - 1);
        int c = qtd_digitos(maior);

        for (int i = 0; i < n; i++){
            for (int j = 0; j < n; j++){
                if (j > 0){
                    printf(" ");
                }
                printf("%*d", c, *(*(matriz + i) + j));
            }
            printf("\n");
        }
        printf("\n");

        // Liberação de memória 
        for (int i = 0; i < n; i++){
                free(*(matriz + i));
        }
        free (matriz);
    }
    return 0;
}