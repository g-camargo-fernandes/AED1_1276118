/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Camargo Fernandes
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1025
Data        : 08/12/2026
Objetivo    : Buscar valores em um vetor ordenado
Dificuldade : Implementar quicksort para estar dentro do tempo limite do beecrowd
Uso de IA   : Usei para lembrar da lógica do quicksort e para revisar erros de sintaxe. 
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int busca (int v[10000], int q, int C){
    for (int i = 0; i < C; i++){
        if (v[i] == q){
            return i;
        }
    }
    return -1;
}

void quicksort(int v[], int inicio, int fim) {
    int i = inicio;
    int j = fim;
    // Define pivo no centro do vetor
    int pivo = v[inicio + (fim - inicio) / 2];

    // Anda i e j das extremidades até o pivo
    while (i <= j) {
        // Encontra valor > pivo anterior a ele
        while (v[i] < pivo) {
            i++;
        }
        // Encontra valor < pivo posterior a ele
        while (v[j] > pivo) {
            j--;
        }

        // Troca os valores nos lugares errados 
        if (i <= j) {
            int aux = v[i];
            v[i] = v[j];
            v[j] = aux;
            i++;
            j--;
        }
    }
    // Chama quicksort para a metade anterior ao pivo
    if (inicio < j) {
        quicksort(v, inicio, j);
    }
    // Chama quicksort para a metade posterior ao pivo
    if (i < fim) {
        quicksort(v, i, fim);
    }
}

int main (){
    int N, Q, q;
    int v[10000];
    int caso = 1;
    
    // Loop de leitura até N == 0 e Q == 0
    while (scanf("%d %d", &N, &Q) == 2 && !(N == 0 && Q == 0)){

        // Lendo os valores de entrada no vetor
        for (int i = 0; i < N; i++){    
            scanf("%d", &v[i]);
        }
        // Organizando em ordem crescente
        quicksort (v, 0, N - 1);

        printf("CASE# %d:\n", caso++);
        
        for (int i = 0; i < Q; i++){
            scanf("%d", &q);
            
            // Buscando q no vetor
            int indice = busca (v, q, N);
            
            if (indice != -1){
                printf("%d found at %d\n", q, indice + 1);
            }
            else {
                printf("%d not found\n", q);
            }
        }
    }
    return 0;
}