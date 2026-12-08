#ifndef ALUNOS_H
#define ALUNOS_H

#include "pilha.h"

typedef struct Aluno {
    int id;
    char nome[50];
    char cpf[15];
    int idade;
    char plano[20];
    int frequencia;
    int treinos;
    int presente;     // 1 se esta na academia agora
    Pilha historico;
    struct Aluno *proximo;
} Aluno;

void menuAlunos(void);
void cadastrarAluno(void);
void listarAlunos(void);
void buscarAluno(void);
void editarAluno(void);
void removerAluno(void);
void registrarEntradaSaida(void);

Aluno *buscarAlunoPorId(int id);
char *nomeDoAluno(int id);
Aluno *selecionarAluno(void);
Aluno *primeiroAluno(void);
int quantidadeAlunos(void);
Aluno *inserirAluno(char *nome, char *cpf, int idade, char *plano);
Aluno *buscarAlunoPorCpf(char *cpf);
void liberarAlunos(void);

void carregarAlunos(void);
void salvarAlunos(void);
void registrarSaidaDeTodos(void);

#endif
