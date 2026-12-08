#ifndef FILA_H
#define FILA_H

typedef struct NoFila {
    int idAluno;
    struct NoFila *proximo;
} NoFila;

typedef struct {
    NoFila *inicio;
    NoFila *fim;
    int tamanho;
} Fila;

void inicializarFila(Fila *f);
int filaVazia(Fila *f);
int enfileirar(Fila *f, int idAluno);
int desenfileirar(Fila *f, int *idAluno);
int posicaoNaFila(Fila *f, int idAluno);
int removerDaFila(Fila *f, int idAluno);
void liberarFila(Fila *f);

#endif
