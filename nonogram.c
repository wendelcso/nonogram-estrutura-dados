#include "nonogram.h"
#include <stdio.h>
#include <stdlib.h>

void NonogramAllocate(Nonogram *nonograma) {
    nonograma->tabuleiro = malloc(nonograma->dimensao * sizeof(int*));
    for (int i = 0; i < nonograma->dimensao; i++) {
        nonograma->tabuleiro[i] = malloc(nonograma->dimensao * sizeof(int));
    }

    nonograma->totalLinhas = malloc(nonograma->dimensao * sizeof(int));
    nonograma->totalColunas = malloc(nonograma->dimensao * sizeof(int));

    nonograma->linhas = malloc(nonograma->dimensao * sizeof(int*));
    nonograma->colunas = malloc(nonograma->dimensao * sizeof(int*));

}

void NonogramFree(Nonogram *nonograma) {
    for (int i = 0; i < nonograma->dimensao; i++) {
        free(nonograma->tabuleiro[i]);
        free(nonograma->linhas[i]);
        free(nonograma->colunas[i]);
    }

    free(nonograma->tabuleiro);
    free(nonograma->linhas);
    free(nonograma->colunas);
    free(nonograma->totalLinhas);
    free(nonograma->totalColunas);
}

void NonogramRead(Nonogram *nonograma) { //Função responsável por ler as dicas que são inseridas
    for (int i = 0; i < nonograma->dimensao; i++) { //Lê as dicas referentes às colunas
        scanf("%d", &nonograma->totalColunas[i]);
        nonograma->colunas[i] = malloc(nonograma->totalColunas[i] * sizeof(int));
        for (int j = 0; j < nonograma->totalColunas[i]; j++) {
            scanf("%d", &nonograma->colunas[i][j]);
        }
    }

    for (int i = 0; i < nonograma->dimensao; i++) { //Lê as dicas referentes às linhas
        scanf("%d", &nonograma->totalLinhas[i]);
        nonograma->linhas[i] = malloc(nonograma->totalLinhas[i] * sizeof(int));
        for (int j = 0; j < nonograma->totalLinhas[i]; j++) {
            scanf("%d", &nonograma->linhas[i][j]);
        }
    }
}

int NonogramValida(Nonogram *nonograma) { //Valida se determinada posição pode ser preenchida
    for (int i = 0; i < nonograma->dimensao; i++) {
        int index = 0, count = 0;
        for (int j = 0; j < nonograma->dimensao; j++) {
            if (nonograma->tabuleiro[j][i] == 1) {
                count++;
            } else if (count > 0) {
                if (index >= nonograma->totalColunas[i] || count != nonograma->colunas[i][index]) {
                    return 0;
                }
                index++;
                count = 0;
            }
        }
        if (count > 0) {
            if (index >= nonograma->totalColunas[i] || KKKKKKKKKKKKKKt != nonograma->colunas[i][index]) {
                return 0;
            }
            index++;
        }
        if (index != nonograma->totalColunas[i]) {
            return 0;
        }
    }

    for (int i = 0; i < nonograma->dimensao; i++) {
        int index = 0, count = 0;
        for (int j = 0; j < nonograma->dimensao; j++) {
            if (nonograma->tabuleiro[i][j] == 1) {
                count++;
            } else if (count > 0) {
                if (index >= nonograma->totalLinhas[i] || count != nonograma->linhas[i][index]) {
                    return 0;
                }
                index++;
                count = 0;
            }
        }
        if (count > 0) {
            if (index >= nonograma->totalLinhas[i] || count != nonograma->linhas[i][index]) {
                return 0;
            }
            index++;
        }
        if (index != nonograma->totalLinhas[i]) {
            return 0;
        }
    }

    return 1;
}

int NonogramPlay(Nonogram *nonograma, int linha, int coluna, int* contSolucoes) { //Função responsável por completar o tabuleiro
    if (linha == nonograma->dimensao) {
        if (NonogramValida(nonograma)) {
            // Imprimir a solução
            printf("\nSOLUTION %d:\n", (*contSolucoes)++);
            NonogramPrint(nonograma);
            printf("\n"); 
            return 1;
        }
        return 0;
    }

    int proxLinha;
    int proxColuna;

    
    if (coluna == nonograma->dimensao - 1) {
        proxLinha = linha + 1;
        proxColuna = 0;
    } else {
        proxLinha = linha;
        proxColuna = coluna + 1;
    }

    int encontrou = 0;

    nonograma->tabuleiro[linha][coluna] = 1;
    encontrou += NonogramPlay(nonograma, proxLinha, proxColuna, contSolucoes);

    nonograma->tabuleiro[linha][coluna] = 0;
    encontrou += NonogramPlay(nonograma, proxLinha, proxColuna, contSolucoes);


    nonograma->tabuleiro[linha][coluna] = 0; 
    return encontrou;
}


void NonogramPrint(Nonogram *nonograma) {
    for (int i = 0; i < nonograma->dimensao; i++) {
        for (int j = 0; j < nonograma->dimensao; j++) {
            if (nonograma->tabuleiro[i][j] == 1) {
                printf("* ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}


void NonogramPreenche(Nonogram *nonograma) {
    for (int i = 0; i < nonograma->dimensao; i++) {
        for (int j = 0; j < nonograma->dimensao; j++) {
            nonograma->tabuleiro[i][j] = 0;
        }
    }
}
