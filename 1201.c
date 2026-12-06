/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Camargo Fernandes
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1201
Data        : 06/12/2026
Objetivo    : Adicionar, remover, pesquisar e imprimir os valores de uma ABP
Dificuldade : Relembrar manipulações com árvores binárias
Uso de IA   : Usei para corrigir erros de compilação e referentes à ordem de verificação de ponteiros.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct no {
    int info;
    struct no *esq;
    struct no *dir;
} Tno;

Tno* inserirNo(Tno *arv, int a) {
    if (arv == NULL) {
        Tno *novo = (Tno*) malloc(sizeof(Tno));
        if (novo == NULL) {
            return novo;
        }

        novo->dir = NULL;
        novo->esq = NULL;
        novo->info = a;
        return novo;
    }

    // Insere na sub árvore esquerda
    if (a < arv->info) {
        arv->esq = inserirNo(arv->esq, a);
    }
    // Insere na sub árvore direita
    else if (a > arv->info) { // Apenas > para não duplicar valores
        arv->dir = inserirNo(arv->dir, a);
    }

    return arv;
}

void prefix(Tno *arv, int *primeiro) {
    if (arv == NULL) {
        return;
    }

    if (*primeiro == 0) {
        printf("%d", arv->info);
        *primeiro = 1; // Atualiza o valor apontado
    } else {
        printf(" %d", arv->info);
    }

    prefix(arv->esq, primeiro);
    prefix(arv->dir, primeiro);
}

void infix(Tno *arv, int *primeiro) {
    if (arv == NULL) {
        return;
    }
    
    infix(arv->esq, primeiro); 

    if (*primeiro == 0) {
        printf("%d", arv->info);
        *primeiro = 1;
    } else {
        printf(" %d", arv->info);
    }

    infix(arv->dir, primeiro);
}

void posfix(Tno *arv, int *primeiro) { 
    if (arv == NULL) {
        return;
    }

    posfix(arv->esq, primeiro);
    posfix(arv->dir, primeiro);

    if (*primeiro == 0) {
        printf("%d", arv->info);
        *primeiro = 1;
    } else {
        printf(" %d", arv->info);
    }
}

// Verifica se a existe na árvore
int sub_pesquisa(Tno *arv, int a) {
    if (arv == NULL) {
        return 0;
    }
    if (arv->info == a) {
        return 1;
    }
    // Se a != raiz, busca-se recursivamente nas subárvores esquerda e direita
    return sub_pesquisa(arv->dir, a) + sub_pesquisa(arv->esq, a);
}

void pesquisa(Tno *arv, int a) {
    if (arv == NULL) {
        printf("%d nao existe\n", a);
        return;
    }
    if (sub_pesquisa(arv, a) != 0) {
        printf("%d existe\n", a);
    } else {
        printf("%d nao existe\n", a);
    }
}

Tno* removerNo(Tno *arv, int a) {
    if (arv == NULL) return arv;

    if (a < arv->info) {
        arv->esq = removerNo(arv->esq, a);
    }
    else if (a > arv->info) {
        arv->dir = removerNo(arv->dir, a);
    }
    else {
        if (arv->esq == NULL) {
            Tno *filho = arv->dir;
            free(arv);
            return filho;
        }
        if (arv->dir == NULL) {
            Tno *filho = arv->esq;
            free(arv);
            return filho;
        }

        Tno *antecessor = arv->esq;
        while (antecessor->dir != NULL) {
            antecessor = antecessor->dir;
        }

        arv->info = antecessor->info;
        arv->esq = removerNo(arv->esq, antecessor->info);
    }

    return arv;
}

int main() {
    char cmd[15];
    int a, primeiro; 
    Tno *arv = NULL;

    while (scanf("%s", cmd) != EOF) {
        primeiro = 0;
        if (strcmp(cmd, "I") == 0) {
            scanf("%d", &a);
            arv = inserirNo(arv, a);
        }
        else if (strcmp(cmd, "P") == 0) {
            scanf("%d", &a);
            pesquisa(arv, a);
        }
        else if (strcmp(cmd, "R") == 0) {
            scanf("%d", &a);
            arv = removerNo(arv, a);
        }
        else if (strcmp(cmd, "PREFIXA") == 0) {
            prefix(arv, &primeiro);
            printf("\n");
        }
        else if (strcmp(cmd, "INFIXA") == 0) {
            infix(arv, &primeiro);
            printf("\n");
        }
        else if (strcmp(cmd, "POSFIXA") == 0) {
            posfix(arv, &primeiro);
            printf("\n");
        }
    }

    return 0;
}