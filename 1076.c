/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Camargo Fernandes 
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1076
Data        : 05/12/2026
Objetivo    : Contar arestas em um grafo não direcionado
Dificuldade : Adaptar o dfs ao problema
Uso de IA   : Usei para conferir lógica de ponteiros
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#define MAX 50


void dfs (int grafo [MAX][MAX], int visitado[], int n0, int *caminhos, int V){
    visitado[n0] = 1;

    // Busca os vizinhos de n0
    for (int i = 0; i < V; i++){
        if (grafo[n0][i] == 1 && !visitado[i]){
            *caminhos += 2;

            // Aplica o dfs em cada vizinho de n0
            dfs (grafo, visitado, i, caminhos, V);
        }
    }
}


int main (){
    int T, n0, V, A, i, j, a, b, k;
    int grafo [MAX][MAX];
    int visitado [MAX];

    scanf ("%d", &T);
    for (k = 0; k < T; k++){
        scanf ("%d", &n0);
     
        // Zerando a matriz de adjacência e o vetor
        for (i = 0; i < MAX; i++){
            for (j = 0; j < MAX; j++){
                grafo[i][j] = 0;
            }
            visitado[i] = 0;
        }

        scanf("%d", &V);
        scanf("%d", &A);

        // Inserindo as arestas no grafo
        for (j = 0; j < A; j++){
            scanf ("%d %d", &a, &b);
            grafo [a][b] = grafo[b][a] = 1;
        }
    
        // Contagem dos caminhos possíveis
        int caminhos = 0;
        dfs (grafo, visitado, n0, &caminhos, V);
        printf("%d\n", caminhos);
    }
    return 0;
}