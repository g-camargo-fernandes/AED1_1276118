/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Camargo Fernandes
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1162
Data        : 08/12/2026
Objetivo    : Contar quantas vezes é necessário aplicar o bubble sort em um vetor de inteiros (trens)
Dificuldade : Identificar pelo texto do beecrowd que se tratava somente de um bubble sort
Uso de IA   : Tinha colocado o return da função bubble sort no lugar errado e, após ter sido apontado como erro no beecrowd, coloquei o código na IA para revisar.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int bubble_sort (int v[50], int L){
    int aux, trocas = 0;
    // Ordena todos os termos
    for (int j = 0; j < L - 1; j++){

        // Ordena o primeiro termo
        for (int i = 0; i < L - 1; i++){

            // Se anterior > menor => troca de posição
            if (v[i] > v[i + 1]){
                aux = v[i];
                v[i] = v[i + 1];
                v[i + 1] = aux;
                trocas++;
            }
        }   
    }
    return trocas;
}

int main (){
    int trem[50], n, c, trocas;
    
    // Leitura da quantidade de casos de teste
    scanf("%d", &c);

    for (int i = 0; i < c; i++){
        // Leitura da quantidade de elementos por teste
        scanf("%d", &n);
        
        // Leitura do vetor de entrada
        for (int j = 0; j < n; j++){
            scanf("%d", &trem[j]);
        }
        trocas = bubble_sort(trem, n);
        printf("Optimal train swapping takes %d swaps.\n", trocas);
    }
    return 0;
}