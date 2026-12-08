#ifndef FREQUENCIA_H
#define FREQUENCIA_H

#define SAIDA 0
#define ENTRADA 1

typedef struct {
    int idAluno;
    char data[11];
    char horario[9];
    int tipo;
} RegistroFrequencia;

void registrarFrequencia(int idAluno, int tipo);
void consultarFrequenciaAluno(void);
void listarTodosRegistros(void);

#endif
