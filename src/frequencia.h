#ifndef FREQUENCIA_H
#define FREQUENCIA_H

// historico de frequencia salvo no arquivo frequencia.dat
// cada entrada ou saida da academia vira um registro com data e horario

#define SAIDA 0
#define ENTRADA 1

typedef struct {
    int idAluno;
    char data[11];     // ex.: 27/11/2026
    char horario[9];   // ex.: 14:35:00
    int tipo;          // 1 = entrada, 0 = saida
} RegistroFrequencia;

void registrarFrequencia(int idAluno, int tipo);
void consultarFrequenciaAluno(void);
void listarTodosRegistros(void);

#endif
