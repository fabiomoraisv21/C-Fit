#include <stdio.h>
#include <time.h>
#include "frequencia.h"
#include "alunos.h"
#include "utils.h"

#define ARQUIVO_FREQUENCIA "frequencia.dat"

// grava o registro no fim do arquivo
// o modo "ab" cria o arquivo se ele ainda nao existir
void registrarFrequencia(int idAluno, int tipo) {
    RegistroFrequencia r;
    r.idAluno = idAluno;
    r.tipo = tipo;

    // pega a data e a hora do computador
    time_t agora = time(NULL);
    struct tm *t = localtime(&agora);
    strftime(r.data, 11, "%d/%m/%Y", t);
    strftime(r.horario, 9, "%H:%M:%S", t);

    FILE *arq = fopen(ARQUIVO_FREQUENCIA, "ab");
    if (arq == NULL) {
        printf("Erro ao abrir o arquivo de frequencia.\n");
        return;
    }
    fwrite(&r, sizeof(RegistroFrequencia), 1, arq);
    fclose(arq);
}

// le o arquivo todo e mostra so os registros do aluno
void consultarFrequenciaAluno(void) {
    int id = lerInteiro("ID do aluno: ");
    Aluno *a = buscarAlunoPorId(id);
    if (a == NULL)
        printf("Esse aluno nao esta cadastrado. Procurando registros antigos...\n");
    else
        printf("\nFrequencia de %s:\n", a->nome);

    FILE *arq = fopen(ARQUIVO_FREQUENCIA, "rb");
    if (arq == NULL) {
        printf("Nenhum registro de frequencia ainda.\n");
        return;
    }

    RegistroFrequencia r;
    int achou = 0;
    while (fread(&r, sizeof(RegistroFrequencia), 1, arq) == 1) {
        if (r.idAluno == id) {
            printf("%s  %s  %s\n", r.data, r.horario, r.tipo == ENTRADA ? "Entrada" : "Saida");
            achou++;
        }
    }
    fclose(arq);

    if (achou == 0)
        printf("Nenhum registro encontrado.\n");
}

void listarTodosRegistros(void) {
    FILE *arq = fopen(ARQUIVO_FREQUENCIA, "rb");
    if (arq == NULL) {
        printf("\nNenhum registro de frequencia ainda.\n");
        return;
    }

    // vai pro fim do arquivo pra saber quantos registros tem, depois volta pro comeco
    fseek(arq, 0, SEEK_END);
    long total = ftell(arq) / sizeof(RegistroFrequencia);
    fseek(arq, 0, SEEK_SET);

    printf("\nRegistros no arquivo: %ld\n\n", total);
    printf("%-4s %-25s %-12s %-10s %s\n", "ID", "Nome", "Data", "Horario", "Tipo");

    RegistroFrequencia r;
    while (fread(&r, sizeof(RegistroFrequencia), 1, arq) == 1) {
        Aluno *a = buscarAlunoPorId(r.idAluno);
        printf("%-4d %-25s %-12s %-10s %s\n", r.idAluno, a != NULL ? a->nome : "(removido)",
               r.data, r.horario, r.tipo == ENTRADA ? "Entrada" : "Saida");
    }
    fclose(arq);
}
