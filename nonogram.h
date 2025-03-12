#ifndef NONOGRAM_H 
#define NONOGRAM_H

typedef struct nonograma {
    int dimensao;
    int **tabuleiro;
    int **linhas;    
    int **colunas;   
    int *totalLinhas;  
    int *totalColunas; 
} Nonogram;

void NonogramAllocate(Nonogram *nonograma);
void NonogramFree(Nonogram *nonograma);
void NonogramRead(Nonogram *nonograma);
void NonogramPrint(Nonogram *nonograma);
void NonogramPreenche(Nonogram *nonograma);
int NonogramPlay(Nonogram *nonograma, int linha, int coluna, int* contSolucoes);
int NonogramValida(Nonogram *nonograma);

#endif