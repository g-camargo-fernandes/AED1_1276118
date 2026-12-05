/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Camargo Fernandes
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1191
Data        : 05/12/2026
Objetivo    : Construir sequência pósfixa de árvore binária a partir da prefixa e infixa
Dificuldade : Organizar os índices da função decomposição
Uso de IA   : Usei para auxiliar nas condições de parada da função decomposicao
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// Decompôe as entradas prefixa e infixa e imprime a posfixa
void decomposicao (char prefix [27], char infix [27], int inicio, int fim, int *pos_prefix){
    if (inicio > fim){
        return;
    }
    
    int i;
    char raiz = prefix[*pos_prefix];
    (*pos_prefix)++;
    
    for (i = inicio; infix[i] != raiz; i++);
    // i = posição da raiz

    // Decompõe a subárvore esquerda
    decomposicao (prefix, infix, inicio, i - 1, pos_prefix);

    // Decompôe a subárvore direita
    decomposicao (prefix, infix, i + 1, fim, pos_prefix);

    // Imprime a raiz
    printf("%c", raiz);

}


int main (){
    char prefix[27], infix[27];

    while (scanf("%s %s", prefix, infix) != EOF){
        int pos_prefix = 0;
        decomposicao(prefix, infix, 0, strlen(infix) - 1, &pos_prefix);
        printf("\n");
    }
    return 0;
}