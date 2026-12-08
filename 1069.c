/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Camargo Fernandes
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1069
Data        : 08/12/2026
Objetivo    : Implementar uma pilha para contar a formação de diamantes em uma string;
Dificuldade : Relembrar lógica de implementação de pilha
Uso de IA   : Usei para relembrar lógica de implementação de pilha após minha tentativa inicial ter falhado no teste do beecrowd.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct no {
    struct no* prox;
} Tno;

// Função Pop
Tno* pop(Tno *topo) {
    if (topo == NULL) {
        return NULL;
    }
    Tno *novo_topo = topo->prox; 
    free(topo);
    return novo_topo;
}

// Função push
Tno *push(Tno *topo) {
    Tno *novo = (Tno *) malloc(sizeof(Tno));
    novo->prox = topo; 
    return novo;       
}

int main (){
    int c;
    char ch;
    Tno *abertos = NULL;
    int diamantes = 0;

    // Leitura da quantidade de casos a serem lidos
    if (scanf("%d", &c) != 1){
        return 0;
    }
    // Limpeza do \n após a leitura de c
    getchar();

    for (int k = 0; k < c; k++){
        diamantes = 0;

        // Limpa a pilha da última iteração
        while (abertos != NULL){
            abertos = pop(abertos);
        }
        for (int i = 0; scanf("%c", &ch) == 1 && ch != '\n'; i++){
            if (ch == '<'){
                abertos = push(abertos);
            } 
            // Completa diamantes e retira um elemento da pilha
            else if (ch == '>' && abertos != NULL){
                abertos = pop(abertos);
                diamantes++;
            }
        }
        printf("%d\n", diamantes);
    }
    // Após todos os casos, limpa toda a pilha
    while (abertos != NULL){
        abertos = pop(abertos);
    }

    return 0;
}