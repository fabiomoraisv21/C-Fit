#include <stdio.h>
#include <stdlib.h>
#include "utils.h"
#include "alunos.h"
#include "aparelhos.h"
#include "historico.h"
#include "aulas.h"
#include "ranking.h"
#include "frequencia.h"

// coloca alguns alunos no sistema pra facilitar os testes
void carregarExemplo(void) {
    // os alunos ficam salvos, entao o exemplo pode ja ter sido carregado antes
    if (buscarAlunoPorCpf("11111111111") != NULL || buscarAlunoPorCpf("22222222222") != NULL ||
        buscarAlunoPorCpf("33333333333") != NULL || buscarAlunoPorCpf("44444444444") != NULL ||
        buscarAlunoPorCpf("55555555555") != NULL) {
        printf("\nOs dados de exemplo ja foram carregados.\n");
        return;
    }

    Aluno *ana = inserirAluno("Ana Souza", "11111111111", 24, "Mensal");
    Aluno *bruno = inserirAluno("Bruno Lima", "22222222222", 31, "Anual");
    Aluno *carla = inserirAluno("Carla Mendes", "33333333333", 19, "Trimestral");
    Aluno *diego = inserirAluno("Diego Rocha", "44444444444", 45, "Mensal");
    Aluno *elisa = inserirAluno("Elisa Martins", "55555555555", 28, "Anual");
    if (ana == NULL || bruno == NULL || carla == NULL || diego == NULL || elisa == NULL)
        return;

    ana->frequencia = 12;
    bruno->frequencia = 20;
    carla->frequencia = 7;
    diego->frequencia = 15;
    elisa->frequencia = 20;

    // Ana, Bruno e Carla estao na academia
    ana->presente = 1;
    bruno->presente = 1;
    carla->presente = 1;
    registrarFrequencia(ana->id, ENTRADA);
    registrarFrequencia(bruno->id, ENTRADA);
    registrarFrequencia(carla->id, ENTRADA);

    empilhar(&ana->historico, "Esteira", 1, 20, 0);
    empilhar(&ana->historico, "Agachamento", 4, 12, 30);
    empilhar(&ana->historico, "Leg Press", 4, 10, 120);
    ana->treinos = 3;

    empilhar(&bruno->historico, "Supino reto", 4, 10, 60);
    empilhar(&bruno->historico, "Puxador", 4, 12, 50);
    bruno->treinos = 2;

    empilhar(&elisa->historico, "Remada", 3, 12, 35);
    elisa->treinos = 1;

    inscreverAlunoDireto(1, carla->id);
    inscreverAlunoDireto(1, ana->id);
    inscreverAlunoDireto(3, elisa->id);

    printf("\nDados de exemplo carregados (5 alunos).\n");
    printf("Ana, Bruno e Carla ja estao na academia.\n");
    salvarAlunos();
}

int main(void) {
    int op;

    inicializarAparelhos();
    inicializarAulas();
    carregarAlunos();

    do {
        limparTela();
        printf("\n===== C-FIT - ACADEMIA =====\n");
        printf("1. Alunos\n");
        printf("2. Aparelhos\n");
        printf("3. Historico de exercicios\n");
        printf("4. Aulas coletivas\n");
        printf("5. Ranking\n");
        printf("9. Carregar dados de exemplo\n");
        printf("0. Sair\n");
        printf("Alunos cadastrados: %d\n", quantidadeAlunos());
        op = lerInteiro("Opcao: ");

        switch (op) {
            case 1: menuAlunos(); break;
            case 2: menuAparelhos(); break;
            case 3: menuHistorico(); break;
            case 4: menuAulas(); break;
            case 5: menuRanking(); break;
            case 9:
                carregarExemplo();
                pausar();
                break;
            case 0:
                printf("\nSaindo... Bom treino!\n");
                break;
            default:
                printf("\nOpcao invalida!\n");
                pausar();
        }
        // o historico e as aulas mudam os treinos, entao salva de novo
        if (op != 0)
            salvarAlunos();
    } while (op != 0);

    registrarSaidaDeTodos();
    salvarAlunos();

    liberarAlunos();
    liberarAparelhos();
    liberarAulas();
    return 0;
}
