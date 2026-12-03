/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Camargo Fernandes
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1466
Data        : 03/12/2026
Objetivo    : Implementar BFS em uma árvore binária
Dificuldade : Compreensão e implementação do BFS
Uso de IA   : Correção de lógica de ponteiros
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

// Definindo a estrutura da árvore
typedef struct no {
    int info;
    struct no *esq;
    struct no *dir;
} Tno;

void criarNo (Tno** raiz, int v){
    if (*raiz == NULL) {
        Tno *novo = (Tno*) malloc (sizeof(Tno));

        if (novo == NULL){
            printf("ERRO DE ALOCACAO DE MEMORIA\n");
            return;
        }

        novo->info = v;
        novo->esq = NULL;
        novo->dir = NULL;
        
        *raiz = novo;
        return;
    }

    // Inserção correta do novo nó na árvore existente
    if (v <= (*raiz)->info){
        criarNo (&((*raiz)->esq), v);
        return;
    } 
    else if (v > (*raiz)->info){
        criarNo (&((*raiz)->dir), v);
        return;
    }
}
    
void bfs (Tno* raiz, int N){
    
    if (raiz == NULL){
        return;
    }
    Tno* fila[N];
    int inicio = 0, fim = 0;

    
    // Push raiz
    fila [fim] = raiz;
    fim++;
    
    int rep = 0;
    while (inicio < fim){

        // Pop 
        Tno* r = fila[inicio];
        printf("%d", r->info);
        inicio++;

        // Garante espacamento exigido pelo Beecrowd
        if (rep < N - 1){
            printf(" ");
            rep++;
        }

        // Adiciona nó da esquerda na fila
        if (r->esq != NULL){
            fila [fim] = r->esq;
            fim++;
        }
        
        // Adiciona nó da direita na fila
        if (r->dir != NULL){
            fila [fim] = r->dir;
            fim++;
        }
    }
}

void liberar (Tno *raiz){
    if (raiz == NULL){
        return;
    }
    liberar (raiz->esq);
    liberar (raiz->dir);
    free (raiz);
}

int main (){
    int C, N, v;
    Tno *raiz = NULL;

    scanf ("%d", &C);

    for (int k = 0; k < C; k++){
        printf ("Case %d:\n", k + 1);

        scanf ("%d", &N);

        // Criação da árvore
        for (int i = 0; i < N; i++){
            scanf("%d", &v);
            criarNo (&raiz, v);
        }
        bfs (raiz, N);

        liberar (raiz);
        raiz = NULL;
        printf("\n\n");
    }
    
    return 0;
}