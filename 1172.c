/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Camargo Fernandes
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 07/12/2026
Objetivo    : Ler vetor de inteiros e substituir nulos e negativos, usando somente ponteiros
Dificuldade : Aprender como manipular ponteiros sem []
Uso de IA   : Perguntei como passar para o próximo valor da sequência com ponteiros em C
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int main (){
    int n = 10;
    int *vet = (int*) malloc (n * sizeof (int));

    // Verificação da alocação correta do ponteiro
    if (vet == NULL) {
        return 1;
    }

    int a;
    // Leitura dos valores e substituição dos nulos e negativos por 1
    for (int i = 0; i < 10; i++){
        scanf("%d", &a);
        if (a <= 0){
            *(vet + i) = 1;
        }
        else {
            *(vet + i) = a;
        }
    }

    // Impressão dos valores segundo o exercício
    for (int i = 0; i < 10; i++){
        printf("X[%d] = %d\n", i, *(vet + i));
    }
    return 0;
}