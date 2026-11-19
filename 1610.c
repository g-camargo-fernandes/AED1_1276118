/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Camargo Fernandes
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1610
Data        : 18/11/2026
Objetivo    : Identificar loops em um grafo.
Dificuldade : Implementar o DFS e adatá-lo ao problema
Uso de IA   : Limpeza de bugs de ponteiros
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct no {
    int info;
    struct no *prox;
} Tno;

Tno** criarGrafo (Tno** grafo, int N){
    while (grafo == NULL){
        grafo = (Tno**) calloc (N, sizeof(Tno*));
    }
    return grafo;
}

// F. Cataloga as dependências recebidas do input
void criarDependencias (Tno **grafo, int M){
    int a, b;
    for (int i = 0; i < M; i++){
        scanf("%d %d", &a, &b);

        Tno * novo = (Tno*) malloc(sizeof(Tno));
        if (novo == NULL) {
            printf("Erro de alocacao de memoria\n");
            return;
        }
        novo->info = b - 1;
        novo->prox = grafo[a - 1];
        grafo[a - 1] = novo; 
    }
}

// F. DFS 
void sub_dfs(Tno **grafo, int v, int N, int acessados [], int *loop){
    acessados [v] = 1; 

    for (Tno *p = grafo[v]; p != NULL; p = p->prox){
        if (acessados [p->info] == 1){
            *loop = 1;
            return;
        }
        else if (acessados [p->info] == 0){
            sub_dfs (grafo, p->info, N, acessados, loop);
        }
    }
    acessados [v] = 2;    
}

// F. Externa que, junto com a sub_dfs, realiza a verificação de loops
void dfs (Tno ** grafo, int N){
    int acessados [N];
    int loop;
    loop = 0;

    for (int i = 0; i < N; i++){
        acessados [i] = 0;
    }
    for (int i = 0; i < N; i++){
        if (acessados [i] == 0){
            sub_dfs (grafo, i, N, acessados, &loop);
        }
    }
    if (loop == 0){
        printf("NAO\n");
    } else if (loop == 1){
        printf("SIM\n");
    }
    return;
}

//F. Desalocação da memória
void liberar (Tno **grafo, int N){
    if (grafo == NULL) return;

    for (int i = 0; i < N; i++){
        Tno *atual = grafo[i];
        while (atual != NULL){
            Tno *prox = atual->prox;
            free(atual);
            atual = prox;
        }
    }
    free(grafo);
}

int main (){
    int T, N, M, a, b, i, j, k;
    Tno ** grafo = NULL;

    scanf("%d", &T);

    for (i = 0; i < T; i++){
        scanf("%d %d", &N, &M);
        // N (numero de documentos)
        // M (número de dependências existentes)

        grafo = criarGrafo (grafo, N);
        criarDependencias (grafo, M);
        dfs (grafo, N);
        
        liberar (grafo, N);
        grafo = NULL;
    }
    return 0;
}