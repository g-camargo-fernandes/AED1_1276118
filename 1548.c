/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Camargo Fernandes
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1548 
Data        : 08/12/2026
Objetivo    : Contar a quantidade de elementos que não mudam de posição ao deixar um vetor em ordem decrescente
Dificuldade : Quase nenhuma
Uso de IA   : Usei para notar um erro de interpretação do exercício, antes, estava contando as mudanças de elementos 
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

// Função que escreve v organizado de forma decrescente em p
void reordenar (int v[1000], int p[1000], int n){
    for (int i = 0; i < n; i++){
        int maior_indx = i;

        // Compara cada elemento p[j] ao maior elemento atual, para encontrar o verdadeiro maior elemento
        for (int j = i + 1; j < n; j++){
            if (p[j] > p[maior_indx]){
                maior_indx = j;
            }
        }
        int aux = p[i];
        p[i] = p[maior_indx];
        p[maior_indx] = aux;
    }
}

int comparar_reordem (int v[1000], int p[1000], int n){
    int iguais = 0;

    // Comparação elemento a elemento de v e p, contando a quantidade de vezes que são iguais
    for (int i = 0; i < n; i++){
        if (v[i] == p[i]){
            iguais++;
        }
    }
    return iguais;
}

int main (){
    int inicial[1000], decrescente[1000];
    int n, c, a;

    // Leitura da quantidade de casos de teste
    scanf("%d", &c);

    for (int i = 0; i < c; i++){

        // Leitura da quantidade de elementos no vetor
        scanf("%d", &n);
        
        // Inserção dos elementos nos vetores
        for (int j = 0; j < n; j++){
            scanf("%d", &a);
            inicial[j] = decrescente[j] = a;
        }
        
        reordenar (inicial, decrescente, n);
        int iguais = comparar_reordem (inicial, decrescente, n);
        
        printf("%d\n", iguais);
    }
    return 0;
}
