/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Camargo Fernandes
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1082
Data        : 07/12/2026
Objetivo    : Identificar quantidade de componentes conexos em um grafo
Dificuldade : Pensar na forma de imprimir os vértices dos componentes conexos
Uso de IA   : Usei para corrigir erros de sintaxe e para auxílio da implementação da lógica que percorre os vértices no main.
-------------------------------------------------------------------------- */
#include <stdio.h>
#define MAX 26

// DFS será utilizado para varrer todos os nós conectados do grafo
void dfs(int a, int visitado[], int c_atual[], int V, int adj[][MAX]) {
    visitado[a] = 1;
    c_atual[a] = 1;

    for (int v = 0; v < V; v++) {
        // Se existe aresta entre a e v, e v ainda não foi visitado
        if (adj[a][v] == 1 && !visitado[v]) {
            dfs(v, visitado, c_atual, V, adj);
        }
    }
}

int main() {
    int adj[MAX][MAX];
    int visitado[MAX];
    int c_atual[MAX];
    int V, E, N;

    if (scanf("%d", &N) != 1) return 0;

    for (int caso = 1; caso <= N; caso++) {
        scanf("%d %d", &V, &E);

        // Zerando o grafo e o vetor de visitados para o novo caso
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                adj[i][j] = 0;
            }
            visitado[i] = 0;
        }

        // Leitura das E arestas
        for (int i = 0; i < E; i++) {
            char c1, c2;
            scanf(" %c %c", &c1, &c2);

            int u = c1 - 'a';
            int v = c2 - 'a';

            adj[u][v] = 1;
            adj[v][u] = 1;
        }

        printf("Case #%d:\n", caso);
        
        int total_componentes = 0;

        // Percorre os vértices em ordem alfabética ('a' até 'a' + V - 1)
        for (int i = 0; i < V; i++) {
            // Se o vértice ainda não pertence a nenhum componente encontrado
            if (!visitado[i]) {
                total_componentes++;

                // Limpa o registro do componente atual manualmente antes da busca
                for (int k = 0; k < V; k++) {
                    c_atual[k] = 0;
                }

                // Explora todo o componente conexo que contém o vértice i
                dfs(i, visitado, c_atual, V, adj);

                for (int k = 0; k < V; k++) {
                    if (c_atual[k]) {
                        printf("%c,", k + 'a');
                    }
                }
                printf("\n");
            }
        }
        printf("%d connected components\n\n", total_componentes);
    }
    return 0;
}