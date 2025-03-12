//O arquivo main.c deve apenas invocar e tratar as respostas das funções e procedimentos definidos no arquivo nonogram.h.
//primeira entrada: tamanho n do tabuleiro 

#include <stdio.h>
#include <stdlib.h>
#include "nonogram.h"

int main() {
    Nonogram nonograma;

    // Ler a dimensão do tabuleiro
    scanf("%d", &nonograma.dimensao);
    NonogramAllocate(&nonograma);
    NonogramPreenche(&nonograma);

    // Ler as dicas do Nonograma
    NonogramRead(&nonograma);

    int contadorSolucoes = 1; // Iniciar a contagem das soluções
    int totalSolucoes = NonogramPlay(&nonograma, 0, 0, &contadorSolucoes);

    if (totalSolucoes == 0) {
        printf("No solution was found!\n");
    } else {
        printf("Total of solutions: %d\n", totalSolucoes);
    }

    NonogramFree(&nonograma);

    return 0;
}



