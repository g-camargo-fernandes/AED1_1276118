/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Camargo Fernandes
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1123
Data        : 06/12/2026
Objetivo    : Aplicar o algoritmo Dijkstra com um caminho de entrega pré definido
Dificuldade : Implementar o Dijkstra e integrá-lo ao caminho ideal dado pelo exercício
Uso de IA   : Usei para pegar dicas de implementação do Dijkstra.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#define INF 100000000

int dijkstra (int grafo[250][250], int N, int origem, int destino){
    int visitados[N];
    int dist[N];

    for (int i = 0; i < N; i++){
        visitados[i] = 0;
        dist[i] = INF;
    }

    dist[origem] = 0;

    for (int i = 0; i < N; i++){

        int c_atual = -1;
        int menor_dist = INF;

        // Comparando distâncias entre os vizinhos de v
        for (int v = 0; v < N; v++){
            if (!visitados[v] && dist[v] < menor_dist){
                menor_dist = dist[v];
                c_atual = v;
            }
        }
        if (c_atual == -1) break;
        visitados [c_atual] = 1;

        for (int j = 0; j < N; j++) {
            if (!visitados[j] && grafo[c_atual][j] != -1 &&
                dist[c_atual] + grafo[c_atual][j] < dist[j]) {
                
                dist[j] = dist[c_atual] + grafo[c_atual][j];
            }
        }
    }
    return dist[destino];
}

int main (){
    int N, M, C, K, U, V, P;
    int grafo [250][250];
    /*
    N = número de cidades no país
    M = número de estradas
    C = número de cidades na rota
    K = cidade do conserto
    U = estrada de início de uma estrada
    V = estrada de fim de uma estrada
    P = custo do pedágio de uma estrada
    */

    while (scanf("%d %d %d %d", &N, &M, &C, &K) == 4 && (N !=0 || M != 0 || C != 0 || K != 0)){
        
        // Limpando o grafo
        for (int i= 0; i < N; i++){
            for (int j = 0; j < N; j++){
                grafo[i][j] = -1;
            }
        }
        
        for (int i = 0; i < M; i++){
            scanf("%d %d %d", &U, &V, &P);

            // U e V estão dentro do caminho ideal
            if (U < C && V < C){

                // U e V são sucessores um do outro
                if (U + 1 == V){
                    grafo [U][V] = P;
                } else if ( V + 1 == U){
                    grafo [V][U] = P;
                }
            }
            // O caminho U -> V é válido para manter o sentido do caminho ideal
            else if (U >= C && V < C){
                grafo [U][V] = P;
            }

            // O caminho V -> U é válido para manter o sentido do caminho ideal
            else if (U < C && V >= C){
                grafo [V][U] = P;
            }
            else { 
                // U >= C && V >= C
                grafo [U][V] = grafo [V][U] = P;
            }
        }
        printf("%d\n", dijkstra(grafo, N, K, C - 1));
    }
    return 0;
}